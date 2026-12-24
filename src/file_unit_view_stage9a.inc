// Full read-only native view for a serialized fatherland unit.
// Only temporary records created by the game are modified. File and live armies
// are never passed to a game loader or edited directly.

constexpr uintptr_t GAME_CREATE_UNIT_FUNCTION_RVA = 0xABC40;
constexpr uintptr_t GAME_CREATE_COMMANDER_FUNCTION_RVA = 0xA5350;
constexpr uintptr_t GAME_DELETE_UNIT_FUNCTION_RVA = 0xB9840;
constexpr uintptr_t COMMANDER_ARRAY_RVA = 0x8DC7E80;
constexpr uintptr_t TEMP_COMMANDER_MODE_RVA = 0x56DFF3C;

using GameCreateUnit = int32_t (*)(int32_t type, int32_t owner,
                                   int32_t province, uint32_t mode);
using GameCreateCommander = int32_t (*)(int32_t type, int32_t owner,
                                        int32_t province);
using GameDeleteUnit = void (*)(int32_t unit_index);

template <typename T>
void write_field(unsigned char* address, const T& value) {
    memcpy(address, &value, sizeof(T));
}

unsigned char* mutable_unit_record_at(int32_t index) {
    return static_cast<unsigned char*>(game_address(
        UNIT_ARRAY_RVA + static_cast<uintptr_t>(index) * UNIT_RECORD_SIZE));
}

struct SerializedUnitCopySegment {
    size_t file_offset;
    int32_t live_offset;
    size_t size;
};

// Exact FUN_1401195f0 mapping for format 0x281. The mount/rider link at file
// 0x4D and the runtime-only commander link at live +0xB8 are deliberately not
// copied: both are rebound to temporary native indices below.
constexpr SerializedUnitCopySegment SERIALIZED_UNIT_COPY_SEGMENTS[] = {
    {0x00, -0x28, 8},
    {0x08, -0x20, 8},
    {0x10, -0x18, 8},
    {0x18, -0x08, 4},
    {0x1C,  0x58, 2},
    {0x1E,  0x5A, 2},
    {0x20,  0x5C, 2},
    {0x22,  0x5E, 2},
    {0x24,  0x60, 2},
    {0x26,  0x62, 20},
    {0x3A,  0x76, 2},
    {0x3C,  0x78, 2},
    {0x3E, -0x04, 4},
    {0x42,  0x7A, 2},
    {0x44,  0x7C, 2},
    {0x46,  0x84, 1},
    {0x47,  0x7E, 2},
    {0x49,  0x80, 2},
    {0x4B,  0x82, 2},
    {0x51,  0x08, 80},
    {0xA1, -0x10, 8},
};

void copy_serialized_unit_fields(const TurnUnitRecord& source, int32_t temporary_unit) {
    unsigned char* destination = mutable_unit_record_at(temporary_unit);
    for (const SerializedUnitCopySegment& segment : SERIALIZED_UNIT_COPY_SEGMENTS) {
        memcpy(destination + segment.live_offset,
               source.serialized.data() + segment.file_offset,
               segment.size);
    }
}

const TurnUnitRecord* find_fatherland_panel_unit(int32_t unit_index) {
    for (const TurnUnitRecord& unit : g_fatherland_panel_units) {
        if (unit.index == unit_index) {
            return &unit;
        }
    }
    return nullptr;
}

int32_t copy_fatherland_mounts(const TurnUnitRecord& source, int32_t temporary_unit) {
    std::vector<const TurnUnitRecord*> serialized_mounts;
    for (const TurnUnitRecord& candidate : g_fatherland_panel_units) {
        if (candidate.mount_link == source.index && candidate.hp > 0 && candidate.type > 0) {
            serialized_mounts.push_back(&candidate);
        }
    }

    std::vector<int32_t> temporary_mounts;
    const int32_t highest_unit = game_int32(HIGHEST_UNIT_RVA);
    if (highest_unit >= 0 && highest_unit <= MAX_UNIT_INDEX) {
        for (int32_t index = 0; index <= highest_unit; ++index) {
            const unsigned char* record = unit_record_at(index);
            if (read_field<int32_t>(record + 0x00) == temporary_unit &&
                read_field<int16_t>(record + 0x5A) > 0 &&
                read_field<int16_t>(record + 0x58) > 0) {
                temporary_mounts.push_back(index);
            }
        }
    }

    std::vector<bool> used(serialized_mounts.size(), false);
    int32_t copied = 0;
    for (int32_t temporary_mount : temporary_mounts) {
        const int32_t native_type = read_field<int16_t>(unit_record_at(temporary_mount) + 0x58);
        for (size_t index = 0; index < serialized_mounts.size(); ++index) {
            if (!used[index] && serialized_mounts[index]->type == native_type) {
                copy_serialized_unit_fields(*serialized_mounts[index], temporary_mount);
                write_field<int32_t>(mutable_unit_record_at(temporary_mount) + 0x00, temporary_unit);
                write_field<int32_t>(mutable_unit_record_at(temporary_mount) + 0xB8, -1);
                used[index] = true;
                ++copied;
                break;
            }
        }
    }

    wchar_t diagnostic[512]{};
    swprintf(diagnostic,
             L"FILE-ONLY VIEW MOUNTS: source_unit=%ld temp_unit=%ld serialized=%llu native=%llu copied=%ld",
             source.index, temporary_unit,
             static_cast<unsigned long long>(serialized_mounts.size()),
             static_cast<unsigned long long>(temporary_mounts.size()), copied);
    log_line(diagnostic);
    return copied;
}

void open_file_only_unit_view(const PanelEntry& entry) {
    if (g_native_unit_view_active) {
        log_line(L"FILE-ONLY VIEW ABORTED: another native unit view is active.");
        return;
    }
    if (!g_fatherland_panel_valid || g_fatherland_panel_province != g_panel_province) {
        log_line(L"FILE-ONLY VIEW ABORTED: fatherland cache is stale or belongs to another province.");
        return;
    }

    const TurnUnitRecord* source = find_fatherland_panel_unit(entry.unit_index);
    if (source == nullptr || source->type != entry.type || source->owner != entry.owner ||
        source->province != g_panel_province || source->hp <= 0 || source->type <= 0) {
        wchar_t diagnostic[384]{};
        swprintf(diagnostic,
                 L"FILE-ONLY VIEW ABORTED: serialized unit is missing or mismatched (unit=%ld type=%ld province=%ld).",
                 entry.unit_index, entry.type, g_panel_province);
        log_line(diagnostic);
        return;
    }

    const TurnCommanderRecord* source_commander = nullptr;
    if (entry.commander) {
        if (source->own_commander < 0) {
            log_line(L"FILE-ONLY VIEW ABORTED: commander card has no serialized commander index.");
            return;
        }
        const auto found = g_fatherland_panel_commanders.find(source->own_commander);
        if (found == g_fatherland_panel_commanders.end() ||
            found->second.unit_index != source->index) {
            wchar_t diagnostic[384]{};
            swprintf(diagnostic,
                     L"FILE-ONLY VIEW ABORTED: serialized commander is missing or mismatched (unit=%ld commander=%ld).",
                     source->index, source->own_commander);
            log_line(diagnostic);
            return;
        }
        source_commander = &found->second;
    }

    const int32_t highest_unit_before = game_int32(HIGHEST_UNIT_RVA);
    const int32_t highest_commander_before = game_int32(HIGHEST_COMMANDER_RVA);
    const int32_t saved_turn = game_int32(CURRENT_TURN_RVA);
    const int32_t saved_commander_mode = read_field<int32_t>(
        static_cast<const unsigned char*>(game_address(TEMP_COMMANDER_MODE_RVA)));
    const auto create_unit = reinterpret_cast<GameCreateUnit>(
        game_address(GAME_CREATE_UNIT_FUNCTION_RVA));
    const auto create_commander = reinterpret_cast<GameCreateCommander>(
        game_address(GAME_CREATE_COMMANDER_FUNCTION_RVA));
    const auto delete_unit = reinterpret_cast<GameDeleteUnit>(
        game_address(GAME_DELETE_UNIT_FUNCTION_RVA));
    const auto view = reinterpret_cast<GameUnitViewFunction>(
        game_address(GAME_UNIT_VIEW_FUNCTION_RVA));

    g_native_unit_view_active = true;
    g_panel_visible = false;
    g_panel_scroll_drag = -1;
    g_panel_scroll_drag_offset = 0;
    write_field<int32_t>(static_cast<unsigned char*>(game_address(CURRENT_TURN_RVA)), -1);

    int32_t temporary_unit = -1;
    int32_t temporary_commander = -1;
    if (source_commander != nullptr) {
        write_field<int32_t>(static_cast<unsigned char*>(game_address(TEMP_COMMANDER_MODE_RVA)), 1);
        temporary_commander = create_commander(source->type, source->owner, source->province);
        write_field<int32_t>(static_cast<unsigned char*>(game_address(TEMP_COMMANDER_MODE_RVA)),
                             saved_commander_mode);
        if (temporary_commander >= 0 && temporary_commander <= MAX_COMMANDER_INDEX) {
            temporary_unit = commander_unit_index_read_only(temporary_commander);
        }
    } else {
        temporary_unit = create_unit(source->type, source->owner, source->province, 1);
    }

    if (temporary_unit < 0 || temporary_unit > MAX_UNIT_INDEX ||
        (source_commander != nullptr &&
         (temporary_commander < 0 || temporary_commander > MAX_COMMANDER_INDEX))) {
        write_field<int32_t>(static_cast<unsigned char*>(game_address(TEMP_COMMANDER_MODE_RVA)),
                             saved_commander_mode);
        write_field<int32_t>(static_cast<unsigned char*>(game_address(CURRENT_TURN_RVA)), saved_turn);
        g_native_unit_view_active = false;
        wchar_t diagnostic[512]{};
        swprintf(diagnostic,
                 L"FILE-ONLY VIEW CREATE FAILED: source_unit=%ld temp_unit=%ld temp_commander=%ld highest_unit=%ld->%ld highest_commander=%ld->%ld",
                 source->index, temporary_unit, temporary_commander,
                 highest_unit_before, game_int32(HIGHEST_UNIT_RVA),
                 highest_commander_before, game_int32(HIGHEST_COMMANDER_RVA));
        log_line(diagnostic);
        return;
    }

    unsigned char* temporary_record = mutable_unit_record_at(temporary_unit);
    const int32_t native_mount_link = read_field<int32_t>(temporary_record + 0x00);
    copy_serialized_unit_fields(*source, temporary_unit);
    write_field<int32_t>(temporary_record + 0x00, native_mount_link);
    write_field<int32_t>(temporary_record + 0xB8, temporary_commander);

    if (source_commander != nullptr) {
        unsigned char* commander_record = static_cast<unsigned char*>(game_address(
            COMMANDER_ARRAY_RVA + static_cast<uintptr_t>(temporary_commander) * COMMANDER_RECORD_SIZE));
        memcpy(commander_record + 0x24, source_commander->fixed_serialized.data(),
               source_commander->fixed_serialized.size());
        write_field<int32_t>(commander_record + 0x24, temporary_unit);
        memset(commander_record, 0, 0x24);
        const size_t name_bytes = std::min<size_t>(source_commander->name.size(), 0x23);
        if (name_bytes > 0) {
            memcpy(commander_record, source_commander->name.data(), name_bytes);
        }
    }

    copy_fatherland_mounts(*source, temporary_unit);

    wchar_t diagnostic[768]{};
    swprintf(diagnostic,
             L"FILE-ONLY VIEW OPEN: source_unit=%ld temp_unit=%ld source_commander=%ld temp_commander=%ld type=%ld owner=%ld hp=%ld province=%ld mode=0 flags=0",
             source->index, temporary_unit, source->own_commander, temporary_commander,
             source->type, source->owner, source->hp, source->province);
    log_line(diagnostic);

    // mode=0 suppresses equipment/army actions; flags=0 selects the full native
    // instance view rather than the prototype/magic-path presentation.
    view(static_cast<uint32_t>(temporary_unit), nullptr, 0, 0);
    log_line(L"FILE-ONLY VIEW WINDOW CLOSED");

    delete_unit(temporary_unit);
    write_field<int32_t>(static_cast<unsigned char*>(game_address(TEMP_COMMANDER_MODE_RVA)),
                         saved_commander_mode);
    write_field<int32_t>(static_cast<unsigned char*>(game_address(CURRENT_TURN_RVA)), saved_turn);
    g_native_unit_view_active = false;

    const int32_t highest_unit_after = game_int32(HIGHEST_UNIT_RVA);
    const int32_t highest_commander_after = game_int32(HIGHEST_COMMANDER_RVA);
    swprintf(diagnostic,
             L"FILE-ONLY VIEW CLEANUP: source_unit=%ld temp_unit=%ld highest_unit=%ld->%ld highest_commander=%ld->%ld current_turn=%ld",
             source->index, temporary_unit, highest_unit_before, highest_unit_after,
             highest_commander_before, highest_commander_after, game_int32(CURRENT_TURN_RVA));
    log_line(diagnostic);
    if (highest_unit_after != highest_unit_before ||
        highest_commander_after != highest_commander_before) {
        log_line(L"FILE-ONLY VIEW CLEANUP WARNING: a highest index differs from its pre-view value; do not force it manually.");
    }
}
