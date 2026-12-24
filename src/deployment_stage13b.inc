// Read-only, horizontally mirrored Position Army view.
// No native deployment/editor function is called and no game record is modified.

constexpr uintptr_t DEPLOYMENT_COMMANDER_ARRAY_RVA = 0x8DC7E80;
constexpr float DEPLOYMENT_GRID_WIDTH_CELLS = 42.0f;
constexpr float DEPLOYMENT_GRID_HEIGHT_CELLS = 27.2f;
constexpr float DEPLOYMENT_ORIGIN_CELLS = 13.6f;

struct DeploymentTypeLabel {
    int32_t type = 0;
    int32_t count = 0;
    std::string name;
};

struct DeploymentSquad {
    bool present = false;
    int32_t id = -1;
    int32_t x = 0;
    int32_t y = 0;
    int32_t order = 0;
    int32_t target = 0;
    int32_t formation = 0;
    int32_t battle_size = 0;
    int32_t unit_count = 0;
    std::vector<DeploymentTypeLabel> labels;
};

struct DeploymentView {
    bool valid = false;
    bool file_only = false;
    bool province_defence = false;
    int32_t defence_set = -1;
    int32_t commander = -1;
    int32_t unit_index = -1;
    int32_t owner = -1;
    int32_t x = 0;
    int32_t y = 0;
    int32_t order = 0;
    int32_t target = 0;
    int32_t commander_size = 1;
    int32_t sprite_id = -1;
    int32_t live_unit_count = 0;
    int32_t file_unit_count = 0;
    int32_t live_squad_count = 0;
    int32_t file_squad_count = 0;
    std::string name;
    std::array<DeploymentSquad, COMMANDER_SQUAD_SLOTS> squads{};
};

struct DeploymentUnit {
    bool live_source = false;
    int32_t index = -1;
    int32_t type = 0;
    int32_t squad_id = -1;
    int32_t mount_link = -1;
    int32_t own_commander = -1;
    int32_t owner = -1;
    uint64_t flags_before_prophet = 0;
    uint64_t prophet_flags = 0;
    uint64_t pretender_flags = 0;
};

DeploymentView g_deployment_view;
std::vector<DeploymentView> g_pd_deployment_views;
size_t g_pd_deployment_page = 0;
float g_deployment_previous_x = 0;
float g_deployment_previous_y = 0;
float g_deployment_next_x = 0;
float g_deployment_next_y = 0;
float g_deployment_page_button_width = 1;
float g_deployment_page_button_height = 1;
float g_deployment_exit_x = 0;
float g_deployment_exit_y = 0;
float g_deployment_exit_width = 1;
float g_deployment_exit_height = 1;

DeploymentUnit make_live_deployment_unit(int32_t index, const unsigned char* record) {
    DeploymentUnit unit;
    unit.live_source = true;
    unit.index = index;
    unit.type = read_field<int16_t>(record + 0x58);
    unit.squad_id = read_field<int32_t>(record - 0x08);
    unit.mount_link = read_field<int32_t>(record + 0x00);
    unit.own_commander = read_field<int32_t>(record + 0xB8);
    unit.owner = read_field<int16_t>(record + 0x78);
    unit.flags_before_prophet = read_field<uint64_t>(record - 0x28);
    unit.prophet_flags = read_field<uint64_t>(record - 0x20);
    unit.pretender_flags = read_field<uint64_t>(record - 0x18);
    return unit;
}

DeploymentUnit make_file_deployment_unit(const TurnUnitRecord& record) {
    DeploymentUnit unit;
    unit.index = record.index;
    unit.type = record.type;
    unit.squad_id = record.squad_id;
    unit.mount_link = record.mount_link;
    unit.own_commander = record.own_commander;
    unit.owner = record.owner;
    unit.flags_before_prophet = record.flags_before_prophet;
    unit.prophet_flags = record.prophet_flags;
    unit.pretender_flags = record.pretender_flags;
    return unit;
}

int32_t deployment_unit_size(const DeploymentUnit& unit) {
    const unsigned char* prototype = panel_unit_prototype(unit.type);
    if (prototype == nullptr) {
        return 1;
    }

    int32_t size = read_field<int16_t>(prototype + 0x2C);
    if ((unit.prophet_flags & 0x80000000ULL) != 0) {
        ++size;
    }

    if (unit.own_commander >= 0 && unit.own_commander <= MAX_COMMANDER_INDEX) {
        bool size_bonus = false;
        if (unit.live_source && unit.own_commander <= game_int32(HIGHEST_COMMANDER_RVA)) {
            const auto* commander = static_cast<const unsigned char*>(game_address(
                DEPLOYMENT_COMMANDER_ARRAY_RVA +
                static_cast<uintptr_t>(unit.own_commander) * COMMANDER_RECORD_SIZE));
            size_bonus = commander[0xB6] == 0x70;
        } else if (!unit.live_source) {
            const auto commander = g_fatherland_panel_commanders.find(unit.own_commander);
            size_bonus = commander != g_fatherland_panel_commanders.end() &&
                         commander->second.fixed_serialized[0x92] == 0x70;
        }
        if (size_bonus) {
            ++size;
        }
    }

    if ((unit.prophet_flags & 0x10000000000ULL) != 0 && size < 6) {
        ++size;
    }
    if ((unit.flags_before_prophet & 0x100000000ULL) != 0) {
        --size;
    }
    return std::clamp(size, 1, 10);
}

int32_t deployment_mounted_size(const DeploymentUnit& unit,
                                const std::vector<DeploymentUnit>& province_units) {
    const int32_t rider_size = deployment_unit_size(unit);
    if (unit.mount_link == -1) {
        return rider_size;
    }

    int32_t mount_size = 0;
    for (const DeploymentUnit& candidate : province_units) {
        if (candidate.mount_link == unit.index &&
            (candidate.pretender_flags & 0x1000000000000ULL) != 0) {
            mount_size += deployment_unit_size(candidate);
        }
    }
    return std::max(rider_size, std::min(mount_size, 10));
}

std::string deployment_target_name(int32_t target) {
    switch (target) {
        case 1: return "commanders";
        case 2: return "archers";
        case 3: return "cavalry";
        case 4: return "fliers";
        case 5: return "closest";
        case 7: return "magic users";
        case 8: return "large monsters";
        case 9: return "rear";
        default: return {};
    }
}

std::string deployment_order_name(int32_t order, int32_t target) {
    const std::string target_name = deployment_target_name(target);
    std::string result;
    switch (order) {
        case 1: result = "Attack"; break;
        case 2: result = "Fire"; break;
        case 3: result = "Fly Attack"; break;
        case 4: return "Guard Commander";
        case 5: return "Spells";
        case 6: result = "Hold and Attack"; break;
        case 7: return "Retreat";
        case 9: result = "Fire"; break;
        case 10: return "Stay Behind Troops";
        case 11: result = "Hold and Fire"; break;
        case 13: return "Advance and Spells";
        default: return "<set battle orders>";
    }
    if (!target_name.empty()) {
        result += " " + target_name;
    }
    if (order == 9) {
        result += " and keep distance";
    }
    return result;
}

const char* deployment_formation_name(int32_t formation) {
    switch (formation) {
        case 1: return "Line formation";
        case 2: return "Sparse line formation";
        case 3: return "Skirmish formation";
        case 4: return "Double line formation";
        default: return "Box formation";
    }
}

void append_deployment_label(DeploymentSquad& squad, int32_t type, int32_t count = 1) {
    for (DeploymentTypeLabel& label : squad.labels) {
        if (label.type == type) {
            label.count += count;
            return;
        }
    }
    DeploymentTypeLabel label;
    label.type = type;
    label.count = count;
    label.name = utf8(unit_type_name(type));
    squad.labels.push_back(std::move(label));
}

bool build_deployment_view(int32_t commander_index) {
    g_deployment_view = DeploymentView{};
    if (commander_index < 0 || commander_index > MAX_COMMANDER_INDEX) {
        return false;
    }

    DeploymentView view;
    view.commander = commander_index;
    std::array<int32_t, COMMANDER_SQUAD_SLOTS> squad_ids{};
    squad_ids.fill(-1);
    std::vector<DeploymentUnit> province_units;
    const TurnCommanderRecord* saved_commander = nullptr;
    if (g_fatherland_panel_valid && g_fatherland_panel_province == g_panel_province) {
        const auto saved = g_fatherland_panel_commanders.find(commander_index);
        if (saved != g_fatherland_panel_commanders.end()) {
            saved_commander = &saved->second;
        }
    }

    const bool live_commander = commander_index <= game_int32(HIGHEST_COMMANDER_RVA);
    if (live_commander) {
        const auto* commander = static_cast<const unsigned char*>(game_address(
            DEPLOYMENT_COMMANDER_ARRAY_RVA + static_cast<uintptr_t>(commander_index) * COMMANDER_RECORD_SIZE));
        const int32_t unit_index = read_field<int32_t>(commander + 0x24);
        if (unit_index >= 0 && unit_index <= game_int32(HIGHEST_UNIT_RVA) && unit_index <= MAX_UNIT_INDEX) {
            const auto* unit_record = unit_record_at(unit_index);
            if (read_field<int16_t>(unit_record + 0x5A) > 0 &&
                read_field<int16_t>(unit_record + 0x5C) == g_panel_province &&
                read_field<int32_t>(unit_record + 0xB8) == commander_index) {
                view.valid = true;
                view.unit_index = unit_index;
                view.x = static_cast<int8_t>(commander[0xE8]);
                view.y = static_cast<int8_t>(commander[0xE9]);
                view.order = static_cast<int8_t>(commander[0xEA]);
                view.target = static_cast<int8_t>(commander[0xEB]);
                for (int32_t slot = 0; slot < COMMANDER_SQUAD_SLOTS; ++slot) {
                    squad_ids[slot] = read_field<int32_t>(commander + 0x28 + slot * 4);
                    DeploymentSquad& squad = view.squads[slot];
                    squad.id = squad_ids[slot];
                    squad.x = static_cast<int8_t>(commander[0xD4 + slot]);
                    squad.y = static_cast<int8_t>(commander[0xD9 + slot]);
                    squad.order = static_cast<int8_t>(commander[0xDE + slot]);
                    squad.target = static_cast<int8_t>(commander[0xE3 + slot]);
                    squad.formation = static_cast<int8_t>(commander[0xEC + slot]);
                    if (squad.id >= 0) {
                        ++view.live_squad_count;
                    }
                }
                const std::wstring custom_name = game_string(reinterpret_cast<const char*>(commander), 0x24);
                view.name = custom_name == L"<empty>" ? std::string() : utf8(custom_name);
            }
        }
    }

    if (!view.valid) {
        if (saved_commander == nullptr) {
            return false;
        }
        const TurnCommanderRecord& source = *saved_commander;
        view.valid = true;
        view.file_only = true;
        view.unit_index = source.unit_index;
        view.x = static_cast<int8_t>(source.fixed_serialized[0xC4]);
        view.y = static_cast<int8_t>(source.fixed_serialized[0xC5]);
        view.order = static_cast<int8_t>(source.fixed_serialized[0xC6]);
        view.target = static_cast<int8_t>(source.fixed_serialized[0xC7]);
        view.name = source.name.empty() ? std::string() : utf8(game_string(source.name.c_str(), source.name.size() + 1));
        for (int32_t slot = 0; slot < COMMANDER_SQUAD_SLOTS; ++slot) {
            squad_ids[slot] = source.squad_ids[slot];
            DeploymentSquad& squad = view.squads[slot];
            squad.id = squad_ids[slot];
            squad.x = static_cast<int8_t>(source.fixed_serialized[0xB0 + slot]);
            squad.y = static_cast<int8_t>(source.fixed_serialized[0xB5 + slot]);
            squad.order = static_cast<int8_t>(source.fixed_serialized[0xBA + slot]);
            squad.target = static_cast<int8_t>(source.fixed_serialized[0xBF + slot]);
            squad.formation = static_cast<int8_t>(source.fixed_serialized[0xC8 + slot]);
            if (squad.id >= 0) {
                ++view.file_squad_count;
            }
        }
    }

    // Strategic-map live commander records can contain only the commander while
    // the selected current-turn ftherlnd retains the serialized squad links.
    // Supplement empty live slots without replacing any live squad metadata.
    if (!view.file_only && saved_commander != nullptr &&
        saved_commander->unit_index == view.unit_index) {
        const TurnCommanderRecord& source = *saved_commander;
        for (int32_t file_slot = 0; file_slot < COMMANDER_SQUAD_SLOTS; ++file_slot) {
            const int32_t file_id = source.squad_ids[file_slot];
            if (file_id < 0 ||
                std::find(squad_ids.begin(), squad_ids.end(), file_id) != squad_ids.end()) {
                continue;
            }

            int32_t target_slot = file_slot;
            if (squad_ids[target_slot] >= 0) {
                const auto empty = std::find(squad_ids.begin(), squad_ids.end(), -1);
                if (empty == squad_ids.end()) {
                    continue;
                }
                target_slot = static_cast<int32_t>(std::distance(squad_ids.begin(), empty));
            }

            squad_ids[target_slot] = file_id;
            DeploymentSquad& squad = view.squads[target_slot];
            squad.id = file_id;
            squad.x = static_cast<int8_t>(source.fixed_serialized[0xB0 + file_slot]);
            squad.y = static_cast<int8_t>(source.fixed_serialized[0xB5 + file_slot]);
            squad.order = static_cast<int8_t>(source.fixed_serialized[0xBA + file_slot]);
            squad.target = static_cast<int8_t>(source.fixed_serialized[0xBF + file_slot]);
            squad.formation = static_cast<int8_t>(source.fixed_serialized[0xC8 + file_slot]);
            ++view.file_squad_count;
        }
    }

    // The panel itself merges live and fatherland records. Deployment must use
    // the same union: live records win on duplicate unit indices, and mounts
    // retain their own source for Size/commander-marker calculations.
    std::map<int32_t, bool> live_unit_indices;
    const int32_t highest_unit = std::min(game_int32(HIGHEST_UNIT_RVA), MAX_UNIT_INDEX);
    province_units.reserve(256 + g_fatherland_panel_units.size());
    for (int32_t index = 0; index <= highest_unit; ++index) {
        const auto* record = unit_record_at(index);
        if (read_field<int16_t>(record + 0x5A) <= 0 || read_field<int16_t>(record + 0x58) <= 0 ||
            read_field<int16_t>(record + 0x5C) != g_panel_province) {
            continue;
        }
        province_units.push_back(make_live_deployment_unit(index, record));
        live_unit_indices[index] = true;
        ++view.live_unit_count;
    }
    if (g_fatherland_panel_valid && g_fatherland_panel_province == g_panel_province) {
        for (const TurnUnitRecord& record : g_fatherland_panel_units) {
            if (record.hp <= 0 || record.type <= 0 ||
                live_unit_indices.find(record.index) != live_unit_indices.end()) {
                continue;
            }
            province_units.push_back(make_file_deployment_unit(record));
            ++view.file_unit_count;
        }
    }

    const auto commander_unit = std::find_if(province_units.begin(), province_units.end(),
        [&](const DeploymentUnit& unit) { return unit.index == view.unit_index; });
    if (commander_unit == province_units.end()) {
        return false;
    }
    view.owner = commander_unit->owner;
    view.sprite_id = unit_sprite_id(commander_unit->type);
    if (view.name.empty()) {
        view.name = utf8(unit_type_name(commander_unit->type));
    }
    view.commander_size = deployment_mounted_size(*commander_unit, province_units);

    for (int32_t slot = 0; slot < COMMANDER_SQUAD_SLOTS; ++slot) {
        DeploymentSquad& squad = view.squads[slot];
        squad.present = squad.id >= 0;
        if (!squad.present) {
            continue;
        }
        for (const DeploymentUnit& unit : province_units) {
            if (unit.squad_id != squad.id || unit.mount_link >= 0) {
                continue;
            }
            ++squad.unit_count;
            squad.battle_size += deployment_mounted_size(unit, province_units);
            append_deployment_label(squad, unit.type);
        }
        if (squad.order == 4) {
            squad.battle_size += view.commander_size;
        }
    }

    g_deployment_view = std::move(view);
    return true;
}

int32_t pd_prototype_attribute(int32_t type, int32_t attribute) {
    const unsigned char* prototype = panel_unit_prototype(type);
    if (prototype == nullptr || attribute < 1) {
        return 0;
    }
    // FUN_1401c4810: up to 48 key/value pairs at prototype+0x40, 16 bytes each.
    for (int32_t pair = 0; pair < 48; ++pair) {
        const uintptr_t offset = 0x40 + static_cast<uintptr_t>(pair) * 16;
        const int64_t key = read_field<int64_t>(prototype + offset);
        if (key == 0) {
            break;
        }
        if (key == attribute) {
            return read_field<int32_t>(prototype + offset + 8);
        }
    }
    return 0;
}

int32_t pd_prototype_size(int32_t type) {
    const unsigned char* prototype = panel_unit_prototype(type);
    if (prototype == nullptr) {
        return 1;
    }
    return std::clamp(static_cast<int32_t>(read_field<int16_t>(prototype + 0x2C)), 1, 10);
}

int32_t pd_prototype_mounted_size(int32_t type, bool commander) {
    const int32_t rider_size = pd_prototype_size(type);
    const int32_t mount_type = pd_prototype_attribute(type, 0x3F7);
    if (mount_type <= 0 || mount_type > MAX_UNIT_TYPE) {
        return rider_size;
    }

    const int32_t raw_count = pd_prototype_attribute(type, 0x3F8);
    // Ordinary units cap the attribute at 9 in FUN_1400abd20. Commander creation
    // has no such cap, but ten Size-1 mounts already reach the final clamp.
    const int32_t mount_count = commander ? std::clamp(raw_count, 1, 10)
                                          : std::clamp(raw_count, 1, 9);
    const int32_t mount_size = mount_count * pd_prototype_size(mount_type);
    return std::max(rider_size, std::min(mount_size, 10));
}

bool build_pd_deployment_views(int32_t set_number) {
    g_deployment_view = DeploymentView{};
    g_pd_deployment_views.clear();
    g_pd_deployment_page = 0;
    if (g_panel_pd_random_battle_set || set_number < 0 || set_number >= 2 ||
        !g_panel_defence_set_valid[set_number] ||
        g_panel_province <= 0 || g_panel_province > game_int32(PROVINCE_COUNT_RVA)) {
        return false;
    }

    const int32_t scale = set_number == 0 ? g_panel_defence_value : g_panel_defence_value - 19;
    if (scale <= 0) {
        return false;
    }
    const auto* province_record = static_cast<const unsigned char*>(game_address(
        PROVINCE_ARRAY_RVA + static_cast<uintptr_t>(g_panel_province) * PROVINCE_RECORD_SIZE));
    const int32_t owner = read_field<int16_t>(province_record + 0x6A);
    const DefenceSet& set = g_panel_defence_sets[set_number];
    DeploymentView* current = nullptr;

    for (int32_t slot = 0; slot < GAME_DEFENCE_SLOTS; ++slot) {
        const int32_t special_type = set.special_types[slot];
        if (special_type > 0 && special_type <= MAX_UNIT_TYPE) {
            DeploymentView view;
            view.valid = true;
            view.province_defence = true;
            view.defence_set = set_number;
            view.commander = -1000 - set_number * GAME_DEFENCE_SLOTS - slot;
            view.owner = owner;
            view.commander_size = pd_prototype_mounted_size(special_type, true);
            view.sprite_id = unit_sprite_id(special_type);
            view.name = utf8(unit_type_name(special_type));
            g_pd_deployment_views.push_back(std::move(view));
            current = &g_pd_deployment_views.back();
        }

        const int64_t scaled_count = (static_cast<int64_t>(set.counts[slot]) * scale) / 10;
        const int32_t troop_type = set.troop_types[slot];
        if (troop_type <= 0 || troop_type > MAX_UNIT_TYPE || scaled_count <= 0 ||
            scaled_count > 1000000) {
            continue;
        }
        if (current == nullptr) {
            wchar_t diagnostic[384]{};
            swprintf(diagnostic,
                     L"PD DEPLOYMENT UNATTACHED: set=%ld slot=%ld type=%ld count=%lld; battle has no current temporary commander",
                     set_number, slot, troop_type, static_cast<long long>(scaled_count));
            log_line(diagnostic);
            continue;
        }

        int32_t squad_slot = 0;
        bool free_slot = false;
        for (int32_t candidate = 0; candidate < COMMANDER_SQUAD_SLOTS; ++candidate) {
            if (!current->squads[candidate].present) {
                squad_slot = candidate;
                free_slot = true;
                break;
            }
        }
        // FUN_1400ac1c0 reuses squad slot 0 when all five slots are occupied.
        if (!free_slot) {
            squad_slot = 0;
        }
        DeploymentSquad& squad = current->squads[squad_slot];
        squad.present = true;
        squad.id = squad_slot;
        squad.unit_count += static_cast<int32_t>(scaled_count);
        squad.battle_size += static_cast<int32_t>(scaled_count) *
                             pd_prototype_mounted_size(troop_type, false);
        append_deployment_label(squad, troop_type, static_cast<int32_t>(scaled_count));
    }

    if (g_pd_deployment_views.empty()) {
        return false;
    }
    g_deployment_view = g_pd_deployment_views.front();
    return true;
}

void set_pd_deployment_page(size_t page) {
    if (page >= g_pd_deployment_views.size()) {
        return;
    }
    g_pd_deployment_page = page;
    g_deployment_view = g_pd_deployment_views[page];
    wchar_t diagnostic[512]{};
    swprintf(diagnostic, L"PD DEPLOYMENT PAGE: set=%ld page=%llu/%llu commander=\"%s\"",
             g_deployment_view.defence_set + 1,
             static_cast<unsigned long long>(page + 1),
             static_cast<unsigned long long>(g_pd_deployment_views.size()),
             ascii_text(g_deployment_view.name.c_str()).c_str());
    log_line(diagnostic);
}

void close_deployment_view() {
    g_deployment_visible = false;
}

void open_deployment_view(int32_t commander_index) {
    if (!g_panel_intel_available || g_panel_intel_accuracy > 30) {
        log_line(L"DEPLOYMENT BLOCKED: insufficient native scout accuracy.");
        return;
    }
    const bool pd = commander_index >= -3 && commander_index <= -2;
    const bool built = pd ? build_pd_deployment_views(-commander_index - 2)
                          : build_deployment_view(commander_index);
    if (!built) {
        wchar_t diagnostic[256]{};
        swprintf(diagnostic, L"DEPLOYMENT OPEN FAILED: commander=%ld province=%ld", commander_index, g_panel_province);
        log_line(diagnostic);
        return;
    }
    if (!pd) {
        g_pd_deployment_views.clear();
        g_pd_deployment_page = 0;
    }
    g_panel_scroll_drag = -1;
    g_panel_scroll_drag_offset = 0;
    g_deployment_visible = true;
    wchar_t diagnostic[768]{};
    swprintf(diagnostic,
             L"DEPLOYMENT OPEN: commander=%ld unit=%ld owner=%ld file_only=%ld live_units=%ld file_units=%ld live_squads=%ld file_squads=%ld pd=%ld set=%ld page=%llu/%llu pos=%ld,%ld order=%ld/%ld name=\"%s\"",
             g_deployment_view.commander, g_deployment_view.unit_index, g_deployment_view.owner,
             g_deployment_view.file_only ? 1 : 0, g_deployment_view.live_unit_count,
             g_deployment_view.file_unit_count, g_deployment_view.live_squad_count,
             g_deployment_view.file_squad_count, g_deployment_view.province_defence ? 1 : 0,
             g_deployment_view.defence_set + 1,
             static_cast<unsigned long long>(pd ? g_pd_deployment_page + 1 : 0),
             static_cast<unsigned long long>(pd ? g_pd_deployment_views.size() : 0),
             g_deployment_view.x, g_deployment_view.y,
             g_deployment_view.order, g_deployment_view.target, ascii_text(g_deployment_view.name.c_str()).c_str());
    log_line(diagnostic);
    for (const DeploymentSquad& squad : g_deployment_view.squads) {
        if (!squad.present) {
            continue;
        }
        swprintf(diagnostic,
                 L"DEPLOYMENT SQUAD: id=%ld pos=%ld,%ld units=%ld battle_size=%ld order=%ld/%ld formation=%ld labels=%llu name=\"%s\"",
                 squad.id, squad.x, squad.y, squad.unit_count, squad.battle_size, squad.order, squad.target,
                 squad.formation, static_cast<unsigned long long>(squad.labels.size()),
                 ascii_text(deployment_formation_name(squad.formation)).c_str());
        log_line(diagnostic);
    }
}

void draw_deployment_ellipse(float center_x, float center_y, float radius_x, float radius_y,
                             float r, float g, float b, float a) {
    glDisable(GL_TEXTURE_2D);
    glColor4f(r, g, b, a);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(center_x, center_y);
    constexpr float PI = 3.14159265358979323846f;
    for (int32_t segment = 0; segment <= 40; ++segment) {
        const float angle = static_cast<float>(segment) * (2.0f * PI / 40.0f);
        glVertex2f(center_x + std::cos(angle) * radius_x,
                   center_y + std::sin(angle) * radius_y);
    }
    glEnd();
}

void draw_deployment_text(const std::string& text, float x, float y) {
    const SdlColor shadow{0, 0, 0, 255};
    const SdlColor white{245, 245, 235, 255};
    draw_text(text, x + 1.0f, y + 1.0f, shadow);
    draw_text(text, x, y, white);
}

void deployment_squad_dimensions(const DeploymentSquad& squad, float cell,
                                 float& width, float& height) {
    const int32_t displayed_size = scout_geometry_estimate(
        squad.battle_size, g_deployment_view.owner, g_deployment_view.commander, 0, squad.id);
    const float count = static_cast<float>(std::max(0, displayed_size));
    if (squad.formation == 1 || squad.formation == 2 || squad.formation == 4) {
        const float factor = squad.formation == 1 ? 0.3f : (squad.formation == 2 ? 0.6f : 0.15f);
        width = std::max(1.0f, cell * (squad.formation == 4 ? 2.0f : 1.0f));
        height = std::max(1.0f, std::max(10.0f, count) * factor * cell);
    } else {
        const float formation_count = squad.formation == 3 ? count * 2.0f : count;
        width = std::max(1.0f, std::sqrt(formation_count * 0.3f) * cell);
        height = width;
    }
}

void render_deployment_overlay(void* window) {
    if (!g_deployment_visible || !g_deployment_view.valid) {
        return;
    }
    if (!initialize_renderer()) {
        g_deployment_visible = false;
        g_panel_visible = false;
        return;
    }

    g_sdl_get_window_size(window, &g_window_width, &g_window_height);
    GLint previous_active_texture = static_cast<GLint>(GL_TEXTURE0_VALUE);
    if (g_gl_active_texture != nullptr) {
        glGetIntegerv(GL_ACTIVE_TEXTURE_VALUE, &previous_active_texture);
        g_gl_active_texture(GL_TEXTURE0_VALUE);
    }
    GLint previous_unpack_buffer = 0;
    if (g_gl_bind_buffer != nullptr) {
        glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING_VALUE, &previous_unpack_buffer);
        g_gl_bind_buffer(GL_PIXEL_UNPACK_BUFFER_VALUE, 0);
    }
    GLint viewport[4]{};
    glGetIntegerv(GL_VIEWPORT, viewport);
    g_drawable_width = viewport[2] > 0 ? viewport[2] : g_window_width;
    g_drawable_height = viewport[3] > 0 ? viewport[3] : g_window_height;
    if (g_window_width <= 0) g_window_width = g_drawable_width;
    if (g_window_height <= 0) g_window_height = g_drawable_height;

    g_gl_push_attrib(GL_ALL_ATTRIB_BITS);
    g_gl_push_client_attrib(GL_CLIENT_ALL_ATTRIB_BITS);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    g_gl_ortho(0.0, static_cast<double>(g_drawable_width), static_cast<double>(g_drawable_height), 0.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    const float screen_width = static_cast<float>(g_drawable_width);
    const float screen_height = static_cast<float>(g_drawable_height);
    const float frame_x = 10.0f;
    const float frame_y = 10.0f;
    const float frame_width = std::max(320.0f, screen_width - 20.0f);
    const float frame_height = std::max(240.0f, screen_height - 20.0f);
    const SdlColor title{242, 224, 176, 255};
    const SdlColor muted{190, 194, 190, 255};

    draw_rectangle(0.0f, 0.0f, screen_width, screen_height, 0.018f, 0.024f, 0.020f, 1.0f);
    draw_rectangle(frame_x, frame_y, frame_width, frame_height, 0.055f, 0.045f, 0.040f, 1.0f);
    draw_frame(frame_x, frame_y, frame_width, frame_height, 3.0f, 0.62f, 0.57f, 0.42f, 1.0f);
    draw_rectangle(frame_x + 4.0f, frame_y + 4.0f, frame_width - 8.0f, 44.0f,
                   0.20f, 0.17f, 0.12f, 1.0f);
    char heading[768]{};
    if (g_deployment_view.province_defence) {
        snprintf(heading, sizeof(heading), "Position Army · PD %s · %s · %llu/%llu · read-only",
                 g_deployment_view.defence_set == 0 ? "I" : "II",
                 g_deployment_view.name.c_str(),
                 static_cast<unsigned long long>(g_pd_deployment_page + 1),
                 static_cast<unsigned long long>(g_pd_deployment_views.size()));
    } else {
        snprintf(heading, sizeof(heading), "Position Army · %s · read-only", g_deployment_view.name.c_str());
    }
    draw_text(heading, frame_x + 18.0f, frame_y + 13.0f, title);

    const float commander_card = 78.0f;
    const float commander_x = frame_x + frame_width - commander_card - 18.0f;
    const float commander_y = frame_y + 55.0f;
    draw_rectangle(commander_x, commander_y, commander_card, commander_card,
                   0.10f, 0.085f, 0.075f, 1.0f);
    draw_game_sprite(GAME_UNIT_SPRITE_CATEGORY, g_deployment_view.sprite_id,
                     commander_x + 5.0f, commander_y + 17.0f, commander_card - 10.0f, commander_card - 22.0f);
    draw_frame(commander_x, commander_y, commander_card, commander_card, 1.0f,
               0.36f, 0.31f, 0.22f, 1.0f);
    draw_deployment_text(g_deployment_view.name, commander_x + 4.0f, commander_y + 3.0f);

    const float order_x = frame_x + 18.0f;
    const float order_y = commander_y + 18.0f;
    const float order_width = std::max(100.0f, commander_x - order_x - 12.0f);
    draw_rectangle(order_x, order_y, order_width, 30.0f, 0.035f, 0.030f, 0.027f, 1.0f);
    draw_deployment_text(deployment_order_name(g_deployment_view.order, g_deployment_view.target),
                         order_x + 7.0f, order_y + 5.0f);

    g_deployment_page_button_width = 86.0f;
    g_deployment_page_button_height = 24.0f;
    g_deployment_previous_x = order_x;
    g_deployment_previous_y = order_y + 38.0f;
    g_deployment_next_x = order_x + 94.0f;
    g_deployment_next_y = g_deployment_previous_y;
    if (g_deployment_view.province_defence && g_pd_deployment_views.size() > 1) {
        draw_rectangle(g_deployment_previous_x, g_deployment_previous_y,
                       g_deployment_page_button_width, g_deployment_page_button_height,
                       0.10f, 0.075f, 0.055f, 1.0f);
        draw_frame(g_deployment_previous_x, g_deployment_previous_y,
                   g_deployment_page_button_width, g_deployment_page_button_height,
                   1.0f, 0.55f, 0.40f, 0.20f, 1.0f);
        draw_text("< Prev", g_deployment_previous_x + 16.0f, g_deployment_previous_y + 2.0f, title);
        draw_rectangle(g_deployment_next_x, g_deployment_next_y,
                       g_deployment_page_button_width, g_deployment_page_button_height,
                       0.10f, 0.075f, 0.055f, 1.0f);
        draw_frame(g_deployment_next_x, g_deployment_next_y,
                   g_deployment_page_button_width, g_deployment_page_button_height,
                   1.0f, 0.55f, 0.40f, 0.20f, 1.0f);
        draw_text("Next >", g_deployment_next_x + 14.0f, g_deployment_next_y + 2.0f, title);
        char page_text[128]{};
        snprintf(page_text, sizeof(page_text), "PD commanders: %llu / %llu",
                 static_cast<unsigned long long>(g_pd_deployment_page + 1),
                 static_cast<unsigned long long>(g_pd_deployment_views.size()));
        draw_deployment_text(page_text, g_deployment_next_x + 100.0f, g_deployment_next_y + 3.0f);
    }

    const float available_grid_width = frame_width - 36.0f;
    const float available_grid_height = std::max(100.0f, frame_height - 190.0f);
    const float cell = std::max(2.0f, std::min(available_grid_width / DEPLOYMENT_GRID_WIDTH_CELLS,
                                               available_grid_height / DEPLOYMENT_GRID_HEIGHT_CELLS));
    const float grid_width = cell * DEPLOYMENT_GRID_WIDTH_CELLS;
    const float grid_height = cell * DEPLOYMENT_GRID_HEIGHT_CELLS;
    const float grid_x = frame_x + (frame_width - grid_width) * 0.5f;
    const float grid_y = commander_y + commander_card + 8.0f +
                         std::max(0.0f, (available_grid_height - grid_height) * 0.5f);
    const float origin_y = grid_y + DEPLOYMENT_ORIGIN_CELLS * cell;
    auto screen_position = [&](int32_t x, int32_t y, float& screen_x, float& screen_y) {
        screen_x = grid_x + (DEPLOYMENT_GRID_WIDTH_CELLS - DEPLOYMENT_ORIGIN_CELLS -
                             static_cast<float>(x)) * cell;
        screen_y = origin_y - static_cast<float>(y) * cell;
    };

    draw_rectangle(grid_x, grid_y, grid_width, grid_height, 0.004f, 0.030f, 0.009f, 1.0f);
    draw_rectangle(grid_x + 15.0f * cell, grid_y, 27.0f * cell, grid_height,
                   0.085f, 0.16f, 0.095f, 1.0f);
    for (int32_t native_line = -10; native_line < 26; native_line += 5) {
        float line_x = 0;
        float line_y = 0;
        screen_position(native_line, 0, line_x, line_y);
        draw_rectangle(line_x, grid_y, 1.0f, grid_height, 0.16f, 0.25f, 0.17f, 0.75f);
    }
    draw_frame(grid_x, grid_y, grid_width, grid_height, 1.0f, 0.12f, 0.20f, 0.13f, 1.0f);

    glEnable(GL_SCISSOR_TEST);
    glScissor(static_cast<GLint>(grid_x), static_cast<GLint>(screen_height - grid_y - grid_height),
              static_cast<GLsizei>(grid_width), static_cast<GLsizei>(grid_height));
    for (const DeploymentSquad& squad : g_deployment_view.squads) {
        if (!squad.present) {
            continue;
        }
        float center_x = 0;
        float center_y = 0;
        screen_position(squad.x, squad.y, center_x, center_y);
        float width = 1;
        float height = 1;
        deployment_squad_dimensions(squad, cell, width, height);
        const float left = std::max(grid_x, center_x - width * 0.5f);
        const float right = std::min(grid_x + grid_width, center_x + width * 0.5f);
        const float top = std::max(grid_y, center_y - height * 0.5f);
        const float bottom = std::min(grid_y + grid_height, center_y + height * 0.5f);
        if (right <= left || bottom <= top) {
            continue;
        }

        float r = 0.34f;
        float g = 0.38f;
        float b = 0.35f;
        if (squad.order == 4) {
            r = 0.40f;
            g = 0.31f;
            b = 0.22f;
        } else if (squad.order == 7) {
            r = 0.30f;
            g = 0.28f;
            b = 0.38f;
        } else if (squad.order == 6 || squad.order == 11) {
            r = 0.31f;
            g = 0.40f;
            b = 0.34f;
        }
        draw_rectangle(left, top, right - left, bottom - top, r, g, b, 0.96f);
        draw_frame(left, top, right - left, bottom - top, 1.0f,
                   r + 0.08f, g + 0.08f, b + 0.08f, 1.0f);

        float label_y = top + 2.0f;
        const size_t label_count = std::min<size_t>(3, squad.labels.size());
        for (size_t index = 0; index < label_count; ++index) {
            const DeploymentTypeLabel& label = squad.labels[index];
            const std::string count = scout_count_text(
                label.count, g_deployment_view.owner, g_deployment_view.commander,
                label.type, squad.id);
            char text[768]{};
            snprintf(text, sizeof(text), "%s %s", count.c_str(), label.name.c_str());
            draw_deployment_text(text, left + 3.0f, label_y);
            label_y += 21.0f;
        }
        if (squad.labels.empty()) {
            draw_deployment_text(g_panel_intel_accuracy <= 0 ? "0 units" : "? units",
                                 left + 3.0f, label_y);
        }
    }

    float field_commander_x = 0;
    float field_commander_y = 0;
    screen_position(g_deployment_view.x, g_deployment_view.y, field_commander_x, field_commander_y);
    const float commander_base = std::max(1.0f,
        (static_cast<float>(g_deployment_view.commander_size) * 0.1f + 0.8f) * cell);
    draw_deployment_ellipse(field_commander_x, field_commander_y + commander_base * 0.25f,
                            commander_base * 0.55f, commander_base * 0.25f,
                            0.88f, 0.88f, 0.82f, 0.95f);
    draw_game_sprite(GAME_UNIT_SPRITE_CATEGORY, g_deployment_view.sprite_id,
                     field_commander_x - commander_base, field_commander_y - commander_base * 1.65f,
                     commander_base * 2.0f, commander_base * 2.0f);
    glDisable(GL_SCISSOR_TEST);

    g_deployment_exit_width = 180.0f;
    g_deployment_exit_height = 32.0f;
    g_deployment_exit_x = frame_x + (frame_width - g_deployment_exit_width) * 0.5f;
    g_deployment_exit_y = frame_y + frame_height - g_deployment_exit_height - 12.0f;
    draw_rectangle(g_deployment_exit_x, g_deployment_exit_y,
                   g_deployment_exit_width, g_deployment_exit_height, 0.10f, 0.08f, 0.065f, 1.0f);
    draw_frame(g_deployment_exit_x, g_deployment_exit_y,
               g_deployment_exit_width, g_deployment_exit_height, 1.0f, 0.42f, 0.35f, 0.23f, 1.0f);
    draw_text("Exit", g_deployment_exit_x + 72.0f, g_deployment_exit_y + 5.0f, title);
    draw_text(g_deployment_view.province_defence
                  ? "Esc — back  |  Initial PD setup; battle and collision resolution are not run"
                  : "Esc — back  |  Read-only: coordinates and orders are unchanged",
              frame_x + 18.0f, frame_y + frame_height - 30.0f, muted);

    glBindTexture(GL_TEXTURE_2D, 0);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    g_gl_pop_client_attrib();
    g_gl_pop_attrib();
    if (g_gl_bind_buffer != nullptr) {
        g_gl_bind_buffer(GL_PIXEL_UNPACK_BUFFER_VALUE, static_cast<GLuint>(previous_unpack_buffer));
    }
    if (g_gl_active_texture != nullptr) {
        g_gl_active_texture(static_cast<GLenum>(previous_active_texture));
    }
}

bool process_deployment_mouse_event(uint32_t type, const unsigned char* bytes) {
    if (type == SDL_MOUSEWHEEL_EVENT) {
        return true;
    }
    if (type == SDL_MOUSEBUTTONDOWN_EVENT && bytes[16] == 1 &&
        g_deployment_view.province_defence && g_pd_deployment_views.size() > 1) {
        if (g_mouse_x >= g_deployment_previous_x &&
            g_mouse_x <= g_deployment_previous_x + g_deployment_page_button_width &&
            g_mouse_y >= g_deployment_previous_y &&
            g_mouse_y <= g_deployment_previous_y + g_deployment_page_button_height) {
            const size_t count = g_pd_deployment_views.size();
            set_pd_deployment_page((g_pd_deployment_page + count - 1) % count);
            return true;
        }
        if (g_mouse_x >= g_deployment_next_x &&
            g_mouse_x <= g_deployment_next_x + g_deployment_page_button_width &&
            g_mouse_y >= g_deployment_next_y &&
            g_mouse_y <= g_deployment_next_y + g_deployment_page_button_height) {
            set_pd_deployment_page((g_pd_deployment_page + 1) % g_pd_deployment_views.size());
            return true;
        }
    }
    if (type == SDL_MOUSEBUTTONDOWN_EVENT && bytes[16] == 1 &&
        g_mouse_x >= g_deployment_exit_x && g_mouse_x <= g_deployment_exit_x + g_deployment_exit_width &&
        g_mouse_y >= g_deployment_exit_y && g_mouse_y <= g_deployment_exit_y + g_deployment_exit_height) {
        close_deployment_view();
        log_line(L"DEPLOYMENT CLOSED: return to army panel");
    }
    return true;
}
