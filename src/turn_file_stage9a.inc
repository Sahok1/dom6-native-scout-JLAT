// Read-only parser for Dominions 6.40 turn files (format 0x281).
// All records are decoded into DLL-owned memory. No game serializer is called.

constexpr uintptr_t SAVE_ROOT_RVA = 0x43F17740;
constexpr uintptr_t LAST_SAVE_FILE_RVA = 0x5893E90;
constexpr uintptr_t CURRENT_GAME_NAME_RVA = 0x59C71B8;
constexpr uintptr_t CURRENT_TURN_RVA = 0x484BDA4;
constexpr uintptr_t CURRENT_GAME_NUMBER_RVA = 0x44111820;
constexpr uintptr_t INDEPENDENT_FILE_STEM_RVA = 0x2FDA66F;
constexpr uint32_t TURN_FILE_VERSION_640 = 0x281;
constexpr size_t MAX_TURN_FILE_BYTES = 128 * 1024 * 1024;

std::string bounded_string(const char* text, size_t maximum_length) {
    if (text == nullptr) {
        return {};
    }
    size_t length = 0;
    while (length < maximum_length && text[length] != '\0') {
        ++length;
    }
    return std::string(text, length);
}

std::string path_directory(const std::string& path) {
    const size_t separator = path.find_last_of("\\/");
    return separator == std::string::npos ? std::string() : path.substr(0, separator);
}

std::string path_join(const std::string& left, const std::string& right) {
    if (left.empty()) {
        return right;
    }
    if (left.back() == '\\' || left.back() == '/') {
        return left + right;
    }
    return left + "/" + right;
}

bool read_whole_file(const std::string& path, std::vector<unsigned char>& bytes, DWORD& error) {
    bytes.clear();
    error = ERROR_SUCCESS;
    HANDLE file = CreateFileA(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        error = GetLastError();
        return false;
    }
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(file, &size) || size.QuadPart < 0 ||
        static_cast<unsigned long long>(size.QuadPart) > MAX_TURN_FILE_BYTES) {
        error = GetLastError();
        if (error == ERROR_SUCCESS) {
            error = ERROR_FILE_TOO_LARGE;
        }
        CloseHandle(file);
        return false;
    }
    bytes.resize(static_cast<size_t>(size.QuadPart));
    size_t position = 0;
    while (position < bytes.size()) {
        const DWORD chunk = static_cast<DWORD>(std::min<size_t>(bytes.size() - position, 1024 * 1024));
        DWORD received = 0;
        if (!ReadFile(file, bytes.data() + position, chunk, &received, nullptr) || received == 0) {
            error = GetLastError();
            if (error == ERROR_SUCCESS) {
                error = ERROR_READ_FAULT;
            }
            CloseHandle(file);
            bytes.clear();
            return false;
        }
        position += received;
    }
    CloseHandle(file);
    return true;
}

class TurnFileReader {
public:
    explicit TurnFileReader(const std::vector<unsigned char>& bytes) : bytes_(bytes) {}

    size_t position() const { return position_; }
    size_t remaining() const { return position_ <= bytes_.size() ? bytes_.size() - position_ : 0; }
    bool good() const { return good_; }
    const std::string& error() const { return error_; }

    void fail(const char* reason) {
        if (good_) {
            good_ = false;
            error_ = reason;
        }
    }

    bool skip(size_t count) {
        if (!good_ || count > remaining()) {
            fail("unexpected end of file");
            return false;
        }
        position_ += count;
        return true;
    }

    bool read_bytes(unsigned char* destination, size_t count) {
        if (destination == nullptr || !good_ || count > remaining()) {
            fail("unexpected end of file while copying serialized data");
            return false;
        }
        memcpy(destination, bytes_.data() + position_, count);
        position_ += count;
        return true;
    }

    uint8_t u8() {
        if (!good_ || remaining() < 1) {
            fail("read u8 past end of file");
            return 0;
        }
        return bytes_[position_++];
    }

    int8_t i8() { return static_cast<int8_t>(u8()); }

    uint16_t u16() {
        const uint16_t low = u8();
        const uint16_t high = u8();
        return static_cast<uint16_t>(low | (high << 8));
    }

    int16_t i16() { return static_cast<int16_t>(u16()); }

    uint32_t u32() {
        const uint32_t low = u16();
        const uint32_t high = u16();
        return low | (high << 16);
    }

    int32_t i32() { return static_cast<int32_t>(u32()); }

    uint64_t u64() {
        const uint64_t low = u32();
        const uint64_t high = u32();
        return low | (high << 32);
    }

    int32_t read_count() {
        int32_t value = i8();
        if (value < -126) {
            value = i16();
        }
        return value;
    }

    void skip_xor_string(bool rolling) {
        // FUN_140073b90/FUN_140073c30 use 0x4F; FUN_140117290 uses rolling seed 0x78.
        uint8_t key = rolling ? 0x78 : 0x4F;
        size_t length = 0;
        while (good()) {
            const uint8_t decoded = u8() ^ key;
            if (rolling) {
                key = static_cast<uint8_t>(key + decoded);
            }
            ++length;
            if (decoded == 0) {
                return;
            }
            if (length > 1024 * 1024) {
                fail("unterminated encoded string");
                return;
            }
        }
    }

    std::string read_xor_string(bool rolling, size_t maximum_length) {
        std::string result;
        uint8_t key = rolling ? 0x78 : 0x4F;
        size_t length = 0;
        while (good()) {
            const uint8_t decoded = u8() ^ key;
            if (rolling) {
                key = static_cast<uint8_t>(key + decoded);
            }
            ++length;
            if (decoded == 0) {
                return result;
            }
            if (length > maximum_length) {
                fail("encoded string exceeds its destination limit");
                return {};
            }
            result.push_back(static_cast<char>(decoded));
        }
        return {};
    }

    void skip_sparse_bytes(int32_t maximum) {
        for (int32_t entries = 0; good() && entries <= maximum; ++entries) {
            const int32_t index = read_count();
            if (index == -1) {
                return;
            }
            if (index < 0 || index >= maximum) {
                fail("invalid sparse-array index");
                return;
            }
            u8();
        }
        if (good()) {
            fail("too many sparse-array entries");
        }
    }

    void skip_compressed_array(int32_t element_size, int32_t maximum_count) {
        const uint8_t file_element_size = u8();
        if (file_element_size < 1 || file_element_size > 8) {
            fail("invalid compressed-array element size");
            return;
        }
        const int32_t count = read_count();
        if (count < 0 || count > maximum_count) {
            fail("invalid compressed-array element count");
            return;
        }
        skip(static_cast<size_t>(count) * static_cast<size_t>(element_size));
    }

    void expect16(uint16_t expected, const char* label) {
        const uint16_t actual = u16();
        if (good() && actual != expected) {
            fail(label);
        }
    }

    void expect32(uint32_t expected, const char* label) {
        const uint32_t actual = u32();
        if (good() && actual != expected) {
            fail(label);
        }
    }

private:
    const std::vector<unsigned char>& bytes_;
    size_t position_ = 0;
    bool good_ = true;
    std::string error_;
};

void skip_province_281(TurnFileReader& reader, bool partial) {
    reader.skip_xor_string(false);
    reader.skip_xor_string(false);
    reader.skip(12 * 2);
    reader.skip(2);
    int16_t counts[4]{};
    for (int16_t& count : counts) {
        count = reader.i16();
    }
    // Only the first two fields size later arrays; the other two are independent signed data.
    for (int32_t index = 0; index < 2; ++index) {
        if (counts[index] < 0 || counts[index] > 1000) {
            reader.fail("invalid province array count");
            return;
        }
    }
    if (!partial) {
        reader.skip(3 * 2);
    }
    reader.skip(partial ? 10 : 4);
    reader.skip(7);
    reader.skip(2); // poptype, 16-bit since format 0x26A
    reader.skip(1);
    reader.expect16(0x163, "bad province magic 0x163");
    for (int32_t entries = 0; reader.good() && entries <= 5000; ++entries) {
        const int16_t player = reader.i16();
        if (player == -1) {
            break;
        }
        if (player < 0 || player >= 500) {
            reader.fail("invalid province player-magic index");
            return;
        }
        reader.skip(2);
        if (entries == 5000) {
            reader.fail("too many province player-magic entries");
            return;
        }
    }
    reader.skip(static_cast<size_t>(counts[0]) * 2);
    reader.skip(static_cast<size_t>(counts[1]) * 2);
    reader.skip(static_cast<size_t>(counts[0]) * 2);
    reader.skip(static_cast<size_t>(counts[1]) * 2);
    reader.skip(4 * 2);
    reader.skip(2 * 2);
    reader.skip(5 * 2);
    reader.skip(2);
    reader.skip(8);
    reader.skip(8);
    reader.skip(22 * 2);
    reader.skip(12 * 4);
    reader.skip_xor_string(false);
    reader.skip_xor_string(false);
    reader.skip(9 * 2);
    reader.skip(4);
    reader.skip(3);
    reader.skip(2 * 4);
    reader.skip(20 * 2);
    reader.skip(2);
    reader.skip_sparse_bytes(500);
    reader.skip(2);
    reader.skip_xor_string(false);
    reader.skip(4);
    reader.skip(2);
    const int16_t second_count_a = reader.i16();
    const int16_t second_count_b = reader.i16();
    if (second_count_a < 0 || second_count_a > 1000 || second_count_b < 0 || second_count_b > 1000) {
        reader.fail("invalid secondary province array count");
        return;
    }
    reader.skip(static_cast<size_t>(second_count_a) * 2);
    reader.skip(static_cast<size_t>(second_count_b) * 2);
    reader.skip(4 * 2);
    reader.skip(2 * 2);
    reader.skip(static_cast<size_t>(second_count_a) * 2);
    reader.skip(static_cast<size_t>(second_count_b) * 2);
    for (int32_t entries = 0; reader.good() && entries <= 6000; ++entries) {
        const int16_t site = reader.i16();
        if (site == -1) {
            break;
        }
        if (site < 0 || site >= 500) {
            reader.fail("invalid province site index");
            return;
        }
        reader.skip(2);
        if (entries == 6000) {
            reader.fail("too many province site entries");
            return;
        }
    }
    for (int32_t entries = 0; reader.good() && entries < 16; ++entries) {
        const int16_t type = reader.i16();
        if (type == 0) {
            reader.skip(1);
            reader.skip(2);
            reader.expect16(0x21A, "bad province magic 0x21A");
            return;
        }
        reader.skip(4);
    }
    reader.fail("unterminated province short list");
}

void skip_kingdom_281(TurnFileReader& reader) {
    reader.expect16(0x3102, "bad kingdom header");
    reader.skip(4);
    reader.skip(8 * 2);
    const int32_t laboratory_count = reader.i32();
    if (laboratory_count < 0 || laboratory_count > 1000) {
        reader.fail("invalid kingdom laboratory count");
        return;
    }
    reader.skip(static_cast<size_t>(laboratory_count) * 2);
    reader.skip(9 * 2);
    reader.skip(16 * 2);
    reader.skip(4);
    reader.skip(2);
    reader.skip(20 * 2);
    reader.skip_xor_string(false);
    reader.skip(10);
    reader.skip(0x51 * 2);
    reader.skip(2);
    const int32_t kings_count = reader.i32();
    if (kings_count < 100 || kings_count > 500) {
        reader.fail("invalid kingdom kings count");
        return;
    }
    reader.skip(static_cast<size_t>(kings_count) * 3 * 2);
    reader.skip(4);
    reader.skip(10);
    reader.skip(10 * 4);
    reader.skip_compressed_array(1, 500);
    reader.skip_compressed_array(1, 500);
    reader.skip_compressed_array(1, 500);
    reader.expect16(0x2286, "bad kingdom magic 0x2286");
}

void skip_research_281(TurnFileReader& reader) {
    for (int32_t entries = 0; reader.good() && entries <= 2000; ++entries) {
        if (reader.i16() == -1) {
            reader.skip(8 * 2);
            reader.skip(8 * 4);
            reader.skip(20 * 2);
            reader.skip_compressed_array(2, 1000);
            return;
        }
        if (entries == 2000) {
            reader.fail("too many research list entries");
            return;
        }
    }
}

constexpr size_t SERIALIZED_UNIT_SIZE_640 = 0xA9;
constexpr size_t SERIALIZED_COMMANDER_FIXED_SIZE_640 = 0xCD;

struct TurnUnitRecord {
    int32_t index = -1;
    uint64_t flags_before_prophet = 0;
    uint64_t prophet_flags = 0;
    uint64_t pretender_flags = 0;
    int32_t squad_id = -1;
    int16_t type = 0;
    int16_t hp = 0;
    int16_t province = -1;
    int16_t owner = -1;
    int32_t mount_link = -1;
    int32_t own_commander = -1;
    std::array<unsigned char, SERIALIZED_UNIT_SIZE_640> serialized{};
};

struct TurnCommanderRecord {
    int32_t index = -1;
    int32_t unit_index = -1;
    int32_t squad_ids[5] = {-1, -1, -1, -1, -1};
    std::string name;
    std::array<unsigned char, SERIALIZED_COMMANDER_FIXED_SIZE_640> fixed_serialized{};
};

TurnUnitRecord read_turn_unit_281(TurnFileReader& reader, int32_t index) {
    TurnUnitRecord unit;
    unit.index = index;
    reader.read_bytes(unit.serialized.data(), unit.serialized.size());
    unit.flags_before_prophet = read_field<uint64_t>(unit.serialized.data() + 0x00);
    unit.prophet_flags = read_field<uint64_t>(unit.serialized.data() + 0x08);
    unit.pretender_flags = read_field<uint64_t>(unit.serialized.data() + 0x10);
    unit.squad_id = read_field<int32_t>(unit.serialized.data() + 0x18);
    unit.type = read_field<int16_t>(unit.serialized.data() + 0x1C);
    unit.hp = read_field<int16_t>(unit.serialized.data() + 0x1E);
    unit.province = read_field<int16_t>(unit.serialized.data() + 0x20);
    unit.owner = read_field<int16_t>(unit.serialized.data() + 0x3C);
    unit.mount_link = read_field<int32_t>(unit.serialized.data() + 0x4D);
    return unit;
}

TurnCommanderRecord read_turn_commander_281(TurnFileReader& reader, int32_t index) {
    TurnCommanderRecord commander;
    commander.index = index;
    commander.name = reader.read_xor_string(false, 1000);
    reader.read_bytes(commander.fixed_serialized.data(), commander.fixed_serialized.size());
    commander.unit_index = read_field<int32_t>(commander.fixed_serialized.data() + 0x00);
    for (int32_t slot = 0; slot < COMMANDER_SQUAD_SLOTS; ++slot) {
        commander.squad_ids[slot] = read_field<int32_t>(
            commander.fixed_serialized.data() + 0x04 + slot * sizeof(int32_t));
    }
    return commander;
}

void log_turn_parse_error(const std::string& path, const TurnFileReader& reader) {
    wchar_t buffer[768]{};
    swprintf(buffer, L"2H PARSE ERROR: offset=%llu reason=\"%s\"",
             static_cast<unsigned long long>(reader.position()), ascii_text(reader.error().c_str()).c_str());
    log_line(buffer);
    log_line(L"2H REJECTED FILE: " + game_string(path.c_str(), path.size()));
}

bool parse_independents_turn_file(const std::vector<unsigned char>& bytes,
                                  const std::string& path,
                                  int32_t current_turn,
                                  int32_t current_game_number,
                                  int32_t selected_province) {
    TurnFileReader reader(bytes);
    const uint8_t expected_magic[6] = {0x01, 0x02, 0x04, 0x44, 0x4F, 0x4D};
    for (uint8_t expected : expected_magic) {
        if (reader.u8() != expected) {
            reader.fail("bad six-byte Dominions header");
            log_turn_parse_error(path, reader);
            return false;
        }
    }
    uint32_t header[8]{};
    for (uint32_t& value : header) {
        value = reader.u32();
    }
    wchar_t header_line[768]{};
    swprintf(header_line,
             L"2H HEADER: version=0x%X turn=%ld current_turn=%ld player=%ld game_number=%ld current_game_number=%ld field0=%lu field3=%lu field6=%lu field7=%lu",
             header[1], header[2], current_turn, header[5], header[4], current_game_number,
             header[0], header[3], header[6], header[7]);
    log_line(header_line);
    if (!reader.good() || header[1] != TURN_FILE_VERSION_640) {
        reader.fail("unsupported or truncated turn-file version");
        log_turn_parse_error(path, reader);
        return false;
    }
    if (header[5] != 0) {
        reader.fail("turn file does not belong to Independents player 0");
        log_turn_parse_error(path, reader);
        return false;
    }
    if (header[2] != static_cast<uint32_t>(current_turn)) {
        reader.fail("turn-file turn does not match the running game");
        log_turn_parse_error(path, reader);
        return false;
    }
    if (current_game_number < 0 || header[4] != static_cast<uint32_t>(current_game_number)) {
        reader.fail("turn-file game number does not match the running game");
        log_turn_parse_error(path, reader);
        return false;
    }

    reader.skip_xor_string(false);
    reader.skip_xor_string(true);
    reader.skip_xor_string(true);
    reader.skip(4);
    reader.expect32(0x3102, "bad turn-file header CHECK");

    int32_t province_records = 0;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (index < 0 || index > MAX_PROVINCE_ID || ++province_records > MAX_PROVINCE_ID + 1) {
            reader.fail("invalid partial-province section index");
            break;
        }
        skip_province_281(reader, true);
    }

    int32_t kingdom_records = 0;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (index < 0 || index >= 500 || ++kingdom_records > 500) {
            reader.fail("invalid kingdom/research section index");
            break;
        }
        skip_kingdom_281(reader);
        skip_research_281(reader);
    }

    std::vector<TurnUnitRecord> units;
    std::map<int32_t, size_t> unit_positions;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (index < 0 || index > MAX_UNIT_INDEX || unit_positions.find(index) != unit_positions.end() ||
            units.size() >= static_cast<size_t>(MAX_UNIT_INDEX) + 1) {
            reader.fail("invalid or duplicate unit section index");
            break;
        }
        unit_positions.emplace(index, units.size());
        units.push_back(read_turn_unit_281(reader, index));
    }

    std::vector<TurnCommanderRecord> commanders;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (index < 0 || index > MAX_COMMANDER_INDEX || commanders.size() >= static_cast<size_t>(MAX_COMMANDER_INDEX) + 1) {
            reader.fail("invalid commander section index");
            break;
        }
        commanders.push_back(read_turn_commander_281(reader, index));
    }

    int32_t message_records = 0;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (index < 0 || index >= 32 || ++message_records > 32) {
            reader.fail("invalid player-message section index");
            break;
        }
        reader.skip(2);
        reader.skip(1);
        reader.skip(4);
        reader.skip_xor_string(true);
    }
    if (reader.u8() == 1) {
        reader.skip_xor_string(true);
        reader.skip_xor_string(true);
    }
    reader.expect32(0x3102, "bad final turn-file CHECK");
    if (!reader.good()) {
        log_turn_parse_error(path, reader);
        return false;
    }

    std::map<int32_t, int32_t> squad_to_commander;
    for (const TurnCommanderRecord& commander : commanders) {
        const auto unit = unit_positions.find(commander.unit_index);
        if (unit != unit_positions.end()) {
            units[unit->second].own_commander = commander.index;
        }
        for (int32_t squad_id : commander.squad_ids) {
            if (squad_id >= 0) {
                squad_to_commander.emplace(squad_id, commander.index);
            }
        }
    }

    wchar_t summary[1024]{};
    swprintf(summary,
             L"2H PARSE OK: provinces=%ld kingdoms=%ld units=%llu commanders=%llu messages=%ld squad_mappings=%llu trailing_bytes=%llu",
             province_records, kingdom_records, static_cast<unsigned long long>(units.size()),
             static_cast<unsigned long long>(commanders.size()), message_records,
             static_cast<unsigned long long>(squad_to_commander.size()),
             static_cast<unsigned long long>(reader.remaining()));
    log_line(summary);

    std::map<int32_t, int32_t> independent_distribution;
    int32_t selected_raw = 0;
    int32_t selected_primary = 0;
    using GroupKey = std::tuple<int32_t, int32_t, int32_t>;
    std::map<GroupKey, int32_t> selected_groups;
    for (const TurnUnitRecord& unit : units) {
        const bool live = unit.hp > 0 && unit.type > 0;
        const bool primary = live && unit.mount_link < 0;
        if (primary && unit.owner == 0 && unit.province > 0 && unit.province <= MAX_PROVINCE_ID) {
            ++independent_distribution[unit.province];
        }
        if (unit.province != selected_province) {
            continue;
        }
        ++selected_raw;
        int32_t resolved_commander = unit.own_commander;
        if (resolved_commander < 0) {
            const auto found = squad_to_commander.find(unit.squad_id);
            resolved_commander = found == squad_to_commander.end() ? -1 : found->second;
        }
        const std::wstring name = unit_type_name(unit.type);
        const bool prophet = (unit.prophet_flags & 0x02000000ULL) != 0;
        const bool pretender = (unit.pretender_flags & 0x00000400ULL) != 0;
        wchar_t line[1024]{};
        swprintf(line,
                 L"2H UNIT: unit=%ld owner=%d type=%d hp=%d province=%d squad=%ld resolved_commander=%ld own_commander=%ld mount=%ld live=%ld primary=%ld prophet=%ld pretender=%ld name=\"%s\"",
                 unit.index, static_cast<int>(unit.owner), static_cast<int>(unit.type), static_cast<int>(unit.hp),
                 static_cast<int>(unit.province), unit.squad_id, resolved_commander, unit.own_commander,
                 unit.mount_link, live ? 1 : 0, primary ? 1 : 0, prophet ? 1 : 0, pretender ? 1 : 0, name.c_str());
        log_line(line);
        if (primary) {
            ++selected_primary;
            if (unit.own_commander < 0) {
                ++selected_groups[GroupKey(unit.owner, resolved_commander, unit.type)];
            }
        }
    }

    int32_t independent_total = 0;
    for (const auto& item : independent_distribution) {
        independent_total += item.second;
    }
    wchar_t distribution[512]{};
    swprintf(distribution, L"2H INDEPENDENTS: live_primary=%ld provinces=%llu selected_raw=%ld selected_primary=%ld",
             independent_total, static_cast<unsigned long long>(independent_distribution.size()),
             selected_raw, selected_primary);
    log_line(distribution);
    for (const auto& item : selected_groups) {
        const auto [owner, commander, type] = item.first;
        const std::wstring name = unit_type_name(type);
        wchar_t group[640]{};
        swprintf(group, L"2H TROOPS: owner=%ld resolved_commander=%ld type=%ld count=%ld name=\"%s\"",
                 owner, commander, type, item.second, name.c_str());
        log_line(group);
    }
    if (selected_raw == 0) {
        log_line(L"2H SELECTED PROVINCE: no unit records in this turn file.");
    }
    log_line(L"2H SOURCE ACCEPTED FOR DIAGNOSTICS ONLY; PANEL NOT CHANGED");
    return true;
}

bool dump_independents_turn_file(int32_t selected_province) {
    const std::string save_root = bounded_string(static_cast<const char*>(game_address(SAVE_ROOT_RVA)), 2500);
    const std::string last_save_file = bounded_string(static_cast<const char*>(game_address(LAST_SAVE_FILE_RVA)), 2500);
    const std::string game_name = bounded_string(static_cast<const char*>(game_address(CURRENT_GAME_NAME_RVA)), 32);
    const std::string independent_stem = bounded_string(static_cast<const char*>(game_address(INDEPENDENT_FILE_STEM_RVA)), 3000);
    const int32_t current_turn = game_int32(CURRENT_TURN_RVA);
    const int32_t current_game_number = game_int32(CURRENT_GAME_NUMBER_RVA);

    wchar_t metadata[256]{};
    swprintf(metadata, L"2H LOOKUP: current_turn=%ld current_game_number=%ld selected_province=%ld",
             current_turn, current_game_number, selected_province);
    log_line(metadata);
    log_line(L"2H SAVE ROOT: " + game_string(save_root.c_str(), save_root.size()));
    log_line(L"2H LAST GAME FILE: " + game_string(last_save_file.c_str(), last_save_file.size()));
    log_line(L"2H CURRENT GAME NAME: " + game_string(game_name.c_str(), game_name.size()));

    std::vector<std::string> candidates;
    auto add_candidate = [&](const std::string& path) {
        if (path.empty()) {
            return;
        }
        for (const std::string& existing : candidates) {
            if (lstrcmpiA(existing.c_str(), path.c_str()) == 0) {
                return;
            }
        }
        candidates.push_back(path);
    };
    const std::string file_name = independent_stem.empty() ? std::string("ind0.2h") : independent_stem + ".2h";
    const std::string last_directory = path_directory(last_save_file);
    if (!last_directory.empty()) {
        add_candidate(path_join(last_directory, file_name));
    }
    if (!save_root.empty() && !game_name.empty()) {
        add_candidate(path_join(path_join(save_root, game_name), file_name));
    }

    for (const std::string& candidate : candidates) {
        std::vector<unsigned char> bytes;
        DWORD error = ERROR_SUCCESS;
        if (!read_whole_file(candidate, bytes, error)) {
            wchar_t line[256]{};
            swprintf(line, L"2H FILE NOT READ: win32_error=%lu", error);
            log_line(line);
            log_line(L"2H CANDIDATE: " + game_string(candidate.c_str(), candidate.size()));
            continue;
        }
        wchar_t line[256]{};
        swprintf(line, L"2H FILE READ: bytes=%llu", static_cast<unsigned long long>(bytes.size()));
        log_line(line);
        log_line(L"2H CANDIDATE: " + game_string(candidate.c_str(), candidate.size()));
        if (parse_independents_turn_file(bytes, candidate, current_turn, current_game_number, selected_province)) {
            return true;
        }
    }
    log_line(L"2H RESULT: no current, valid Independents .2h file was found; no army was substituted.");
    return false;
}
