param(
    [string]$LlvmMingw = $env:LLVM_MINGW
)

$ErrorActionPreference = "Stop"
if ([string]::IsNullOrWhiteSpace($LlvmMingw)) {
    throw "Set LLVM_MINGW to the LLVM-MinGW directory, for example: `$env:LLVM_MINGW='C:\llvm-mingw'"
}

$Root = $PSScriptRoot
$Build = Join-Path $Root "build"
New-Item -ItemType Directory -Force -Path $Build | Out-Null

$CC = Join-Path $LlvmMingw "bin\x86_64-w64-mingw32-clang.exe"
$CXX = Join-Path $LlvmMingw "bin\x86_64-w64-mingw32-clang++.exe"
if (-not (Test-Path $CC)) { throw "C compiler not found: $CC" }
if (-not (Test-Path $CXX)) { throw "C++ compiler not found: $CXX" }

$Includes = @(
    "-I$Root\third_party\minhook\include",
    "-I$Root\third_party\minhook\src",
    "-I$Root\third_party\minhook\src\hde"
)
$Common = @("-O2", "-Wall", "-Wextra", "-Werror") + $Includes

function Invoke-Build([string]$Exe, [string[]]$Arguments) {
    & $Exe @Arguments
    if ($LASTEXITCODE -ne 0) { throw "Build command failed with exit code $LASTEXITCODE" }
}

Invoke-Build $CC ($Common + @("-c", "$Root\third_party\minhook\src\buffer.c", "-o", "$Build\buffer_13b.o"))
Invoke-Build $CC ($Common + @("-c", "$Root\third_party\minhook\src\hook.c", "-o", "$Build\hook_13b.o"))
Invoke-Build $CC ($Common + @("-c", "$Root\third_party\minhook\src\trampoline.c", "-o", "$Build\trampoline_13b.o"))
Invoke-Build $CC ($Common + @("-c", "$Root\third_party\minhook\src\hde\hde64.c", "-o", "$Build\hde64_13b.o"))
Invoke-Build $CXX ($Common + @("-std=c++17", "-c", "$Root\src\stage13b.cpp", "-o", "$Build\stage13b.o"))

$Objects = @(
    "$Build\stage13b.o",
    "$Build\buffer_13b.o",
    "$Build\hook_13b.o",
    "$Build\trampoline_13b.o",
    "$Build\hde64_13b.o"
)
Invoke-Build $CXX (@("-shared", "-static", "-o", "$Build\zlib1_stage13B.dll") + $Objects + @("$Root\src\zlib1.def", "-lopengl32"))

Write-Host "Built: $Build\zlib1_stage13B.dll"
Get-FileHash -Algorithm SHA256 "$Build\zlib1_stage13B.dll"
