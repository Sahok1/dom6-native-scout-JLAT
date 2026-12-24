// Read-only fatherland prefix parser through the unit/commander army section.
// It never calls the game's fatherland loader and never writes game memory.

constexpr uintptr_t GAMEINFO_SE_RVA = 0x137ACD12;

// Selected-province records retained in DLL-owned memory for the next panel rebuild.
std::vector<TurnUnitRecord> g_fatherland_panel_units;
std::map<int32_t, TurnCommanderRecord> g_fatherland_panel_commanders;
std::map<int32_t, int32_t> g_fatherland_squad_to_commander;
int32_t g_fatherland_panel_province = -1;
bool g_fatherland_panel_valid = false;

uint8_t skip_gameinfo_281(TurnFileReader& reader, int32_t se) {
    // -1 is a valid empty-list sentinel: sized arrays remain, name loops execute zero times.
    if (se < -1 || se > 99) {
        reader.fail("invalid current game-info se value");
        return 0;
    }
    reader.skip(8);
    reader.skip(2);
    reader.skip(1);
    const uint8_t score_count = reader.u8();
    reader.skip(2);
    if (score_count > 20) {
        reader.fail("invalid game-info score count");
        return score_count;
    }
    reader.skip(static_cast<size_t>(se * 2 + 8) * 2);
    reader.skip(2);
    reader.skip(static_cast<size_t>(se * 4 + 5) * 4);
    for (int32_t index = 0; index <= se && reader.good(); ++index) {
        reader.skip_xor_string(false);
    }
    reader.skip(2 * 4);
    const int16_t map_count = reader.i16();
    if (map_count < -1 || map_count > 499) {
        reader.fail("invalid game-info map count");
        return score_count;
    }
    for (int32_t index = 0; index <= map_count && reader.good(); ++index) {
        reader.skip(2 * 2);
        reader.skip_xor_string(false);
        reader.skip_xor_string(false);
        reader.skip(2 * 4);
    }
    reader.skip_xor_string(false);
    reader.skip_xor_string(false);
    reader.skip(4 * 4);
    reader.skip(2);
    for (int32_t entries = 0; reader.good() && entries <= 10; ++entries) {
        const int16_t plane = reader.i16();
        if (plane == -1) {
            break;
        }
        if (plane < 0 || plane > 9) {
            reader.fail("invalid game-info plane dominion color index");
            return score_count;
        }
        reader.skip(4);
        if (entries == 10) {
            reader.fail("too many plane dominion colors");
            return score_count;
        }
    }
    reader.skip(2);
    reader.skip(4);
    reader.skip(2);
    reader.skip(3);
    reader.skip_xor_string(false);
    for (int32_t entries = 0; reader.good() && entries <= 100; ++entries) {
        if (reader.i16() == 0) {
            reader.expect16(0x1501, "bad game-info magic 0x1501");
            return score_count;
        }
        if (entries == 100) {
            reader.fail("too many version 0x281 game-info values");
            return score_count;
        }
    }
    reader.fail("unterminated game-info data");
    return score_count;
}

void skip_global_events_281(TurnFileReader& reader) {
    int32_t records = 0;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (++records > 1000) {
            reader.fail("too many global event records");
            return;
        }
        reader.skip(2 * 4);
    }
    reader.expect32(0x205B, "bad global event magic 0x205B");
}

void skip_plane_281(TurnFileReader& reader) {
    reader.skip_xor_string(false);
    reader.skip_xor_string(false);
    reader.skip_xor_string(false);
    reader.skip(1);
    reader.skip(3 * 4);
    reader.expect16(0x159A, "bad plane magic 0x159A");
}

void skip_endstats_281(TurnFileReader& reader) {
    const int32_t turns = reader.i32();
    const int32_t players = reader.i32();
    const int32_t provinces = reader.i32();
    if (turns < 0 || turns > 250 || players < 0 || players > 500 || provinces < 0 || provinces > 1990) {
        reader.fail("invalid endstats dimensions");
        return;
    }
    for (int32_t entries = 0; reader.good() && entries <= 125000; ++entries) {
        const int16_t turn = reader.i16();
        if (turn == -1) {
            const int16_t has_province_stats = reader.i16();
            if (has_province_stats != 0 && turns > 0) {
                const uint64_t values = static_cast<uint64_t>(turns) * static_cast<uint64_t>(provinces);
                if (values > 500000) {
                    reader.fail("endstats province array is too large");
                    return;
                }
                for (uint64_t index = 0; index < values && reader.good(); ++index) {
                    reader.skip(3 * 2 + 2);
                }
            }
            return;
        }
        if (turn < 0 || turn >= 250) {
            reader.fail("invalid sparse endstats turn");
            return;
        }
        const uint16_t player = reader.u16();
        if (player >= 500) {
            reader.fail("invalid sparse endstats player");
            return;
        }
        reader.skip(9 * 2);
        if (entries == 125000) {
            reader.fail("too many sparse endstats records");
            return;
        }
    }
}

bool read_fatherland_header(TurnFileReader& reader,
                            const std::string& path,
                            int32_t current_turn,
                            int32_t current_game_number) {
    const uint8_t expected_magic[6] = {0x01, 0x02, 0x04, 0x44, 0x4F, 0x4D};
    for (uint8_t expected : expected_magic) {
        if (reader.u8() != expected) {
            reader.fail("bad six-byte fatherland header");
            log_turn_parse_error(path, reader);
            return false;
        }
    }
    uint32_t header[8]{};
    for (uint32_t& value : header) {
        value = reader.u32();
    }
    wchar_t line[768]{};
    swprintf(line,
             L"FATHERLAND HEADER: version=0x%X turn=%ld current_turn=%ld player_field=%ld game_number=%ld current_game_number=%ld",
             header[1], header[2], current_turn, header[5], header[4], current_game_number);
    log_line(line);
    if (!reader.good() || header[1] != TURN_FILE_VERSION_640) {
        reader.fail("unsupported or truncated fatherland version");
        log_turn_parse_error(path, reader);
        return false;
    }
    if (header[5] != 0xFFFFFFFFU) {
        reader.fail("fatherland header player field is not -1");
        log_turn_parse_error(path, reader);
        return false;
    }
    if (header[2] != static_cast<uint32_t>(current_turn)) {
        reader.fail("fatherland turn does not match the running game");
        log_turn_parse_error(path, reader);
        return false;
    }
    if (current_game_number < 0 || header[4] != static_cast<uint32_t>(current_game_number)) {
        reader.fail("fatherland game number does not match the running game");
        log_turn_parse_error(path, reader);
        return false;
    }
    reader.skip_xor_string(false);
    reader.skip_xor_string(true);
    reader.skip_xor_string(true);
    reader.skip(4);
    reader.expect32(0x3102, "bad fatherland header CHECK");
    if (!reader.good()) {
        log_turn_parse_error(path, reader);
        return false;
    }
    return true;
}

bool parse_fatherland_armies(const std::vector<unsigned char>& bytes,
                             const std::string& path,
                             int32_t current_turn,
                             int32_t current_game_number,
                             int32_t selected_province) {
    TurnFileReader reader(bytes);
    if (!read_fatherland_header(reader, path, current_turn, current_game_number)) {
        return false;
    }
    const int32_t se = read_field<int16_t>(static_cast<const unsigned char*>(game_address(GAMEINFO_SE_RVA)));
    const uint8_t score_count = skip_gameinfo_281(reader, se);
    skip_global_events_281(reader);

    const int32_t player_passwords = reader.i32();
    if (player_passwords < 0 || player_passwords > 500) {
        reader.fail("invalid fatherland player-password count");
    }
    for (int32_t index = 0; index < player_passwords && reader.good(); ++index) {
        reader.skip_xor_string(true);
    }

    int32_t plane_records = 0;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (index < 0 || index > 9 || ++plane_records > 10) {
            reader.fail("invalid fatherland plane index");
            break;
        }
        skip_plane_281(reader);
    }
    reader.skip(2 * 2);
    reader.expect32(0x31F0, "bad fatherland plane-section magic 0x31F0");

    int32_t kingdom_records = 0;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (index < 0 || index >= 500 || ++kingdom_records > 500) {
            reader.fail("invalid fatherland kingdom index");
            break;
        }
        skip_kingdom_281(reader);
    }
    reader.skip(static_cast<size_t>(score_count) * 4);
    skip_endstats_281(reader);

    int32_t province_records = 0;
    while (reader.good()) {
        const int32_t index = reader.i32();
        if (!reader.good() || index < 0) {
            break;
        }
        if (index < 0 || index > MAX_PROVINCE_ID || ++province_records > MAX_PROVINCE_ID + 1) {
            reader.fail("invalid full-province section index");
            break;
        }
        skip_province_281(reader, false);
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
            reader.fail("invalid or duplicate fatherland unit index");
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
            reader.fail("invalid fatherland commander index");
            break;
        }
        commanders.push_back(read_turn_commander_281(reader, index));
    }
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
             L"FATHERLAND ARMY SECTION OK: se=%ld planes=%ld kingdoms=%ld provinces=%ld units=%llu commanders=%llu squad_mappings=%llu remaining_bytes=%llu",
             se, plane_records, kingdom_records, province_records,
             static_cast<unsigned long long>(units.size()), static_cast<unsigned long long>(commanders.size()),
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
        if (!primary) {
            continue;
        }
        ++selected_primary;
        if (unit.own_commander >= 0) {
            const std::wstring name = unit_type_name(unit.type);
            const bool prophet = (unit.prophet_flags & 0x02000000ULL) != 0;
            const bool pretender = (unit.pretender_flags & 0x00000400ULL) != 0;
            wchar_t line[1024]{};
            swprintf(line,
                     L"FL COMMANDER: unit=%ld owner=%d type=%d hp=%d commander=%ld mount=%ld prophet=%ld pretender=%ld name=\"%s\"",
                     unit.index, static_cast<int>(unit.owner), static_cast<int>(unit.type), static_cast<int>(unit.hp),
                     unit.own_commander, unit.mount_link, prophet ? 1 : 0, pretender ? 1 : 0, name.c_str());
            log_line(line);
        } else {
            ++selected_groups[GroupKey(unit.owner, resolved_commander, unit.type)];
        }
    }

    int32_t independent_total = 0;
    for (const auto& item : independent_distribution) {
        independent_total += item.second;
    }
    wchar_t distribution[512]{};
    swprintf(distribution, L"FL INDEPENDENTS: live_primary=%ld provinces=%llu selected_raw=%ld selected_primary=%ld",
             independent_total, static_cast<unsigned long long>(independent_distribution.size()),
             selected_raw, selected_primary);
    log_line(distribution);
    for (const auto& item : selected_groups) {
        const auto [owner, commander, type] = item.first;
        const std::wstring name = unit_type_name(type);
        wchar_t group[640]{};
        swprintf(group, L"FL TROOPS: owner=%ld resolved_commander=%ld type=%ld count=%ld name=\"%s\"",
                 owner, commander, type, item.second, name.c_str());
        log_line(group);
    }
    if (selected_raw == 0) {
        log_line(L"FL SELECTED PROVINCE: no unit records in fatherland.");
    }

    g_fatherland_panel_units.clear();
    for (const TurnUnitRecord& unit : units) {
        if (unit.province == selected_province) {
            g_fatherland_panel_units.push_back(unit);
        }
    }
    g_fatherland_panel_commanders.clear();
    for (const TurnCommanderRecord& commander : commanders) {
        const auto unit = unit_positions.find(commander.unit_index);
        if (unit != unit_positions.end() && units[unit->second].province == selected_province) {
            g_fatherland_panel_commanders.emplace(commander.index, commander);
        }
    }
    g_fatherland_squad_to_commander = squad_to_commander;
    g_fatherland_panel_province = selected_province;
    g_fatherland_panel_valid = true;
    wchar_t cache[512]{};
    swprintf(cache, L"FATHERLAND PANEL CACHE: province=%ld records=%llu commanders=%llu squad_mappings=%llu",
             selected_province, static_cast<unsigned long long>(g_fatherland_panel_units.size()),
             static_cast<unsigned long long>(g_fatherland_panel_commanders.size()),
             static_cast<unsigned long long>(g_fatherland_squad_to_commander.size()));
    log_line(cache);
    return true;
}

bool dump_fatherland_armies(int32_t selected_province) {
    const std::string save_root = bounded_string(static_cast<const char*>(game_address(SAVE_ROOT_RVA)), 2500);
    const std::string last_save_file = bounded_string(static_cast<const char*>(game_address(LAST_SAVE_FILE_RVA)), 2500);
    const std::string game_name = bounded_string(static_cast<const char*>(game_address(CURRENT_GAME_NAME_RVA)), 32);
    const int32_t current_turn = game_int32(CURRENT_TURN_RVA);
    const int32_t current_game_number = game_int32(CURRENT_GAME_NUMBER_RVA);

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
    const std::string last_directory = path_directory(last_save_file);
    if (!last_directory.empty()) {
        add_candidate(path_join(last_directory, "ftherlnd"));
    }
    if (!save_root.empty() && !game_name.empty()) {
        add_candidate(path_join(path_join(save_root, game_name), "ftherlnd"));
    }

    for (const std::string& candidate : candidates) {
        std::vector<unsigned char> bytes;
        DWORD error = ERROR_SUCCESS;
        if (!read_whole_file(candidate, bytes, error)) {
            wchar_t line[256]{};
            swprintf(line, L"FATHERLAND FILE NOT READ: win32_error=%lu", error);
            log_line(line);
            log_line(L"FATHERLAND CANDIDATE: " + game_string(candidate.c_str(), candidate.size()));
            continue;
        }
        wchar_t line[256]{};
        swprintf(line, L"FATHERLAND FILE READ: bytes=%llu", static_cast<unsigned long long>(bytes.size()));
        log_line(line);
        log_line(L"FATHERLAND CANDIDATE: " + game_string(candidate.c_str(), candidate.size()));
        if (parse_fatherland_armies(bytes, candidate, current_turn, current_game_number, selected_province)) {
            return true;
        }
    }
    log_line(L"FATHERLAND RESULT: no current, valid fatherland army section was found; no army was substituted.");
    return false;
}
