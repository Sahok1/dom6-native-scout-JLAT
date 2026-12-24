#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <tuple>
#include <vector>

#include <GL/gl.h>

#include "MinHook.h"

namespace {

constexpr uint32_t SDL_KEYDOWN_EVENT = 0x300;
constexpr uint32_t SDL_SCANCODE_GRAVE_VALUE = 53;
constexpr uint32_t EXPECTED_PE_TIMESTAMP = 0x6B0EC3AF;
constexpr uint32_t EXPECTED_IMAGE_SIZE = 0x55488000;
constexpr uintptr_t PROVINCE_VALUE_FUNCTION_RVA = 0x37D130;
constexpr uintptr_t PROVINCE_ARRAY_RVA = 0x6BE4C00;
constexpr uintptr_t PROVINCE_COUNT_RVA = 0x6BE4BF0;
constexpr uintptr_t HIGHEST_UNIT_RVA = 0x484CBB8;
constexpr uintptr_t HIGHEST_COMMANDER_RVA = 0x484CBBC;
constexpr uintptr_t UNIT_ARRAY_RVA = 0x9AC03A8;
constexpr uintptr_t UNIT_PROTOTYPE_ARRAY_RVA = 0x33A28E0;
constexpr uintptr_t COMMANDER_UNIT_INDEX_TABLE_RVA = 0x8DC7EA4;
constexpr uintptr_t COMMANDER_SQUAD_IDS_TABLE_RVA = 0x8DC7EA8;
constexpr int32_t COMMANDER_RECORD_SIZE = 0x110;
constexpr int32_t COMMANDER_SQUAD_SLOTS = 5;
constexpr int32_t PROVINCE_RECORD_SIZE = 0x45C0;
constexpr int32_t UNIT_RECORD_SIZE = 0x108;
constexpr int32_t UNIT_PROTOTYPE_SIZE = 0x378;
constexpr int32_t MAX_PROVINCE_ID = 1989;
constexpr int32_t MAX_UNIT_INDEX = 599999;
constexpr int32_t MAX_UNIT_TYPE = 9999;
constexpr int32_t MAX_COMMANDER_INDEX = 49999;

HMODULE g_module = nullptr;
HANDLE g_log = INVALID_HANDLE_VALUE;
SRWLOCK g_log_lock = SRWLOCK_INIT;
std::atomic<int32_t> g_selected_province{-1};
std::atomic<int32_t> g_selected_player{-1};
std::map<int32_t, int32_t> g_squad_to_commander;

using SdlPollEvent = int (*)(void* event);
SdlPollEvent g_original_poll_event = nullptr;
int poll_event_hook(void* event);

using ProvinceValueFunction = uint64_t (*)(int32_t province, int32_t player);
ProvinceValueFunction g_original_province_value = nullptr;

std::wstring module_path(HMODULE module) {
    std::wstring path(32768, L'\0');
    const DWORD length = GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size()));
    if (length == 0) {
        return L"<unknown>";
    }
    path.resize(length);
    return path;
}

std::wstring pointer_string(const void* pointer) {
    wchar_t buffer[32]{};
    swprintf(buffer, L"0x%llX", static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(pointer)));
    return buffer;
}

std::wstring ascii_text(const char* text) {
    if (text == nullptr) {
        return L"<null>";
    }
    const int length = static_cast<int>(strlen(text));
    std::wstring result(length, L'\0');
    for (int i = 0; i < length; ++i) {
        result[i] = static_cast<unsigned char>(text[i]);
    }
    return result;
}

std::string utf8(const std::wstring& text) {
    if (text.empty()) {
        return {};
    }
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    std::string result(bytes, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), static_cast<int>(text.size()), result.data(), bytes, nullptr, nullptr);
    return result;
}

void log_line(const std::wstring& line) {
    AcquireSRWLockExclusive(&g_log_lock);
    if (g_log != INVALID_HANDLE_VALUE) {
        const std::string bytes = utf8(line + L"\r\n");
        DWORD written = 0;
        WriteFile(g_log, bytes.data(), static_cast<DWORD>(bytes.size()), &written, nullptr);
        FlushFileBuffers(g_log);
    }
    ReleaseSRWLockExclusive(&g_log_lock);
}

void open_log() {
    std::wstring path = module_path(g_module);
    const size_t separator = path.find_last_of(L"\\/");
    path = separator == std::wstring::npos ? L"Dom6NativeScout_stage13B.log" : path.substr(0, separator + 1) + L"Dom6NativeScout_stage13B.log";

    g_log = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (g_log == INVALID_HANDLE_VALUE) {
        wchar_t temp_path[MAX_PATH]{};
        const DWORD length = GetTempPathW(MAX_PATH, temp_path);
        if (length > 0 && length < MAX_PATH) {
            path = std::wstring(temp_path) + L"Dom6NativeScout_stage13B.log";
            g_log = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        }
    }

    if (g_log != INVALID_HANDLE_VALUE) {
        const unsigned char bom[] = {0xEF, 0xBB, 0xBF};
        DWORD written = 0;
        WriteFile(g_log, bom, sizeof(bom), &written, nullptr);
    }
}

unsigned char* game_base() {
    return reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
}

void* game_address(uintptr_t rva) {
    return game_base() + rva;
}

int32_t game_int32(uintptr_t rva) {
    return *reinterpret_cast<int32_t*>(game_address(rva));
}

std::wstring game_string(const char* text, size_t maximum_length) {
    if (text == nullptr) {
        return L"<null>";
    }
    size_t length = 0;
    while (length < maximum_length && text[length] != '\0') {
        ++length;
    }
    if (length == 0) {
        return L"<empty>";
    }

    int wide_length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text, static_cast<int>(length), nullptr, 0);
    UINT code_page = CP_UTF8;
    DWORD flags = MB_ERR_INVALID_CHARS;
    if (wide_length == 0) {
        code_page = CP_ACP;
        flags = 0;
        wide_length = MultiByteToWideChar(code_page, flags, text, static_cast<int>(length), nullptr, 0);
    }
    if (wide_length == 0) {
        return L"<encoding error>";
    }

    std::wstring result(wide_length, L'\0');
    MultiByteToWideChar(code_page, flags, text, static_cast<int>(length), result.data(), wide_length);
    return result;
}

bool target_matches() {
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(game_base());
    if (dos == nullptr || dos->e_magic != IMAGE_DOS_SIGNATURE) {
        return false;
    }
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(game_base() + dos->e_lfanew);
    return nt->Signature == IMAGE_NT_SIGNATURE &&
           nt->FileHeader.TimeDateStamp == EXPECTED_PE_TIMESTAMP &&
           nt->OptionalHeader.SizeOfImage == EXPECTED_IMAGE_SIZE;
}

void log_selected_province(const std::wstring& prefix, int32_t province) {
    const int32_t count = game_int32(PROVINCE_COUNT_RVA);
    if (province <= 0 || province > count || province > MAX_PROVINCE_ID) {
        wchar_t buffer[256]{};
        swprintf(buffer, L"%s: no valid selected province (tracked=%ld, province_count=%ld)", prefix.c_str(), province, count);
        log_line(buffer);
        return;
    }

    const auto* record = static_cast<const char*>(game_address(PROVINCE_ARRAY_RVA + static_cast<uintptr_t>(province) * PROVINCE_RECORD_SIZE));
    const std::wstring name = game_string(record, 96);
    const int16_t owner = *reinterpret_cast<const int16_t*>(record + 0x6A);
    wchar_t buffer[512]{};
    swprintf(buffer, L"%s: id=%ld name=\"%s\" owner=%d province_count=%ld",
             prefix.c_str(), province, name.c_str(), static_cast<int>(owner), count);
    log_line(buffer);
}

uint64_t province_value_hook(int32_t province, int32_t player) {
    if (player >= 0 && player < 500) {
        const int32_t previous_player = g_selected_player.exchange(player, std::memory_order_relaxed);
        if (previous_player != player) {
            wchar_t buffer[160]{};
            swprintf(buffer, L"TRACKED PLAYER CHANGED: id=%ld", player);
            log_line(buffer);
        }
    }
    if (province > 0 && province <= MAX_PROVINCE_ID) {
        const int32_t previous = g_selected_province.exchange(province, std::memory_order_relaxed);
        if (previous != province) {
            log_selected_province(L"TRACKED PROVINCE CHANGED", province);
        }
    }
    return g_original_province_value(province, player);
}

bool install_poll_event_hook() {
    auto* base = game_base();
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    const auto import_directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (import_directory.VirtualAddress == 0) {
        return false;
    }

    auto* descriptor = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + import_directory.VirtualAddress);
    for (; descriptor->Name != 0; ++descriptor) {
        const auto* dll_name = reinterpret_cast<const char*>(base + descriptor->Name);
        if (lstrcmpiA(dll_name, "SDL2.dll") != 0) {
            continue;
        }

        auto* original_thunk = reinterpret_cast<IMAGE_THUNK_DATA64*>(base + descriptor->OriginalFirstThunk);
        auto* import_slot = reinterpret_cast<IMAGE_THUNK_DATA64*>(base + descriptor->FirstThunk);
        for (; original_thunk->u1.AddressOfData != 0; ++original_thunk, ++import_slot) {
            if (IMAGE_SNAP_BY_ORDINAL64(original_thunk->u1.Ordinal)) {
                continue;
            }
            const auto* import_name = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base + original_thunk->u1.AddressOfData);
            if (lstrcmpA(reinterpret_cast<const char*>(import_name->Name), "SDL_PollEvent") != 0) {
                continue;
            }

            auto* slot = reinterpret_cast<void**>(&import_slot->u1.Function);
            g_original_poll_event = reinterpret_cast<SdlPollEvent>(*slot);
            DWORD old_protection = 0;
            if (!VirtualProtect(slot, sizeof(void*), PAGE_READWRITE, &old_protection)) {
                return false;
            }
            *slot = reinterpret_cast<void*>(&poll_event_hook);
            VirtualProtect(slot, sizeof(void*), old_protection, &old_protection);
            return true;
        }
    }
    return false;
}

bool install_province_hook(std::wstring& diagnostic) {
    MH_STATUS status = MH_Initialize();
    if (status != MH_OK && status != MH_ERROR_ALREADY_INITIALIZED) {
        diagnostic = ascii_text(MH_StatusToString(status));
        return false;
    }

    void* target = game_address(PROVINCE_VALUE_FUNCTION_RVA);
    status = MH_CreateHook(target, reinterpret_cast<void*>(&province_value_hook), reinterpret_cast<void**>(&g_original_province_value));
    if (status != MH_OK) {
        diagnostic = ascii_text(MH_StatusToString(status));
        return false;
    }
    status = MH_EnableHook(target);
    if (status != MH_OK) {
        diagnostic = ascii_text(MH_StatusToString(status));
        return false;
    }
    return true;
}

template <typename T>
T read_field(const unsigned char* address) {
    T value{};
    memcpy(&value, address, sizeof(T));
    return value;
}

std::wstring unit_type_name(int32_t type) {
    if (type < 0 || type > MAX_UNIT_TYPE) {
        return L"<invalid type>";
    }
    const auto* prototype = static_cast<const char*>(game_address(
        UNIT_PROTOTYPE_ARRAY_RVA + static_cast<uintptr_t>(type) * UNIT_PROTOTYPE_SIZE));
    return game_string(prototype, 96);
}

int32_t unit_sprite_id(int32_t type) {
    if (type < 0 || type > MAX_UNIT_TYPE) {
        return -1;
    }
    const auto* prototype = static_cast<const unsigned char*>(game_address(
        UNIT_PROTOTYPE_ARRAY_RVA + static_cast<uintptr_t>(type) * UNIT_PROTOTYPE_SIZE));
    const int32_t sprite_id = read_field<int32_t>(prototype + 0x24);
    return sprite_id >= 0 && sprite_id < 0x7FBC ? sprite_id : -1;
}

const unsigned char* unit_record_at(int32_t index) {
    return static_cast<const unsigned char*>(game_address(
        UNIT_ARRAY_RVA + static_cast<uintptr_t>(index) * UNIT_RECORD_SIZE));
}

void build_squad_commander_map_read_only() {
    g_squad_to_commander.clear();
    const int32_t highest_commander = game_int32(HIGHEST_COMMANDER_RVA);
    if (highest_commander < -1 || highest_commander > MAX_COMMANDER_INDEX) {
        return;
    }
    for (int32_t commander = 0; commander <= highest_commander; ++commander) {
        const uintptr_t record_offset = static_cast<uintptr_t>(commander) * COMMANDER_RECORD_SIZE;
        const int32_t unit_index = read_field<int32_t>(static_cast<const unsigned char*>(
            game_address(COMMANDER_UNIT_INDEX_TABLE_RVA + record_offset)));
        if (unit_index < 0) {
            continue;
        }
        const auto* squad_ids = static_cast<const unsigned char*>(
            game_address(COMMANDER_SQUAD_IDS_TABLE_RVA + record_offset));
        for (int32_t slot = 0; slot < COMMANDER_SQUAD_SLOTS; ++slot) {
            const int32_t squad_id = read_field<int32_t>(squad_ids + slot * sizeof(int32_t));
            if (squad_id >= 0) {
                g_squad_to_commander.emplace(squad_id, commander);
            }
        }
    }
}

int32_t find_commander_by_squad_id_read_only(int32_t squad_id) {
    if (squad_id < 0) {
        return -1;
    }
    const auto found = g_squad_to_commander.find(squad_id);
    return found == g_squad_to_commander.end() ? -1 : found->second;
}

int32_t commander_unit_index_read_only(int32_t commander) {
    if (commander < 0 || commander > MAX_COMMANDER_INDEX) {
        return -1;
    }
    return read_field<int32_t>(static_cast<const unsigned char*>(game_address(
        COMMANDER_UNIT_INDEX_TABLE_RVA + static_cast<uintptr_t>(commander) * COMMANDER_RECORD_SIZE)));
}

#include "turn_file_stage9a.inc"
#include "fatherland_stage9a.inc"

void dump_selected_army() {
    g_fatherland_panel_valid = false;
    g_fatherland_panel_province = -1;
    g_fatherland_panel_units.clear();
    g_fatherland_panel_commanders.clear();
    g_fatherland_squad_to_commander.clear();
    const int32_t province = g_selected_province.load(std::memory_order_relaxed);
    log_selected_province(L"ARMY DUMP PROVINCE", province);
    const int32_t province_count = game_int32(PROVINCE_COUNT_RVA);
    if (province <= 0 || province > province_count || province > MAX_PROVINCE_ID) {
        log_line(L"ARMY DUMP ABORTED: no valid selected province.");
        return;
    }

    const int32_t highest_unit = game_int32(HIGHEST_UNIT_RVA);
    const int32_t highest_commander = game_int32(HIGHEST_COMMANDER_RVA);
    if (highest_unit < -1 || highest_unit > MAX_UNIT_INDEX) {
        wchar_t buffer[256]{};
        swprintf(buffer, L"ARMY DUMP ABORTED: invalid highest unit index %ld.", highest_unit);
        log_line(buffer);
        return;
    }

    build_squad_commander_map_read_only();
    const auto* selected_province_record = static_cast<const unsigned char*>(game_address(
        PROVINCE_ARRAY_RVA + static_cast<uintptr_t>(province) * PROVINCE_RECORD_SIZE));
    const int32_t province_owner = read_field<int16_t>(selected_province_record + 0x6A);

    using GroupKey = std::tuple<int32_t, int32_t, int32_t>;
    std::map<GroupKey, int32_t> groups;
    std::map<int32_t, int32_t> independent_by_province;
    std::map<int32_t, int32_t> province_owner_by_province;
    int32_t selected_records = 0;
    int32_t selected_raw_records = 0;
    int32_t commanders = 0;

    for (int32_t index = 0; index <= highest_unit; ++index) {
        const auto* record = unit_record_at(index);
        const int16_t hp = read_field<int16_t>(record + 0x5A);
        const int16_t unit_province = read_field<int16_t>(record + 0x5C);
        const int16_t owner = read_field<int16_t>(record + 0x78);
        const int16_t type = read_field<int16_t>(record + 0x58);
        const int32_t squad_id = read_field<int32_t>(record - 0x08);
        const int32_t mount_link = read_field<int32_t>(record + 0x00);
        const int32_t own_commander = read_field<int32_t>(record + 0xB8);
        const int32_t resolved_commander = own_commander >= 0 ? own_commander :
            find_commander_by_squad_id_read_only(squad_id);
        const bool live = hp > 0 && type > 0;
        const bool primary_record = live && mount_link < 0;

        if (primary_record && unit_province > 0 && unit_province <= province_count) {
            if (owner == 0) {
                ++independent_by_province[unit_province];
            }
            if (owner == province_owner) {
                ++province_owner_by_province[unit_province];
            }
        }

        if (unit_province != province) {
            continue;
        }
        ++selected_raw_records;
        const std::wstring name = unit_type_name(type);
        wchar_t raw[768]{};
        swprintf(raw,
                 L"RAW UNIT: unit=%ld owner=%d type=%d hp=%d province=%d squad=%ld resolved_commander=%ld own_commander=%ld mount=%ld live=%ld primary=%ld name=\"%s\"",
                 index, static_cast<int>(owner), static_cast<int>(type), static_cast<int>(hp),
                 static_cast<int>(unit_province), squad_id, resolved_commander, own_commander,
                 mount_link, live ? 1 : 0, primary_record ? 1 : 0, name.c_str());
        log_line(raw);

        if (!primary_record) {
            continue;
        }
        ++selected_records;
        if (own_commander >= 0) {
            ++commanders;
            wchar_t buffer[640]{};
            swprintf(buffer, L"COMMANDER unit=%ld commander=%ld commander_table_unit=%ld owner=%d type=%d hp=%d name=\"%s\"",
                     index, own_commander, commander_unit_index_read_only(own_commander),
                     static_cast<int>(owner), static_cast<int>(type), static_cast<int>(hp), name.c_str());
            log_line(buffer);
        } else {
            ++groups[GroupKey(owner, resolved_commander, type)];
        }
    }

    wchar_t summary[640]{};
    swprintf(summary,
             L"ARMY DUMP SUMMARY: province=%ld highest_unit=%ld highest_commander=%ld squad_mappings=%llu raw_records=%ld live_primary=%ld commanders=%ld troop_records=%ld groups=%llu",
             province, highest_unit, highest_commander,
             static_cast<unsigned long long>(g_squad_to_commander.size()), selected_raw_records,
             selected_records, commanders, selected_records - commanders,
             static_cast<unsigned long long>(groups.size()));
    log_line(summary);

    for (const auto& entry : groups) {
        const auto [owner, commander, type] = entry.first;
        const std::wstring name = unit_type_name(type);
        wchar_t buffer[512]{};
        swprintf(buffer, L"TROOPS owner=%ld resolved_commander=%ld type=%ld count=%ld name=\"%s\"",
                 owner, commander, type, entry.second, name.c_str());
        log_line(buffer);
    }

    auto dump_distribution = [&](const wchar_t* label, int32_t owner,
                                 const std::map<int32_t, int32_t>& distribution) {
        int32_t total = 0;
        for (const auto& item : distribution) {
            total += item.second;
        }
        wchar_t total_line[256]{};
        swprintf(total_line, L"UNIT DISTRIBUTION: owner=%ld total=%ld provinces=%llu (%s)",
                 owner, total, static_cast<unsigned long long>(distribution.size()), label);
        log_line(total_line);
        for (const auto& item : distribution) {
            const auto* province_record = static_cast<const char*>(game_address(
                PROVINCE_ARRAY_RVA + static_cast<uintptr_t>(item.first) * PROVINCE_RECORD_SIZE));
            const std::wstring name = game_string(province_record, 96);
            wchar_t line[512]{};
            swprintf(line, L"UNIT LOCATION: owner=%ld province=%ld count=%ld name=\"%s\"",
                     owner, item.first, item.second, name.c_str());
            log_line(line);
        }
    };
    dump_distribution(L"independents", 0, independent_by_province);
    if (province_owner != 0) {
        dump_distribution(L"selected province owner", province_owner, province_owner_by_province);
    }
    if (!dump_independents_turn_file(province)) {
        dump_fatherland_armies(province);
    }
    log_line(L"ARMY DUMP COMPLETE");
}

#include "panel_stage13b.inc"

int poll_event_hook(void* event) {
    const int result = g_original_poll_event(event);
    if (result == 1 && event != nullptr) {
        const auto* bytes = static_cast<const unsigned char*>(event);
        uint32_t type = 0;
        memcpy(&type, bytes, sizeof(type));
        if (g_native_unit_view_active) {
            return result;
        }
        if (type == SDL_KEYDOWN_EVENT) {
            uint32_t timestamp = 0;
            uint32_t window_id = 0;
            uint32_t scancode = 0;
            int32_t keycode = 0;
            uint16_t modifiers = 0;
            const uint8_t repeat = bytes[13];
            memcpy(&timestamp, bytes + 4, sizeof(timestamp));
            memcpy(&window_id, bytes + 8, sizeof(window_id));
            memcpy(&scancode, bytes + 16, sizeof(scancode));
            memcpy(&keycode, bytes + 20, sizeof(keycode));
            memcpy(&modifiers, bytes + 24, sizeof(modifiers));

            if (scancode == SDL_SCANCODE_GRAVE_VALUE && repeat == 0) {
                wchar_t buffer[256]{};
                swprintf(buffer, L"HOTKEY GRAVE/BACKTICK DETECTED: timestamp=%lu window=%lu scancode=%lu keycode=%ld modifiers=0x%04X",
                         timestamp, window_id, scancode, keycode, modifiers);
                log_line(buffer);
                toggle_panel();
            } else if (scancode == SDL_SCANCODE_ESCAPE_VALUE && g_panel_visible && repeat == 0) {
                if (g_deployment_visible) {
                    close_deployment_view();
                    log_line(L"DEPLOYMENT CLOSED WITH ESC");
                } else {
                    g_panel_visible = false;
                    g_panel_scroll_drag = -1;
                    g_panel_scroll_drag_offset = 0;
                    log_line(L"PANEL CLOSED WITH ESC");
                }
                return 0;
            }
        } else if (process_panel_mouse_event(type, bytes)) {
            return 0;
        }
    }
    return result;
}

DWORD WINAPI initialization_thread(LPVOID) {
    Sleep(1000);
    open_log();
    log_line(L"Dominions 6 Native Scout - stage 13B native Prophet/Pretender icons");
    log_line(L"Build target: Dominions 6 version 6.40 x64");
    log_line(L"Executable: " + module_path(nullptr));
    log_line(L"Proxy: " + module_path(g_module));
    log_line(L"Executable base: " + pointer_string(game_base()));
    log_line(L"SDL2 base: " + pointer_string(GetModuleHandleW(L"SDL2.dll")));

    if (!target_matches()) {
        log_line(L"ERROR: UNKNOWN EXECUTABLE BUILD. Hooks were not installed.");
        return 0;
    }
    log_line(L"TARGET CHECK: MATCH");

    if (g_original_poll_event == nullptr && !install_poll_event_hook()) {
        log_line(L"ERROR: SDL_PollEvent import slot was not found or could not be patched.");
        return 0;
    }
    log_line(L"STATUS: INPUT HOOK INSTALLED");

    std::wstring hook_error;
    if (!install_province_hook(hook_error)) {
        log_line(L"ERROR: Province-value hook failed: " + hook_error);
        return 0;
    }
    log_line(L"Province-value original trampoline: " + pointer_string(reinterpret_cast<const void*>(g_original_province_value)));
    log_line(L"Province-value target: " + pointer_string(game_address(PROVINCE_VALUE_FUNCTION_RVA)));
    log_line(L"STATUS: PROVINCE HOOK INSTALLED");
    if (g_original_swap_window == nullptr && !install_swap_window_hook()) {
        log_line(L"ERROR: SDL_GL_SwapWindow import slot was not found or could not be patched.");
        return 0;
    }
    log_line(L"SDL_GL_SwapWindow original: " + pointer_string(reinterpret_cast<const void*>(g_original_swap_window)));
    log_line(L"STATUS: RENDER HOOK INSTALLED");
    log_line(L"Select a province on the strategic map and press ` (Grave/Backtick) to open the native army panel.");
    return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        DisableThreadLibraryCalls(module);
        HANDLE thread = CreateThread(nullptr, 0, initialization_thread, nullptr, 0, nullptr);
        if (thread != nullptr) {
            CloseHandle(thread);
        }
    }
    return TRUE;
}
