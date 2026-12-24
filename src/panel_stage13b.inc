constexpr uint32_t SDL_MOUSEWHEEL_EVENT = 0x203;
constexpr uint32_t SDL_MOUSEMOTION_EVENT = 0x400;
constexpr uint32_t SDL_MOUSEBUTTONDOWN_EVENT = 0x401;
constexpr uint32_t SDL_MOUSEBUTTONUP_EVENT = 0x402;
constexpr uint32_t SDL_SCANCODE_ESCAPE_VALUE = 41;
constexpr GLenum GL_BGRA_PIXEL_FORMAT = 0x80E1;
constexpr GLenum GL_CLAMP_TO_EDGE_VALUE = 0x812F;
constexpr GLenum GL_ACTIVE_TEXTURE_VALUE = 0x84E0;
constexpr GLenum GL_TEXTURE0_VALUE = 0x84C0;
constexpr GLenum GL_PIXEL_UNPACK_BUFFER_VALUE = 0x88EC;
constexpr GLenum GL_PIXEL_UNPACK_BUFFER_BINDING_VALUE = 0x88EF;
constexpr uint32_t SDL_PIXELFORMAT_ABGR8888_VALUE = 0x16762004;
constexpr uintptr_t GAME_UNIT_VIEW_FUNCTION_RVA = 0x258020;
constexpr uintptr_t GAME_PROTOTYPE_VIEW_FUNCTION_RVA = 0x25B260;
constexpr uintptr_t GAME_DEFENCE_GENERATOR_RVA = 0xAEEA0;
constexpr uintptr_t GAME_DEFENCE_TYPE_TRANSFORM_RVA = 0x153120;
constexpr uintptr_t GAME_ENCHANTMENT_COUNT_RVA = 0x484CBB4;
constexpr uintptr_t GAME_ENCHANTMENT_ARRAY_RVA = 0x131D0184;
constexpr uintptr_t GAME_KINGDOM_ARRAY_RVA = 0x68B13C6;
constexpr uintptr_t GAME_PROVINCE_FLAGS_ARRAY_RVA = 0x6B456A8;
constexpr int32_t GAME_ENCHANTMENT_RECORD_SIZE = 0x2C;
constexpr int32_t GAME_KINGDOM_RECORD_SIZE = 0x1520;
constexpr int32_t GAME_PROVINCE_FLAGS_RECORD_SIZE = 0x148;
constexpr uintptr_t GAME_MESSAGE_COUNT_RVA = 0x4492CA0;
constexpr uintptr_t GAME_MESSAGE_ARRAY_RVA = 0x41732720;
constexpr int32_t GAME_MESSAGE_RECORD_SIZE = 0xDD4;
constexpr int32_t GAME_SCOUT_REPORT_MESSAGE = 5;
constexpr int32_t GAME_ALLIED_REPORT_MESSAGE = 8;
constexpr uintptr_t GAME_UNIT_SACRED_FUNCTION_RVA = 0x38ABF0;
constexpr uintptr_t GAME_UNIT_BLESSED_FUNCTION_RVA = 0x38A3C0;
constexpr uintptr_t GAME_LEADERSHIP_FUNCTION_RVA = 0x38FD70;
constexpr uintptr_t GAME_STEALTH_FUNCTION_RVA = 0x149A10;
constexpr uintptr_t GAME_NATION_NAME_TABLE_RVA = 0x2FDA620;
constexpr uintptr_t GAME_COMMANDER_ARRAY_RVA = 0x8DC7E80;
constexpr int32_t GAME_NATION_NAME_RECORD_SIZE = 3000;
constexpr int32_t GAME_NATION_FLAG_SPRITE_CATEGORY = 0x08;
constexpr int32_t GAME_NATION_FLAG_SPRITE_VARIANT = 4;
constexpr int32_t GAME_DEFENCE_SLOTS = 20;
constexpr uintptr_t GAME_SPRITE_LOADER_RVA = 0x7A760;
constexpr uintptr_t GAME_SPRITE_TEXTURE_TABLE_RVA = 0x4B669240;
constexpr uintptr_t GAME_SPRITE_WIDTH_TABLE_RVA = 0x4FA0E60;
constexpr uintptr_t GAME_SPRITE_HEIGHT_TABLE_RVA = 0x51FFA30;
constexpr int32_t GAME_UNIT_SPRITE_CATEGORY = 0x21;
constexpr int32_t GAME_UI_SPRITE_CATEGORY = 0x1B;
constexpr int32_t GAME_STAT_SPRITE_CATEGORY = 0x0A;
constexpr int32_t GAME_STAT_SPRITE_VARIANT = 4;
constexpr int32_t GAME_UI_SPRITE_COUNT = 326;
constexpr int32_t GAME_SPRITES_PER_CATEGORY = 0x7FBC;
constexpr int32_t GAME_SPRITE_VARIANTS = 16;
constexpr int32_t GAME_SWORD_ICON = 0x183;
constexpr int32_t GAME_SHIELD_ICON = 0x17F;
constexpr int32_t GAME_PROPHET_ICON = 0x18;
constexpr int32_t GAME_PRETENDER_ICON = 0x17;

struct PanelEntry {
    int32_t owner = 0;
    int32_t leader = -1;
    int32_t type = 0;
    int32_t count = 1;
    int32_t unit_index = -1;
    int32_t sprite_id = -1;
    bool commander = false;
    bool province_defence = false;
    bool file_only = false;
    int32_t prototype_view_mode = 0;
    int32_t leadership_class = 0; // 0 = normal, 1 = magic, 2 = undead
    bool sacred = false;
    bool blessed = false;
    bool prophet = false;
    bool pretender = false;
    std::string name;
};

struct ArmyGroup {
    int32_t owner = 0;
    int32_t commander = -1;
    bool independent = false;
    bool province_defence = false;
    std::string title;
    std::vector<size_t> commanders;
    std::vector<size_t> troops;
};

struct PanelCardHit {
    float x = 0;
    float y = 0;
    float width = 0;
    float height = 0;
    size_t entry = 0;
};

struct PanelDeploymentHit {
    float x = 0;
    float y = 0;
    float width = 0;
    float height = 0;
    int32_t commander = -1;
};

struct PanelScrollbar {
    bool visible = false;
    float track_x = 0;
    float track_y = 0;
    float track_width = 0;
    float track_height = 1;
    float thumb_y = 0;
    float thumb_height = 1;
    int32_t max_scroll = 0;
    int32_t page_scroll = 1;
};

struct SdlColor {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

struct SdlSurface {
    uint32_t flags;
    void* format;
    int width;
    int height;
    int pitch;
    void* pixels;
};

struct SdlPixelFormatPrefix {
    uint32_t format;
    void* palette;
    uint8_t bits_per_pixel;
    uint8_t bytes_per_pixel;
};

struct DefenceSet {
    int32_t special_types[GAME_DEFENCE_SLOTS]{};
    int32_t troop_types[GAME_DEFENCE_SLOTS]{};
    int32_t counts[GAME_DEFENCE_SLOTS]{};
};

struct GameSpriteTexture {
    GLuint id = 0;
    int32_t width = 0;
    int32_t height = 0;
    int32_t cache_slot = -1;
};

struct TextTexture {
    GLuint id = 0;
    int width = 0;
    int height = 0;
};

using GameUnitViewFunction = void (*)(uint32_t unit_index, const void* selection, int16_t mode, int32_t flags);
using GamePrototypeViewFunction = void (*)(int32_t type, int32_t mode, uint32_t owner, int32_t province);
using GameDefenceGenerator = void (*)(int32_t province, int32_t* special_types, int32_t* troop_types,
                                     int32_t* counts, int32_t* extra_special_types,
                                     int32_t* extra_troop_types, int32_t* extra_counts, int32_t* friendly_flag);
using GameDefenceTypeTransform = void (*)(int32_t province, int32_t* type);
using GameUnitPredicate = int32_t (*)(int32_t unit_index);
using GameStealthFunction = int32_t (*)(int32_t unit_index);
using GameLeadershipFunction = int32_t (*)(uint32_t commander_index, int32_t* undead, int32_t* magic);
using GameSpriteLoader = int32_t (*)(uint32_t category, int32_t sprite_id, int32_t variant, uint16_t mode);
using SdlSwapWindow = void (*)(void* window);
using SdlGetWindowSize = void (*)(void* window, int* width, int* height);
using SdlFreeSurface = void (*)(SdlSurface* surface);
using SdlConvertSurfaceFormat = SdlSurface* (*)(SdlSurface* surface, uint32_t pixel_format, uint32_t flags);
using SdlGlGetProcAddress = void* (*)(const char* name);
using TtfWasInit = int (*)();
using TtfInit = int (*)();
using TtfOpenFont = void* (*)(const char* path, int size);
using TtfRenderUtf8Blended = SdlSurface* (*)(void* font, const char* text, SdlColor color);
using GlPushAttrib = void (*)(GLenum mask);
using GlPopAttrib = void (*)();
using GlPushClientAttrib = void (*)(GLenum mask);
using GlPopClientAttrib = void (*)();
using GlOrtho = void (*)(GLdouble left, GLdouble right, GLdouble bottom, GLdouble top, GLdouble near_value, GLdouble far_value);
using GlBindBuffer = void (*)(GLenum target, GLuint buffer);
using GlActiveTexture = void (*)(GLenum texture);

SdlSwapWindow g_original_swap_window = nullptr;
SdlGetWindowSize g_sdl_get_window_size = nullptr;
SdlFreeSurface g_sdl_free_surface = nullptr;
SdlConvertSurfaceFormat g_sdl_convert_surface_format = nullptr;
SdlGlGetProcAddress g_sdl_gl_get_proc_address = nullptr;
TtfWasInit g_ttf_was_init = nullptr;
TtfInit g_ttf_init = nullptr;
TtfOpenFont g_ttf_open_font = nullptr;
TtfRenderUtf8Blended g_ttf_render = nullptr;
GlPushAttrib g_gl_push_attrib = nullptr;
GlPopAttrib g_gl_pop_attrib = nullptr;
GlPushClientAttrib g_gl_push_client_attrib = nullptr;
GlPopClientAttrib g_gl_pop_client_attrib = nullptr;
GlOrtho g_gl_ortho = nullptr;
GlBindBuffer g_gl_bind_buffer = nullptr;
GlActiveTexture g_gl_active_texture = nullptr;

void* g_font = nullptr;
bool g_renderer_ready = false;
bool g_renderer_failed = false;
bool g_panel_visible = false;
bool g_deployment_visible = false;
bool g_native_unit_view_active = false;
int32_t g_panel_province = -1;
int32_t g_panel_player = -1;
bool g_panel_intel_available = false;
int32_t g_panel_intel_accuracy = 1000000;
int32_t g_panel_intel_source = -1;
int32_t g_panel_intel_report = -1;
int32_t g_panel_intel_estimated_total = -1;
int32_t g_panel_scroll_left = 0;
int32_t g_panel_scroll_right = 0;
PanelScrollbar g_panel_scrollbars[2]{};
int32_t g_panel_scroll_drag = -1;
float g_panel_scroll_drag_offset = 0;
int32_t g_panel_defence_value = 0;
bool g_panel_pd_random_battle_set = false;
int32_t g_panel_mobile_records = 0;
int32_t g_panel_independent_records = 0;
int32_t g_panel_stealth_filtered_records = 0;
int32_t g_panel_stealth_filtered_file_records = 0;
int32_t g_window_width = 1;
int32_t g_window_height = 1;
int32_t g_drawable_width = 1;
int32_t g_drawable_height = 1;
float g_panel_x = 0;
float g_panel_y = 0;
float g_panel_width = 1;
float g_panel_height = 1;
float g_mouse_x = 0;
float g_mouse_y = 0;
std::string g_panel_province_name;
std::vector<PanelEntry> g_panel_entries;
std::vector<ArmyGroup> g_panel_groups;
std::array<DefenceSet, 2> g_panel_defence_sets{};
std::array<bool, 2> g_panel_defence_set_valid{false, false};
std::vector<PanelCardHit> g_panel_hits;
std::vector<PanelDeploymentHit> g_panel_deployment_hits;
std::map<std::string, TextTexture> g_text_textures;
std::map<std::tuple<int32_t, int32_t, int32_t>, bool> g_sprite_diagnostics_logged;

void swap_window_hook(void* window);
std::string panel_nation_name(int32_t owner);

std::string panel_group_personal_name(const ArmyGroup& group) {
    if (group.commander < 0 || group.commander > MAX_COMMANDER_INDEX) {
        return {};
    }
    bool live_source = false;
    for (const size_t entry_index : group.commanders) {
        if (entry_index < g_panel_entries.size() && !g_panel_entries[entry_index].file_only) {
            live_source = true;
            break;
        }
    }
    if (!live_source) {
        for (const size_t entry_index : group.troops) {
            if (entry_index < g_panel_entries.size() && !g_panel_entries[entry_index].file_only) {
                live_source = true;
                break;
            }
        }
    }
    if (live_source) {
        if (group.commander > game_int32(HIGHEST_COMMANDER_RVA)) {
            return {};
        }
        const auto* name = static_cast<const char*>(game_address(
            GAME_COMMANDER_ARRAY_RVA +
            static_cast<uintptr_t>(group.commander) * COMMANDER_RECORD_SIZE));
        return utf8(game_string(name, 0x23));
    }
    const auto found = g_fatherland_panel_commanders.find(group.commander);
    return found == g_fatherland_panel_commanders.end() ? std::string() : found->second.name;
}

bool install_swap_window_hook() {
    auto* base = game_base();
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    const auto import_directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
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
            if (lstrcmpA(reinterpret_cast<const char*>(import_name->Name), "SDL_GL_SwapWindow") != 0) {
                continue;
            }
            auto* slot = reinterpret_cast<void**>(&import_slot->u1.Function);
            g_original_swap_window = reinterpret_cast<SdlSwapWindow>(*slot);
            DWORD old_protection = 0;
            if (!VirtualProtect(slot, sizeof(void*), PAGE_READWRITE, &old_protection)) {
                return false;
            }
            *slot = reinterpret_cast<void*>(&swap_window_hook);
            VirtualProtect(slot, sizeof(void*), old_protection, &old_protection);
            return true;
        }
    }
    return false;
}

const unsigned char* panel_unit_prototype(int32_t type) {
    if (type < 0 || type > MAX_UNIT_TYPE) {
        return nullptr;
    }
    return static_cast<const unsigned char*>(game_address(
        UNIT_PROTOTYPE_ARRAY_RVA + static_cast<uintptr_t>(type) * UNIT_PROTOTYPE_SIZE));
}

void classify_prototype_leadership(PanelEntry& entry) {
    const auto* prototype = panel_unit_prototype(entry.type);
    if (prototype == nullptr) {
        return;
    }
    const uint32_t flags = read_field<uint32_t>(prototype + 0x370);
    const bool normal = (flags & 0x1F000000U) != 0;
    const bool undead = (flags & 0x00001F00U) != 0;
    const bool magic = (flags & 0x000000F8U) != 0;
    entry.leadership_class = undead ? 2 : (magic ? 1 : (normal ? 0 : 0));
}

void fill_real_entry_properties(PanelEntry& entry, const unsigned char* record) {
    const auto sacred = reinterpret_cast<GameUnitPredicate>(game_address(GAME_UNIT_SACRED_FUNCTION_RVA));
    const auto blessed = reinterpret_cast<GameUnitPredicate>(game_address(GAME_UNIT_BLESSED_FUNCTION_RVA));
    entry.sacred = sacred(entry.unit_index) != 0;
    entry.blessed = blessed(entry.unit_index) != 0;
    entry.prophet = (read_field<uint32_t>(record - 0x20) & 0x02000000U) != 0;
    entry.pretender = (read_field<uint32_t>(record - 0x18) & 0x00000400U) != 0;

    if (entry.commander && entry.leader >= 0 && entry.leader <= game_int32(HIGHEST_COMMANDER_RVA) &&
        entry.leader <= 49999) {
        int32_t undead = 0;
        int32_t magic = 0;
        const auto leadership = reinterpret_cast<GameLeadershipFunction>(game_address(GAME_LEADERSHIP_FUNCTION_RVA));
        const int32_t normal = leadership(static_cast<uint32_t>(entry.leader), &undead, &magic);
        entry.leadership_class = undead > 0 ? 2 : (magic > 0 ? 1 : (normal >= 0 ? 0 : 0));
    } else if (entry.commander) {
        classify_prototype_leadership(entry);
    }
}

PanelEntry make_real_entry(int32_t index, const unsigned char* record, bool commander,
                           int32_t count, int32_t resolved_commander) {
    PanelEntry entry;
    entry.owner = read_field<int16_t>(record + 0x78);
    entry.type = read_field<int16_t>(record + 0x58);
    entry.count = count;
    entry.unit_index = index;
    entry.sprite_id = unit_sprite_id(entry.type);
    entry.commander = commander;
    entry.leader = resolved_commander;
    entry.name = utf8(unit_type_name(entry.type));
    fill_real_entry_properties(entry, record);
    return entry;
}

PanelEntry make_fatherland_entry(const TurnUnitRecord& unit, bool commander,
                                 int32_t count, int32_t resolved_commander) {
    PanelEntry entry;
    entry.owner = unit.owner;
    entry.type = unit.type;
    entry.count = count;
    entry.unit_index = unit.index;
    entry.sprite_id = unit_sprite_id(unit.type);
    entry.commander = commander;
    entry.file_only = true;
    entry.leader = resolved_commander;
    entry.name = utf8(unit_type_name(unit.type));
    entry.prophet = (unit.prophet_flags & 0x02000000ULL) != 0;
    entry.pretender = (unit.pretender_flags & 0x00000400ULL) != 0;
    const auto* prototype = panel_unit_prototype(unit.type);
    if (prototype != nullptr) {
        entry.sacred = (read_field<uint32_t>(prototype + 0x368) & 0x00200000U) != 0;
    }
    // Static prototype flags only; no live-instance Bless is inferred from the file-only record.
    entry.blessed = false;
    if (commander) {
        classify_prototype_leadership(entry);
    }
    return entry;
}

PanelEntry make_prototype_entry(int32_t type, int32_t owner, int32_t count, bool commander) {
    PanelEntry entry;
    entry.owner = owner;
    entry.type = type;
    entry.count = count;
    entry.sprite_id = unit_sprite_id(type);
    entry.commander = commander;
    entry.province_defence = true;
    entry.prototype_view_mode = commander ? 2 : 0;
    entry.name = utf8(unit_type_name(type));
    const auto* prototype = panel_unit_prototype(type);
    if (prototype != nullptr) {
        entry.sacred = (read_field<uint32_t>(prototype + 0x368) & 0x00200000U) != 0;
    }
    // A generated prototype has no real per-instance Bless state.
    entry.blessed = false;
    if (commander) {
        classify_prototype_leadership(entry);
    }
    return entry;
}

size_t append_army_group(int32_t owner, int32_t commander, bool independent, bool defence) {
    ArmyGroup group;
    group.owner = owner;
    group.commander = commander;
    group.independent = independent;
    group.province_defence = defence;
    g_panel_groups.push_back(std::move(group));
    return g_panel_groups.size() - 1;
}

void rebuild_province_defence(const unsigned char* province_record);
bool pd_random_battle_set_active();
void update_panel_intel();

void rebuild_panel_entries() {
    g_panel_entries.clear();
    g_panel_groups.clear();
    g_panel_defence_sets = {};
    g_panel_defence_set_valid = {false, false};
    g_panel_hits.clear();
    g_panel_deployment_hits.clear();
    g_deployment_visible = false;
    g_panel_scroll_left = 0;
    g_panel_scroll_right = 0;
    g_panel_scrollbars[0] = PanelScrollbar{};
    g_panel_scrollbars[1] = PanelScrollbar{};
    g_panel_scroll_drag = -1;
    g_panel_scroll_drag_offset = 0;
    g_panel_defence_value = 0;
    g_panel_pd_random_battle_set = false;
    g_panel_mobile_records = 0;
    g_panel_independent_records = 0;
    g_panel_stealth_filtered_records = 0;
    g_panel_stealth_filtered_file_records = 0;
    g_panel_province = g_selected_province.load(std::memory_order_relaxed);
    g_panel_player = g_selected_player.load(std::memory_order_relaxed);
    g_panel_intel_available = false;
    g_panel_intel_accuracy = 1000000;
    g_panel_intel_source = -1;
    g_panel_intel_report = -1;
    g_panel_intel_estimated_total = -1;
    g_panel_province_name.clear();

    const int32_t province_count = game_int32(PROVINCE_COUNT_RVA);
    if (g_panel_province <= 0 || g_panel_province > province_count || g_panel_province > MAX_PROVINCE_ID) {
        return;
    }
    const auto* province_record = static_cast<const char*>(game_address(
        PROVINCE_ARRAY_RVA + static_cast<uintptr_t>(g_panel_province) * PROVINCE_RECORD_SIZE));
    g_panel_province_name = utf8(game_string(province_record, 96));
    update_panel_intel();
    if (!g_panel_intel_available) {
        log_line(L"SCOUT INTEL: insufficient data; army and PD details were not built.");
        return;
    }

    const int32_t highest_unit = game_int32(HIGHEST_UNIT_RVA);
    if (highest_unit < -1 || highest_unit > MAX_UNIT_INDEX) {
        return;
    }
    build_squad_commander_map_read_only();

    using GroupKey = std::tuple<int32_t, int32_t>;
    std::map<GroupKey, size_t> group_indices;
    auto ensure_group = [&](int32_t owner, int32_t commander) {
        const GroupKey key(owner, commander);
        const auto existing = group_indices.find(key);
        if (existing != group_indices.end()) {
            return existing->second;
        }
        const size_t index = append_army_group(owner, commander, owner == 0 || owner == 28, false);
        group_indices.emplace(key, index);
        return index;
    };

    using TroopKey = std::tuple<int32_t, int32_t, int32_t>;
    struct TroopAggregate {
        int32_t count = 0;
        int32_t first_unit = -1;
    };
    std::map<TroopKey, TroopAggregate> troops;
    std::map<int32_t, bool> live_selected_units;
    std::map<int32_t, bool> hidden_commanders;

    for (int32_t index = 0; index <= highest_unit; ++index) {
        const auto* record = unit_record_at(index);
        const int32_t type = read_field<int16_t>(record + 0x58);
        if (read_field<int16_t>(record + 0x5A) <= 0 || type <= 0 ||
            read_field<int16_t>(record + 0x5C) != g_panel_province ||
            read_field<int32_t>(record + 0x00) >= 0) {
            continue;
        }
        live_selected_units[index] = true;
        const int32_t owner = read_field<int16_t>(record + 0x78);
        const int32_t own_commander = read_field<int32_t>(record + 0xB8);
        const int32_t squad_id = own_commander >= 0 ? -1 : read_field<int32_t>(record - 0x08);
        const int32_t resolved_commander = own_commander >= 0
            ? own_commander : find_commander_by_squad_id_read_only(squad_id);

        // This is the same native visibility predicate used by Scout Report.
        // Call it only for a verified live unit index; serialized file-only
        // indices must never be passed to native unit functions.
        if (owner != g_panel_player) {
            const auto hidden = reinterpret_cast<GameStealthFunction>(
                game_address(GAME_STEALTH_FUNCTION_RVA));
            if (hidden(index) != 0) {
                ++g_panel_stealth_filtered_records;
                if (resolved_commander >= 0) {
                    hidden_commanders[resolved_commander] = true;
                }
                continue;
            }
        }

        if (owner == 0 || owner == 28) {
            ++g_panel_independent_records;
        } else {
            ++g_panel_mobile_records;
        }
        if (own_commander >= 0) {
            const size_t group_index = ensure_group(owner, own_commander);
            g_panel_entries.push_back(make_real_entry(index, record, true, 1, own_commander));
            const size_t entry_index = g_panel_entries.size() - 1;
            g_panel_groups[group_index].commanders.push_back(entry_index);
        } else {
            TroopAggregate& aggregate = troops[TroopKey(owner, resolved_commander, type)];
            if (aggregate.first_unit < 0) {
                aggregate.first_unit = index;
            }
            ++aggregate.count;
        }
    }

    for (const auto& item : troops) {
        const auto [owner, commander, type] = item.first;
        const auto* record = unit_record_at(item.second.first_unit);
        const size_t group_index = ensure_group(owner, commander);
        g_panel_entries.push_back(make_real_entry(item.second.first_unit, record, false,
                                                  item.second.count, commander));
        const size_t entry_index = g_panel_entries.size() - 1;
        g_panel_groups[group_index].troops.push_back(entry_index);
    }

    struct FileTroopAggregate {
        int32_t count = 0;
        const TurnUnitRecord* first = nullptr;
    };
    std::map<TroopKey, FileTroopAggregate> file_troops;
    int32_t file_primary_added = 0;
    if (g_fatherland_panel_valid && g_fatherland_panel_province == g_panel_province) {
        for (const TurnUnitRecord& unit : g_fatherland_panel_units) {
            if (live_selected_units.find(unit.index) != live_selected_units.end() ||
                unit.hp <= 0 || unit.type <= 0 || unit.mount_link >= 0) {
                continue;
            }
            int32_t resolved_commander = unit.own_commander;
            if (resolved_commander < 0) {
                const auto found = g_fatherland_squad_to_commander.find(unit.squad_id);
                resolved_commander = found == g_fatherland_squad_to_commander.end() ? -1 : found->second;
            }
            if (unit.owner != g_panel_player && resolved_commander >= 0 &&
                hidden_commanders.find(resolved_commander) != hidden_commanders.end()) {
                ++g_panel_stealth_filtered_file_records;
                continue;
            }
            if (unit.owner == 0 || unit.owner == 28) {
                ++g_panel_independent_records;
            } else {
                ++g_panel_mobile_records;
            }
            ++file_primary_added;
            if (unit.own_commander >= 0) {
                const size_t group_index = ensure_group(unit.owner, unit.own_commander);
                g_panel_entries.push_back(make_fatherland_entry(unit, true, 1, unit.own_commander));
                const size_t entry_index = g_panel_entries.size() - 1;
                g_panel_groups[group_index].commanders.push_back(entry_index);
            } else {
                FileTroopAggregate& aggregate = file_troops[TroopKey(unit.owner, resolved_commander, unit.type)];
                if (aggregate.first == nullptr) {
                    aggregate.first = &unit;
                }
                ++aggregate.count;
            }
        }
    }
    for (const auto& item : file_troops) {
        const auto [owner, commander, type] = item.first;
        const size_t group_index = ensure_group(owner, commander);
        g_panel_entries.push_back(make_fatherland_entry(*item.second.first, false,
                                                        item.second.count, commander));
        const size_t entry_index = g_panel_entries.size() - 1;
        g_panel_groups[group_index].troops.push_back(entry_index);
    }
    if (g_fatherland_panel_valid && g_fatherland_panel_province == g_panel_province) {
        wchar_t diagnostic[384]{};
        swprintf(diagnostic, L"PANEL FATHERLAND SUPPLEMENT: province=%ld file_records=%llu primary_added=%ld troop_groups=%llu",
                 g_panel_province, static_cast<unsigned long long>(g_fatherland_panel_units.size()),
                 file_primary_added, static_cast<unsigned long long>(file_troops.size()));
        log_line(diagnostic);
    }

    if (g_panel_stealth_filtered_records > 0 || g_panel_stealth_filtered_file_records > 0) {
        wchar_t diagnostic[384]{};
        swprintf(diagnostic,
                 L"STEALTH FILTER: province=%ld player=%ld live_records=%ld hidden_commanders=%llu file_records=%ld",
                 g_panel_province, g_panel_player, g_panel_stealth_filtered_records,
                 static_cast<unsigned long long>(hidden_commanders.size()),
                 g_panel_stealth_filtered_file_records);
        log_line(diagnostic);
    }

    for (ArmyGroup& group : g_panel_groups) {
        char title[768]{};
        if (group.commander >= 0 && !group.commanders.empty()) {
            const std::string& commander_name = g_panel_entries[group.commanders.front()].name;
            snprintf(title, sizeof(title), "%s%s",
                     group.independent ? "Independents · " : "", commander_name.c_str());
        } else if (group.independent) {
            snprintf(title, sizeof(title), "Independents · troops without a commander");
        } else {
            snprintf(title, sizeof(title), "Troops without a commander");
        }
        group.title = title;
    }

    rebuild_province_defence(reinterpret_cast<const unsigned char*>(province_record));

    if (g_panel_intel_accuracy <= 0 && g_panel_intel_estimated_total < 0) {
        int64_t exact_total = 0;
        for (const PanelEntry& entry : g_panel_entries) {
            if (!entry.province_defence && entry.count > 0) {
                exact_total += entry.count;
            }
        }
        g_panel_intel_estimated_total = static_cast<int32_t>(std::min<int64_t>(exact_total, 2147483647));
    }

    if (read_field<int16_t>(reinterpret_cast<const unsigned char*>(province_record) + 0x6A) == 0 &&
        g_panel_independent_records == 0) {
        wchar_t diagnostic[384]{};
        swprintf(diagnostic,
                 L"INDEPENDENT PROVINCE: no live owner=0 unit records in the strategic array; PD=%ld. No synthetic garrison was generated.",
                 g_panel_defence_value);
        log_line(diagnostic);
    }
    for (const ArmyGroup& group : g_panel_groups) {
        const std::string nation = panel_nation_name(group.owner);
        const std::string personal_name = panel_group_personal_name(group);
        const int32_t flag_sprite = !group.province_defence && !group.independent &&
                                    group.owner >= 5 && group.owner <= 499
            ? group.owner + 1 : -1;
        wchar_t diagnostic[1280]{};
        swprintf(diagnostic, L"PANEL GROUP: kind=%s owner=%ld commander=%ld commanders=%llu troop_groups=%llu nation=\"%s\" flag_sprite=%ld personal=\"%s\" title=\"%s\"",
                 group.province_defence ? L"defence" : (group.independent ? L"independent" : L"mobile"),
                 group.owner, group.commander,
                 static_cast<unsigned long long>(group.commanders.size()),
                 static_cast<unsigned long long>(group.troops.size()),
                 ascii_text(nation.c_str()).c_str(), flag_sprite,
                 ascii_text(personal_name.c_str()).c_str(), ascii_text(group.title.c_str()).c_str());
        log_line(diagnostic);
    }
}

int32_t append_defence_set(const DefenceSet& set, int32_t scale, bool include_special,
                           int32_t owner, int32_t set_number) {
    int32_t added = 0;
    size_t group_index = 0;
    bool group_created = false;
    auto ensure_defence_group = [&]() {
        if (!group_created) {
            group_index = append_army_group(owner, -2 - set_number, false, true);
            char title[256]{};
            snprintf(title, sizeof(title), "Province Defence · %s",
                     set_number == 0 ? "I" : "II");
            g_panel_groups[group_index].title = title;
            group_created = true;
        }
        return group_index;
    };

    for (int32_t slot = 0; slot < GAME_DEFENCE_SLOTS; ++slot) {
        if (include_special && set.special_types[slot] > 0 && set.special_types[slot] <= MAX_UNIT_TYPE) {
            g_panel_entries.push_back(make_prototype_entry(set.special_types[slot], owner, 1, true));
            const size_t entry_index = g_panel_entries.size() - 1;
            g_panel_groups[ensure_defence_group()].commanders.push_back(entry_index);
            ++added;
            wchar_t diagnostic[512]{};
            swprintf(diagnostic, L"DEFENCE ENTRY: set=%ld slot=%ld special=1 type=%ld count=1",
                     set_number, slot, set.special_types[slot]);
            log_line(diagnostic);
        }

        const int64_t scaled_count = (static_cast<int64_t>(set.counts[slot]) * scale) / 10;
        if (set.troop_types[slot] > 0 && set.troop_types[slot] <= MAX_UNIT_TYPE &&
            scaled_count > 0 && scaled_count <= 1000000) {
            g_panel_entries.push_back(make_prototype_entry(set.troop_types[slot], owner,
                                                            static_cast<int32_t>(scaled_count), false));
            const size_t entry_index = g_panel_entries.size() - 1;
            g_panel_groups[ensure_defence_group()].troops.push_back(entry_index);
            ++added;
            wchar_t diagnostic[512]{};
            swprintf(diagnostic, L"DEFENCE ENTRY: set=%ld slot=%ld special=0 type=%ld count=%lld raw_count=%ld scale=%ld",
                     set_number, slot, set.troop_types[slot], static_cast<long long>(scaled_count),
                     set.counts[slot], scale);
            log_line(diagnostic);
        }
    }
    return added;
}

bool pd_players_allied(int32_t first, int32_t second) {
    if (first == second) {
        return true;
    }
    if (first < 0 || second < 0 || first > 499 || second > 499) {
        return false;
    }
    const auto* first_record = static_cast<const unsigned char*>(game_address(
        GAME_KINGDOM_ARRAY_RVA + static_cast<uintptr_t>(first) * GAME_KINGDOM_RECORD_SIZE));
    const auto* second_record = static_cast<const unsigned char*>(game_address(
        GAME_KINGDOM_ARRAY_RVA + static_cast<uintptr_t>(second) * GAME_KINGDOM_RECORD_SIZE));
    if (read_field<int16_t>(first_record + 0x0A) == 0 ||
        read_field<int16_t>(second_record + 0x0A) == 0) {
        return false;
    }
    return read_field<int16_t>(first_record) == read_field<int16_t>(second_record);
}

void update_panel_intel() {
    if (g_panel_player < 0 || g_panel_player >= 500 || g_panel_province <= 0 ||
        g_panel_province > game_int32(PROVINCE_COUNT_RVA)) {
        log_line(L"SCOUT INTEL: no valid local player or province.");
        return;
    }

    const auto* province_record = static_cast<const unsigned char*>(game_address(
        PROVINCE_ARRAY_RVA + static_cast<uintptr_t>(g_panel_province) * PROVINCE_RECORD_SIZE));
    const int32_t owner = read_field<int16_t>(province_record + 0x6A);
    const int32_t siege_controller = read_field<int16_t>(province_record + 0x6C);
    if (pd_players_allied(g_panel_player, owner) ||
        pd_players_allied(g_panel_player, siege_controller)) {
        g_panel_intel_available = true;
        g_panel_intel_accuracy = 0;
        g_panel_intel_source = 1;
        wchar_t own[320]{};
        swprintf(own, L"SCOUT INTEL: province=%ld player=%ld available=1 accuracy=0 source=own/allied report=-1",
                 g_panel_province, g_panel_player);
        log_line(own);
        return;
    }

    const int32_t highest_message = game_int32(GAME_MESSAGE_COUNT_RVA);
    if (highest_message < -1 || highest_message > 100000) {
        log_line(L"SCOUT INTEL: invalid native message count.");
        return;
    }
    for (int32_t index = 0; index <= highest_message; ++index) {
        const auto* record = static_cast<const unsigned char*>(game_address(
            GAME_MESSAGE_ARRAY_RVA + static_cast<uintptr_t>(index) * GAME_MESSAGE_RECORD_SIZE));
        const int32_t message_type = read_field<uint8_t>(record + 0x24);
        if ((message_type != GAME_SCOUT_REPORT_MESSAGE && message_type != GAME_ALLIED_REPORT_MESSAGE) ||
            read_field<int32_t>(record) != g_panel_province ||
            read_field<int16_t>(record + 0x22) != g_panel_player) {
            continue;
        }
        int32_t accuracy = read_field<int32_t>(record + 0x04);
        if (accuracy == -1) {
            accuracy = 0; // Perfect scrying/native exact report.
        } else if (accuracy < -1) {
            continue;
        }
        if (!g_panel_intel_available || accuracy < g_panel_intel_accuracy) {
            g_panel_intel_available = true;
            g_panel_intel_accuracy = accuracy;
            g_panel_intel_source = message_type;
            g_panel_intel_report = index;
            g_panel_intel_estimated_total = read_field<int32_t>(record + 0x08);
        }
    }

    wchar_t diagnostic[512]{};
    swprintf(diagnostic,
             L"SCOUT INTEL: province=%ld player=%ld available=%ld accuracy=%ld source=%ld report=%ld estimated_total=%ld messages=%ld",
             g_panel_province, g_panel_player, g_panel_intel_available ? 1 : 0,
             g_panel_intel_accuracy, g_panel_intel_source, g_panel_intel_report,
             g_panel_intel_estimated_total, highest_message + 1);
    log_line(diagnostic);
}

const char* panel_intel_description() {
    if (!g_panel_intel_available) {
        return "Scouting: insufficient data";
    }
    if (g_panel_intel_accuracy <= 0) {
        return "Scouting: exact data";
    }
    if (g_panel_intel_accuracy <= 10) {
        return "Scouting: high · error up to 10%";
    }
    if (g_panel_intel_accuracy <= 20) {
        return "Scouting: medium · error up to 20%";
    }
    if (g_panel_intel_accuracy <= 30) {
        return "Scouting: standard · error up to 30%";
    }
    return "Scouting: low · total estimate only";
}

uint64_t scout_mix64(uint64_t value) {
    value += 0x9E3779B97F4A7C15ULL;
    value = (value ^ (value >> 30)) * 0xBF58476D1CE4E5B9ULL;
    value = (value ^ (value >> 27)) * 0x94D049BB133111EBULL;
    return value ^ (value >> 31);
}

uint64_t scout_count_key(int32_t count, int32_t owner, int32_t leader,
                         int32_t type, int32_t salt) {
    uint64_t key = static_cast<uint32_t>(game_int32(CURRENT_GAME_NUMBER_RVA));
    auto append = [&key](int32_t value) {
        key = scout_mix64(key ^ static_cast<uint32_t>(value));
    };
    append(game_int32(CURRENT_TURN_RVA));
    append(g_panel_province);
    append(count);
    append(owner);
    append(leader);
    append(type);
    append(salt);
    append(g_panel_intel_accuracy);
    return key;
}

struct ScoutCountRange {
    int32_t lower = 0;
    int32_t upper = 0;
};

ScoutCountRange scout_count_range(int32_t count, int32_t owner, int32_t leader,
                                  int32_t type, int32_t salt) {
    if (count <= 0 || g_panel_intel_accuracy <= 0) {
        return ScoutCountRange{std::max(0, count), std::max(0, count)};
    }
    const int32_t accuracy = std::clamp(g_panel_intel_accuracy, 1, 30);
    const int32_t minimum_percent = std::max(1, accuracy / 3);
    const int32_t percent_span = accuracy - minimum_percent + 1;
    const uint64_t key = scout_count_key(count, owner, leader, type, salt);
    const int32_t lower_percent = minimum_percent +
        static_cast<int32_t>(scout_mix64(key ^ 0xA24BAED4963EE407ULL) %
                             static_cast<uint32_t>(percent_span));
    const int32_t upper_percent = minimum_percent +
        static_cast<int32_t>(scout_mix64(key ^ 0x9FB21C651E98DF25ULL) %
                             static_cast<uint32_t>(percent_span));
    const int64_t actual = count;
    const int64_t lower_delta = std::max<int64_t>(1, actual * lower_percent / 100);
    const int64_t upper_delta = std::max<int64_t>(1, actual * upper_percent / 100);
    const int64_t grain = actual >= 200 ? 10 : (actual >= 40 ? 5 : 1);
    int64_t lower = std::max<int64_t>(1, actual - lower_delta);
    int64_t upper = actual + upper_delta;
    lower = std::max<int64_t>(1, (lower / grain) * grain);
    upper = ((upper + grain - 1) / grain) * grain;
    if (actual - lower == upper - actual) {
        if ((key & 1) != 0 && lower > 1) {
            lower = std::max<int64_t>(1, lower - grain);
        } else {
            upper += grain;
        }
    }
    return ScoutCountRange{static_cast<int32_t>(lower), static_cast<int32_t>(upper)};
}

std::string scout_count_text(int32_t count, int32_t owner, int32_t leader,
                             int32_t type, int32_t salt) {
    if (!g_panel_intel_available || count < 0) {
        return "?";
    }
    if (g_panel_intel_accuracy <= 0) {
        return std::to_string(count);
    }
    if (g_panel_intel_accuracy > 30) {
        return "?";
    }
    const ScoutCountRange range = scout_count_range(count, owner, leader, type, salt);
    char text[96]{};
    snprintf(text, sizeof(text), "%d-%d", range.lower, range.upper);
    return text;
}

int32_t scout_geometry_estimate(int32_t actual, int32_t owner, int32_t leader,
                                int32_t type, int32_t salt) {
    if (actual <= 0 || g_panel_intel_accuracy <= 0) {
        return std::max(0, actual);
    }
    if (!g_panel_intel_available || g_panel_intel_accuracy > 30) {
        return 0;
    }
    const ScoutCountRange range = scout_count_range(actual, owner, leader, type, salt);
    const uint64_t key = scout_count_key(actual, owner, leader, type, salt ^ 0x5BF03635);
    const uint64_t span = static_cast<uint64_t>(range.upper - range.lower + 1);
    return range.lower + static_cast<int32_t>(scout_mix64(key) % span);
}

bool pd_random_battle_set_active() {
    if (g_panel_defence_value <= 0 || g_panel_province <= 0 ||
        g_panel_province > game_int32(PROVINCE_COUNT_RVA)) {
        return false;
    }
    const auto* province_flags = static_cast<const unsigned char*>(game_address(
        GAME_PROVINCE_FLAGS_ARRAY_RVA +
        static_cast<uintptr_t>(g_panel_province) * GAME_PROVINCE_FLAGS_RECORD_SIZE));
    if ((read_field<uint32_t>(province_flags) & 4U) == 0) {
        return false;
    }
    const auto* province_record = static_cast<const unsigned char*>(game_address(
        PROVINCE_ARRAY_RVA + static_cast<uintptr_t>(g_panel_province) * PROVINCE_RECORD_SIZE));
    const int32_t province_owner = read_field<int16_t>(province_record + 0x6A);
    const int32_t highest = game_int32(GAME_ENCHANTMENT_COUNT_RVA);
    if (highest < -1 || highest > 100000) {
        return false;
    }
    for (int32_t index = 0; index <= highest; ++index) {
        const auto* record = static_cast<const unsigned char*>(game_address(
            GAME_ENCHANTMENT_ARRAY_RVA +
            static_cast<uintptr_t>(index) * GAME_ENCHANTMENT_RECORD_SIZE));
        if (read_field<int16_t>(record) == 0x34 && read_field<int16_t>(record + 0x0A) > 0 &&
            pd_players_allied(read_field<int16_t>(record + 0x06), province_owner)) {
            return true;
        }
    }
    return false;
}

void rebuild_province_defence(const unsigned char* province_record) {
    const int32_t pd = static_cast<uint8_t>(province_record[0x75]);
    g_panel_defence_value = pd;
    g_panel_pd_random_battle_set = pd_random_battle_set_active();
    if (pd <= 0) {
        log_line(L"PROVINCE DEFENCE: value=0");
        return;
    }

    DefenceSet base;
    DefenceSet extra;
    int32_t friendly_flag = 0;
    const auto generator = reinterpret_cast<GameDefenceGenerator>(game_address(GAME_DEFENCE_GENERATOR_RVA));
    generator(g_panel_province, base.special_types, base.troop_types, base.counts,
              extra.special_types, extra.troop_types, extra.counts, &friendly_flag);

    const auto transform = reinterpret_cast<GameDefenceTypeTransform>(game_address(GAME_DEFENCE_TYPE_TRANSFORM_RVA));
    for (int32_t slot = 0; slot < GAME_DEFENCE_SLOTS; ++slot) {
        transform(g_panel_province, &base.special_types[slot]);
        transform(g_panel_province, &base.troop_types[slot]);
        transform(g_panel_province, &extra.special_types[slot]);
        transform(g_panel_province, &extra.troop_types[slot]);
    }

    g_panel_defence_sets[0] = base;
    g_panel_defence_set_valid[0] = true;
    if (pd > 19) {
        g_panel_defence_sets[1] = extra;
        g_panel_defence_set_valid[1] = true;
    }

    const int32_t owner = read_field<int16_t>(province_record + 0x6A);
    int32_t added = append_defence_set(base, pd, true, owner, 0);
    if (pd > 19) {
        added += append_defence_set(extra, pd - 19, true, owner, 1);
    }
    wchar_t diagnostic[384]{};
    swprintf(diagnostic, L"PROVINCE DEFENCE: province=%ld value=%ld entries=%ld friendly_flag=%ld",
             g_panel_province, pd, added, friendly_flag);
    log_line(diagnostic);
    if (g_panel_pd_random_battle_set) {
        log_line(L"PD DEPLOYMENT SUPPRESSED: an allied global effect 0x34 adds a random battle-only set; an incomplete preview is not shown.");
    }
}

bool initialize_renderer() {
    if (g_renderer_ready) {
        return true;
    }
    if (g_renderer_failed) {
        return false;
    }

    HMODULE sdl = GetModuleHandleW(L"SDL2.dll");
    HMODULE ttf = GetModuleHandleW(L"SDL2_ttf.dll");
    HMODULE opengl = GetModuleHandleW(L"OPENGL32.dll");
    if (sdl == nullptr || ttf == nullptr || opengl == nullptr) {
        g_renderer_failed = true;
        log_line(L"PANEL ERROR: SDL, SDL_ttf or OpenGL module is unavailable.");
        return false;
    }

    g_sdl_get_window_size = reinterpret_cast<SdlGetWindowSize>(GetProcAddress(sdl, "SDL_GetWindowSize"));
    g_sdl_free_surface = reinterpret_cast<SdlFreeSurface>(GetProcAddress(sdl, "SDL_FreeSurface"));
    g_sdl_convert_surface_format = reinterpret_cast<SdlConvertSurfaceFormat>(GetProcAddress(sdl, "SDL_ConvertSurfaceFormat"));
    g_sdl_gl_get_proc_address = reinterpret_cast<SdlGlGetProcAddress>(GetProcAddress(sdl, "SDL_GL_GetProcAddress"));
    g_ttf_was_init = reinterpret_cast<TtfWasInit>(GetProcAddress(ttf, "TTF_WasInit"));
    g_ttf_init = reinterpret_cast<TtfInit>(GetProcAddress(ttf, "TTF_Init"));
    g_ttf_open_font = reinterpret_cast<TtfOpenFont>(GetProcAddress(ttf, "TTF_OpenFont"));
    g_ttf_render = reinterpret_cast<TtfRenderUtf8Blended>(GetProcAddress(ttf, "TTF_RenderUTF8_Blended"));
    g_gl_push_attrib = reinterpret_cast<GlPushAttrib>(GetProcAddress(opengl, "glPushAttrib"));
    g_gl_pop_attrib = reinterpret_cast<GlPopAttrib>(GetProcAddress(opengl, "glPopAttrib"));
    g_gl_push_client_attrib = reinterpret_cast<GlPushClientAttrib>(GetProcAddress(opengl, "glPushClientAttrib"));
    g_gl_pop_client_attrib = reinterpret_cast<GlPopClientAttrib>(GetProcAddress(opengl, "glPopClientAttrib"));
    g_gl_ortho = reinterpret_cast<GlOrtho>(GetProcAddress(opengl, "glOrtho"));
    if (g_sdl_gl_get_proc_address != nullptr) {
        g_gl_bind_buffer = reinterpret_cast<GlBindBuffer>(g_sdl_gl_get_proc_address("glBindBuffer"));
        g_gl_active_texture = reinterpret_cast<GlActiveTexture>(g_sdl_gl_get_proc_address("glActiveTexture"));
    }

    if (g_sdl_get_window_size == nullptr || g_sdl_free_surface == nullptr || g_sdl_convert_surface_format == nullptr ||
        g_ttf_was_init == nullptr ||
        g_ttf_init == nullptr || g_ttf_open_font == nullptr || g_ttf_render == nullptr ||
        g_gl_push_attrib == nullptr || g_gl_pop_attrib == nullptr || g_gl_push_client_attrib == nullptr ||
        g_gl_pop_client_attrib == nullptr || g_gl_ortho == nullptr) {
        g_renderer_failed = true;
        log_line(L"PANEL ERROR: a required rendering function could not be resolved.");
        return false;
    }
    if (g_ttf_was_init() == 0 && g_ttf_init() != 0) {
        g_renderer_failed = true;
        log_line(L"PANEL ERROR: SDL_ttf initialization failed.");
        return false;
    }

    g_font = g_ttf_open_font("C:\\Windows\\Fonts\\arial.ttf", 20);
    if (g_font == nullptr) {
        g_font = g_ttf_open_font("C:\\Windows\\Fonts\\segoeui.ttf", 20);
    }
    if (g_font == nullptr) {
        g_renderer_failed = true;
        log_line(L"PANEL ERROR: no usable Windows font was found.");
        return false;
    }

    g_renderer_ready = true;
    log_line(L"PANEL RENDERER INITIALIZED");
    wchar_t helpers[256]{};
    swprintf(helpers, L"PANEL GL HELPERS: active_texture=%s pixel_unpack_buffer=%s",
             g_gl_active_texture != nullptr ? L"available" : L"legacy",
             g_gl_bind_buffer != nullptr ? L"available" : L"legacy");
    log_line(helpers);
    return true;
}

TextTexture get_text_texture(const std::string& text, SdlColor color) {
    const uint32_t rgba = static_cast<uint32_t>(color.r) | (static_cast<uint32_t>(color.g) << 8) |
                          (static_cast<uint32_t>(color.b) << 16) | (static_cast<uint32_t>(color.a) << 24);
    const std::string key = std::to_string(rgba) + ":" + text;
    const auto existing = g_text_textures.find(key);
    if (existing != g_text_textures.end()) {
        return existing->second;
    }
    if (g_text_textures.size() >= 384) {
        for (const auto& item : g_text_textures) {
            glDeleteTextures(1, &item.second.id);
        }
        g_text_textures.clear();
    }

    TextTexture result;
    SdlSurface* rendered = g_ttf_render(g_font, text.c_str(), color);
    if (rendered == nullptr || rendered->pixels == nullptr || rendered->width <= 0 || rendered->height <= 0) {
        if (rendered != nullptr) {
            g_sdl_free_surface(rendered);
        }
        return result;
    }

    const int original_width = rendered->width;
    const int original_height = rendered->height;
    const int original_pitch = rendered->pitch;
    uint32_t original_format = 0;
    int original_bits_per_pixel = 0;
    int original_bytes_per_pixel = 0;
    if (rendered->format != nullptr) {
        const auto* format = static_cast<const SdlPixelFormatPrefix*>(rendered->format);
        original_format = format->format;
        original_bits_per_pixel = format->bits_per_pixel;
        original_bytes_per_pixel = format->bytes_per_pixel;
    }

    SdlSurface* surface = g_sdl_convert_surface_format(rendered, SDL_PIXELFORMAT_ABGR8888_VALUE, 0);
    g_sdl_free_surface(rendered);
    if (surface == nullptr || surface->pixels == nullptr || surface->width <= 0 || surface->height <= 0) {
        if (surface != nullptr) {
            g_sdl_free_surface(surface);
        }
        static bool conversion_error_logged = false;
        if (!conversion_error_logged) {
            conversion_error_logged = true;
            log_line(L"PANEL TEXTURE ERROR: SDL_ConvertSurfaceFormat to RGBA failed.");
        }
        return result;
    }

    static bool surface_logged = false;
    if (!surface_logged) {
        surface_logged = true;
        wchar_t diagnostic[768]{};
        swprintf(diagnostic,
                 L"PANEL FONT SURFACE: original=%ldx%ld pitch=%ld format=0x%08lX bpp=%ld bytes=%ld; RGBA=%ldx%ld pitch=%ld",
                 original_width, original_height, original_pitch, original_format, original_bits_per_pixel,
                 original_bytes_per_pixel, surface->width, surface->height, surface->pitch);
        log_line(diagnostic);
    }

    const size_t row_bytes = static_cast<size_t>(surface->width) * 4;
    if (surface->pitch < 0 || static_cast<size_t>(surface->pitch) < row_bytes ||
        surface->width > 8192 || surface->height > 2048) {
        g_sdl_free_surface(surface);
        static bool pitch_error_logged = false;
        if (!pitch_error_logged) {
            pitch_error_logged = true;
            log_line(L"PANEL TEXTURE ERROR: invalid converted surface dimensions or pitch.");
        }
        return result;
    }

    std::vector<unsigned char> pixels(row_bytes * static_cast<size_t>(surface->height));
    const auto* source = static_cast<const unsigned char*>(surface->pixels);
    for (int row = 0; row < surface->height; ++row) {
        memcpy(pixels.data() + row_bytes * static_cast<size_t>(row),
               source + static_cast<size_t>(surface->pitch) * static_cast<size_t>(row), row_bytes);
    }

    while (glGetError() != GL_NO_ERROR) {
    }
    glGenTextures(1, &result.id);
    glBindTexture(GL_TEXTURE_2D, result.id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE_VALUE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE_VALUE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
    glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
    glPixelStorei(GL_UNPACK_SWAP_BYTES, GL_FALSE);
    glPixelStorei(GL_UNPACK_LSB_FIRST, GL_FALSE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, surface->width, surface->height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    const GLenum upload_error = glGetError();
    result.width = surface->width;
    result.height = surface->height;
    g_sdl_free_surface(surface);

    if (upload_error != GL_NO_ERROR || result.id == 0) {
        if (result.id != 0) {
            glDeleteTextures(1, &result.id);
            result.id = 0;
        }
        static bool upload_error_logged = false;
        if (!upload_error_logged) {
            upload_error_logged = true;
            wchar_t diagnostic[256]{};
            swprintf(diagnostic, L"PANEL TEXTURE ERROR: OpenGL upload failed, error=0x%04X.", upload_error);
            log_line(diagnostic);
        }
        return result;
    }

    static bool upload_logged = false;
    if (!upload_logged) {
        upload_logged = true;
        wchar_t diagnostic[256]{};
        swprintf(diagnostic, L"PANEL TEXTURE UPLOAD OK: id=%u size=%ldx%ld packed_rgba_bytes=%llu",
                 result.id, result.width, result.height, static_cast<unsigned long long>(pixels.size()));
        log_line(diagnostic);
    }
    g_text_textures.emplace(key, result);
    return result;
}

GameSpriteTexture get_game_sprite(int32_t category, int32_t sprite_id, int32_t variant) {
    GameSpriteTexture result;
    if (category < 0 || sprite_id < 0 || sprite_id >= GAME_SPRITES_PER_CATEGORY ||
        variant < 0 || variant >= GAME_SPRITE_VARIANTS) {
        return result;
    }
    if (category == GAME_UI_SPRITE_CATEGORY && sprite_id >= GAME_UI_SPRITE_COUNT) {
        static bool range_error_logged = false;
        if (!range_error_logged) {
            range_error_logged = true;
            wchar_t diagnostic[256]{};
            swprintf(diagnostic,
                     L"PANEL SPRITE REJECTED: category=0x%X sprite=%ld exceeds UI count=%ld",
                     category, sprite_id, GAME_UI_SPRITE_COUNT);
            log_line(diagnostic);
        }
        return result;
    }

    const auto loader = reinterpret_cast<GameSpriteLoader>(game_address(GAME_SPRITE_LOADER_RVA));
    const int32_t cache_slot = loader(static_cast<uint32_t>(category), sprite_id, variant, 4);
    if (cache_slot < 0 || cache_slot >= GAME_SPRITE_VARIANTS) {
        return result;
    }

    const auto texture_table_pointer = static_cast<unsigned char**>(game_address(GAME_SPRITE_TEXTURE_TABLE_RVA));
    const auto* texture_table = reinterpret_cast<const unsigned char*>(texture_table_pointer[category]);
    if (texture_table == nullptr) {
        return result;
    }
    const size_t texture_offset =
        (static_cast<size_t>(sprite_id) * GAME_SPRITE_VARIANTS + static_cast<size_t>(cache_slot)) * sizeof(int32_t);
    const int32_t texture_id = read_field<int32_t>(texture_table + texture_offset);

    const size_t dimension_index =
        static_cast<size_t>(category) * GAME_SPRITES_PER_CATEGORY + static_cast<size_t>(sprite_id);
    const auto* width_table = static_cast<const unsigned char*>(game_address(GAME_SPRITE_WIDTH_TABLE_RVA));
    const auto* height_table = static_cast<const unsigned char*>(game_address(GAME_SPRITE_HEIGHT_TABLE_RVA));
    const int32_t width = read_field<int16_t>(width_table + dimension_index * sizeof(int16_t));
    const int32_t height = read_field<int16_t>(height_table + dimension_index * sizeof(int16_t));
    if (texture_id <= 0 || width <= 0 || height <= 0 || width > 8192 || height > 8192) {
        return result;
    }

    result.id = static_cast<GLuint>(texture_id);
    result.width = width;
    result.height = height;
    result.cache_slot = cache_slot;
    const auto diagnostic_key = std::make_tuple(category, sprite_id, variant);
    if (!g_sprite_diagnostics_logged[diagnostic_key]) {
        g_sprite_diagnostics_logged[diagnostic_key] = true;
        wchar_t diagnostic[384]{};
        swprintf(diagnostic,
                 L"PANEL GAME SPRITE: category=0x%X sprite=%ld variant=%ld cache_slot=%ld texture=%u original=%ldx%ld",
                 category, sprite_id, variant, cache_slot, result.id, width, height);
        log_line(diagnostic);
    }
    return result;
}

void draw_game_sprite(int32_t category, int32_t sprite_id, float x, float y,
                      float maximum_width, float maximum_height, int32_t variant = 0) {
    if (sprite_id < 0) {
        return;
    }
    const GameSpriteTexture texture = get_game_sprite(category, sprite_id, variant);
    if (texture.id == 0) {
        return;
    }
    const float scale = std::min(maximum_width / static_cast<float>(texture.width),
                                 maximum_height / static_cast<float>(texture.height));
    const float width = static_cast<float>(texture.width) * scale;
    const float height = static_cast<float>(texture.height) * scale;
    const float draw_x = x + (maximum_width - width) * 0.5f;
    const float draw_y = y + (maximum_height - height) * 0.5f;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture.id);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 1.0f);
    glVertex2f(draw_x, draw_y);
    glTexCoord2f(1.0f, 1.0f);
    glVertex2f(draw_x + width, draw_y);
    glTexCoord2f(1.0f, 0.0f);
    glVertex2f(draw_x + width, draw_y + height);
    glTexCoord2f(0.0f, 0.0f);
    glVertex2f(draw_x, draw_y + height);
    glEnd();
}

void draw_rectangle(float x, float y, float width, float height, float r, float g, float b, float a) {
    glDisable(GL_TEXTURE_2D);
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

void draw_frame(float x, float y, float width, float height, float thickness,
                float r, float g, float b, float a) {
    draw_rectangle(x, y, width, thickness, r, g, b, a);
    draw_rectangle(x, y + height - thickness, width, thickness, r, g, b, a);
    draw_rectangle(x, y + thickness, thickness, height - thickness * 2.0f, r, g, b, a);
    draw_rectangle(x + width - thickness, y + thickness, thickness, height - thickness * 2.0f, r, g, b, a);
}

void draw_text(const std::string& text, float x, float y, SdlColor color) {
    if (text.empty()) {
        return;
    }
    const TextTexture texture = get_text_texture(text, color);
    if (texture.id == 0) {
        return;
    }
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture.id);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f);
    glVertex2f(x, y);
    glTexCoord2f(1.0f, 0.0f);
    glVertex2f(x + texture.width, y);
    glTexCoord2f(1.0f, 1.0f);
    glVertex2f(x + texture.width, y + texture.height);
    glTexCoord2f(0.0f, 1.0f);
    glVertex2f(x, y + texture.height);
    glEnd();
}

constexpr float PANEL_COMMANDER_SIZE = 86.0f;
constexpr float PANEL_TROOP_SIZE = 58.0f;
constexpr float PANEL_CARD_GAP = 6.0f;
constexpr float PANEL_GROUP_PADDING = 8.0f;
constexpr float PANEL_GROUP_TITLE_HEIGHT = 27.0f;
constexpr float PANEL_GROUP_SPACING = 10.0f;
constexpr float PANEL_SCROLLBAR_WIDTH = 12.0f;
constexpr float PANEL_SCROLLBAR_GAP = 5.0f;
constexpr float PANEL_SCROLLBAR_MIN_THUMB = 34.0f;

struct GroupLayout {
    bool side_by_side = false;
    int32_t commander_rows = 0;
    int32_t troop_rows = 0;
    int32_t troops_per_row = 1;
    float commander_height = 0;
    float troop_height = 0;
    float height = 0;
};

GroupLayout get_group_layout(const ArmyGroup& group, float column_width) {
    GroupLayout layout;
    const size_t commander_count = group.commanders.size();
    const size_t troop_count = group.troops.size();
    layout.side_by_side = commander_count == 1;
    const float inner_width = std::max(80.0f, column_width - PANEL_GROUP_PADDING * 2.0f);

    if (layout.side_by_side) {
        const float troop_width = std::max(PANEL_TROOP_SIZE,
            inner_width - PANEL_COMMANDER_SIZE - PANEL_CARD_GAP);
        layout.troops_per_row = std::max(1, static_cast<int32_t>(
            (troop_width + PANEL_CARD_GAP) / (PANEL_TROOP_SIZE + PANEL_CARD_GAP)));
        layout.commander_rows = 1;
        layout.commander_height = PANEL_COMMANDER_SIZE;
    } else {
        if (commander_count > 0) {
            const int32_t commanders_per_row = std::max(1, static_cast<int32_t>(
                (inner_width + PANEL_CARD_GAP) / (PANEL_COMMANDER_SIZE + PANEL_CARD_GAP)));
            layout.commander_rows = static_cast<int32_t>(
                (commander_count + static_cast<size_t>(commanders_per_row) - 1) /
                static_cast<size_t>(commanders_per_row));
            layout.commander_height = layout.commander_rows * PANEL_COMMANDER_SIZE +
                                      (layout.commander_rows - 1) * PANEL_CARD_GAP;
        }
        layout.troops_per_row = std::max(1, static_cast<int32_t>(
            (inner_width + PANEL_CARD_GAP) / (PANEL_TROOP_SIZE + PANEL_CARD_GAP)));
    }

    if (troop_count > 0) {
        layout.troop_rows = static_cast<int32_t>(
            (troop_count + static_cast<size_t>(layout.troops_per_row) - 1) /
            static_cast<size_t>(layout.troops_per_row));
        layout.troop_height = layout.troop_rows * PANEL_TROOP_SIZE +
                              (layout.troop_rows - 1) * PANEL_CARD_GAP;
    }

    float cards_height = 0;
    if (layout.side_by_side) {
        cards_height = std::max(layout.commander_height, layout.troop_height);
    } else {
        cards_height = layout.commander_height + layout.troop_height;
        if (commander_count > 0 && troop_count > 0) {
            cards_height += PANEL_CARD_GAP;
        }
    }
    layout.height = PANEL_GROUP_PADDING * 2.0f + PANEL_GROUP_TITLE_HEIGHT + cards_height;
    return layout;
}

float get_column_content_height(int32_t column, float column_width) {
    float height = 0;
    for (const ArmyGroup& group : g_panel_groups) {
        const bool right = group.province_defence || group.independent;
        if ((column == 1) != right) {
            continue;
        }
        if (height > 0) {
            height += PANEL_GROUP_SPACING;
        }
        height += get_group_layout(group, column_width).height;
    }
    return height;
}

int32_t& panel_scroll_value(int32_t column) {
    return column == 0 ? g_panel_scroll_left : g_panel_scroll_right;
}

void set_panel_scroll(int32_t column, int32_t value) {
    const PanelScrollbar& scrollbar = g_panel_scrollbars[column];
    panel_scroll_value(column) = std::clamp(value, 0, scrollbar.max_scroll);
}

void configure_panel_scrollbar(int32_t column, float track_x, float track_y,
                               float viewport_height, float content_height) {
    PanelScrollbar& scrollbar = g_panel_scrollbars[column];
    scrollbar.track_x = track_x;
    scrollbar.track_y = track_y;
    scrollbar.track_width = PANEL_SCROLLBAR_WIDTH;
    scrollbar.track_height = std::max(1.0f, viewport_height);
    scrollbar.max_scroll = std::max(0, static_cast<int32_t>(content_height - viewport_height + 0.5f));
    scrollbar.page_scroll = std::max(1, static_cast<int32_t>(viewport_height * 0.85f));
    scrollbar.visible = scrollbar.max_scroll > 0;
    scrollbar.thumb_height = scrollbar.visible
        ? std::clamp(scrollbar.track_height * viewport_height / std::max(1.0f, content_height),
                     std::min(PANEL_SCROLLBAR_MIN_THUMB, scrollbar.track_height), scrollbar.track_height)
        : scrollbar.track_height;
    set_panel_scroll(column, panel_scroll_value(column));
    const float travel = std::max(0.0f, scrollbar.track_height - scrollbar.thumb_height);
    const float fraction = scrollbar.max_scroll > 0
        ? static_cast<float>(panel_scroll_value(column)) / static_cast<float>(scrollbar.max_scroll)
        : 0.0f;
    scrollbar.thumb_y = scrollbar.track_y + travel * fraction;
}

void draw_panel_scrollbar(int32_t column) {
    const PanelScrollbar& scrollbar = g_panel_scrollbars[column];
    if (!scrollbar.visible) {
        return;
    }
    draw_rectangle(scrollbar.track_x, scrollbar.track_y, scrollbar.track_width, scrollbar.track_height,
                   0.055f, 0.045f, 0.038f, 1.0f);
    draw_frame(scrollbar.track_x, scrollbar.track_y, scrollbar.track_width, scrollbar.track_height,
               1.0f, 0.30f, 0.22f, 0.13f, 1.0f);
    const bool active = g_panel_scroll_drag == column;
    draw_rectangle(scrollbar.track_x + 2.0f, scrollbar.thumb_y + 2.0f,
                   std::max(1.0f, scrollbar.track_width - 4.0f),
                   std::max(1.0f, scrollbar.thumb_height - 4.0f),
                   active ? 0.72f : 0.52f, active ? 0.52f : 0.36f, active ? 0.25f : 0.16f, 1.0f);
}

int32_t panel_scroll_for_thumb_top(int32_t column, float thumb_top) {
    const PanelScrollbar& scrollbar = g_panel_scrollbars[column];
    const float travel = scrollbar.track_height - scrollbar.thumb_height;
    if (!scrollbar.visible || travel <= 0.0f || scrollbar.max_scroll <= 0) {
        return 0;
    }
    const float fraction = std::clamp((thumb_top - scrollbar.track_y) / travel, 0.0f, 1.0f);
    return static_cast<int32_t>(fraction * static_cast<float>(scrollbar.max_scroll) + 0.5f);
}

void draw_entry_card(size_t entry_index, float x, float y, float size,
                     float content_top, float content_bottom) {
    const PanelEntry& entry = g_panel_entries[entry_index];
    float r = 0.13f;
    float g = 0.105f;
    float b = 0.095f;
    if (entry.commander) {
        if (entry.leadership_class == 2) {
            r = 0.27f;
            g = 0.09f;
            b = 0.38f;
        } else if (entry.leadership_class == 1) {
            r = 0.075f;
            g = 0.18f;
            b = 0.43f;
        } else {
            r = 0.40f;
            g = 0.085f;
            b = 0.065f;
        }
    }
    draw_rectangle(x, y, size, size, r, g, b, 1.0f);
    draw_game_sprite(GAME_UNIT_SPRITE_CATEGORY, entry.sprite_id,
                     x + 4.0f, y + 4.0f, size - 8.0f, size - 8.0f);

    if (entry.blessed) {
        draw_frame(x, y, size, size, 3.0f, 1.0f, 0.79f, 0.12f, 1.0f);
    } else if (entry.sacred) {
        draw_frame(x, y, size, size, 2.0f, 0.80f, 0.70f, 0.40f, 1.0f);
    } else {
        draw_frame(x, y, size, size, 1.0f, 0.055f, 0.04f, 0.03f, 1.0f);
    }

    if (!entry.commander || entry.count > 1) {
        const std::string count = scout_count_text(entry.count, entry.owner, entry.leader,
                                                   entry.type, entry.unit_index);
        const SdlColor shadow{0, 0, 0, 255};
        const SdlColor white{255, 247, 224, 255};
        draw_text(count, x + 5.0f, y + size - 23.0f, shadow);
        draw_text(count, x + 4.0f, y + size - 24.0f, white);
    }

    if (entry.pretender) {
        draw_game_sprite(GAME_STAT_SPRITE_CATEGORY, GAME_PRETENDER_ICON,
                         x - 3.0f, y - 3.0f, 25.0f, 25.0f, GAME_STAT_SPRITE_VARIANT);
    } else if (entry.prophet) {
        draw_game_sprite(GAME_STAT_SPRITE_CATEGORY, GAME_PROPHET_ICON,
                         x - 3.0f, y - 3.0f, 25.0f, 25.0f, GAME_STAT_SPRITE_VARIANT);
    }

    if (y + size >= content_top && y <= content_bottom) {
        g_panel_hits.push_back(PanelCardHit{x, y, size, size, entry_index});
    }
}

bool defence_group_has_deployment(const ArmyGroup& group) {
    if (g_panel_pd_random_battle_set || !group.province_defence ||
        group.commander < -3 || group.commander > -2) {
        return false;
    }
    const int32_t set_number = -group.commander - 2;
    if (!g_panel_defence_set_valid[set_number]) {
        return false;
    }
    const DefenceSet& set = g_panel_defence_sets[set_number];
    for (int32_t slot = 0; slot < GAME_DEFENCE_SLOTS; ++slot) {
        if (set.special_types[slot] > 0 && set.special_types[slot] <= MAX_UNIT_TYPE) {
            return true;
        }
    }
    return false;
}

std::string panel_nation_name(int32_t owner) {
    if (owner < 0 || owner > 499) {
        return "Unknown nation";
    }
    const auto* name = static_cast<const char*>(game_address(
        GAME_NATION_NAME_TABLE_RVA +
        static_cast<uintptr_t>(owner) * GAME_NATION_NAME_RECORD_SIZE));
    return utf8(game_string(name, GAME_NATION_NAME_RECORD_SIZE - 1));
}

void render_army_group(const ArmyGroup& group, const GroupLayout& layout,
                       float x, float y, float column_width,
                       float content_top, float content_bottom) {
    const SdlColor title{239, 218, 169, 255};
    draw_rectangle(x, y, column_width, layout.height, 0.235f, 0.125f, 0.080f, 0.98f);
    draw_frame(x, y, column_width, layout.height, 1.0f, 0.38f, 0.25f, 0.13f, 1.0f);
    float title_x = x + PANEL_GROUP_PADDING;
    if (!group.province_defence && !group.independent) {
        if (group.owner >= 5 && group.owner <= 499) {
            draw_game_sprite(GAME_NATION_FLAG_SPRITE_CATEGORY, group.owner + 1,
                             title_x, y + 3.0f, 25.0f, 21.0f,
                             GAME_NATION_FLAG_SPRITE_VARIANT);
            title_x += 31.0f;
        }
        draw_text(panel_nation_name(group.owner) + " · " + group.title,
                  title_x, y + 4.0f, title);
    } else {
        draw_text(group.title, title_x, y + 4.0f, title);
    }
    const bool ordinary_deployment = !group.province_defence && group.commander >= 0 &&
                                     !group.commanders.empty();
    const bool deployment_intel = g_panel_intel_available && g_panel_intel_accuracy <= 30;
    if (deployment_intel && (ordinary_deployment || defence_group_has_deployment(group)) &&
        y + PANEL_GROUP_TITLE_HEIGHT >= content_top && y <= content_bottom) {
        const float button_width = 100.0f;
        const float button_height = 24.0f;
        const float button_x = x + column_width - button_width - 5.0f;
        const float button_y = y + 1.5f;
        draw_rectangle(button_x, button_y, button_width, button_height, 0.10f, 0.075f, 0.055f, 1.0f);
        draw_frame(button_x, button_y, button_width, button_height, 1.0f,
                   0.55f, 0.40f, 0.20f, 1.0f);
        const TextTexture button_text = get_text_texture("Formation", title);
        draw_text("Formation",
                  button_x + (button_width - button_text.width) * 0.5f,
                  button_y + (button_height - button_text.height) * 0.5f,
                  title);
        g_panel_deployment_hits.push_back(
            PanelDeploymentHit{button_x, button_y, button_width, button_height, group.commander});
    }

    const float cards_y = y + PANEL_GROUP_PADDING + PANEL_GROUP_TITLE_HEIGHT;
    const float inner_x = x + PANEL_GROUP_PADDING;
    const float inner_width = column_width - PANEL_GROUP_PADDING * 2.0f;

    if (layout.side_by_side) {
        draw_entry_card(group.commanders.front(), inner_x, cards_y, PANEL_COMMANDER_SIZE,
                        content_top, content_bottom);
        const float troops_x = inner_x + PANEL_COMMANDER_SIZE + PANEL_CARD_GAP;
        for (size_t i = 0; i < group.troops.size(); ++i) {
            const int32_t row = static_cast<int32_t>(i / static_cast<size_t>(layout.troops_per_row));
            const int32_t column = static_cast<int32_t>(i % static_cast<size_t>(layout.troops_per_row));
            draw_entry_card(group.troops[i],
                            troops_x + column * (PANEL_TROOP_SIZE + PANEL_CARD_GAP),
                            cards_y + row * (PANEL_TROOP_SIZE + PANEL_CARD_GAP),
                            PANEL_TROOP_SIZE, content_top, content_bottom);
        }
        return;
    }

    if (!group.commanders.empty()) {
        const int32_t commanders_per_row = std::max(1, static_cast<int32_t>(
            (inner_width + PANEL_CARD_GAP) / (PANEL_COMMANDER_SIZE + PANEL_CARD_GAP)));
        for (size_t i = 0; i < group.commanders.size(); ++i) {
            const int32_t row = static_cast<int32_t>(i / static_cast<size_t>(commanders_per_row));
            const int32_t column = static_cast<int32_t>(i % static_cast<size_t>(commanders_per_row));
            draw_entry_card(group.commanders[i],
                            inner_x + column * (PANEL_COMMANDER_SIZE + PANEL_CARD_GAP),
                            cards_y + row * (PANEL_COMMANDER_SIZE + PANEL_CARD_GAP),
                            PANEL_COMMANDER_SIZE, content_top, content_bottom);
        }
    }

    const float troops_y = cards_y + layout.commander_height +
                           (!group.commanders.empty() && !group.troops.empty() ? PANEL_CARD_GAP : 0.0f);
    for (size_t i = 0; i < group.troops.size(); ++i) {
        const int32_t row = static_cast<int32_t>(i / static_cast<size_t>(layout.troops_per_row));
        const int32_t column = static_cast<int32_t>(i % static_cast<size_t>(layout.troops_per_row));
        draw_entry_card(group.troops[i],
                        inner_x + column * (PANEL_TROOP_SIZE + PANEL_CARD_GAP),
                        troops_y + row * (PANEL_TROOP_SIZE + PANEL_CARD_GAP),
                        PANEL_TROOP_SIZE, content_top, content_bottom);
    }
}

void render_panel_column(int32_t column, float x, float width, float scroll,
                         float content_top, float content_bottom) {
    const SdlColor muted{177, 179, 183, 255};
    bool any_group = false;
    float y = content_top - scroll;
    for (const ArmyGroup& group : g_panel_groups) {
        const bool right = group.province_defence || group.independent;
        if ((column == 1) != right) {
            continue;
        }
        any_group = true;
        const GroupLayout layout = get_group_layout(group, width);
        if (y + layout.height >= content_top && y <= content_bottom) {
            render_army_group(group, layout, x, y, width, content_top, content_bottom);
        }
        y += layout.height + PANEL_GROUP_SPACING;
    }
    if (!any_group) {
        draw_text(column == 0 ? "No mobile armies found." :
                                "No defence or independent armies found.",
                  x + 8.0f, content_top + 12.0f, muted);
        if (column == 1 && g_panel_independent_records == 0 && g_panel_defence_value == 0) {
            draw_text("No garrison in this province's strategic records.",
                      x + 8.0f, content_top + 43.0f, muted);
        }
    }
}

void render_panel(void* window) {
    if (!initialize_renderer()) {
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

    g_panel_width = static_cast<float>(std::min<int32_t>(1100, std::max(400, g_drawable_width - 60)));
    g_panel_height = static_cast<float>(std::min<int32_t>(720, std::max(320, g_drawable_height - 60)));
    g_panel_x = (g_drawable_width - g_panel_width) * 0.5f;
    g_panel_y = (g_drawable_height - g_panel_height) * 0.5f;

    draw_rectangle(g_panel_x, g_panel_y, g_panel_width, g_panel_height, 0.035f, 0.04f, 0.05f, 0.97f);
    draw_rectangle(g_panel_x, g_panel_y, g_panel_width, 58.0f, 0.17f, 0.10f, 0.055f, 1.0f);
    draw_rectangle(g_panel_x, g_panel_y + 58.0f, g_panel_width, 2.0f, 0.62f, 0.47f, 0.22f, 1.0f);

    const SdlColor title{242, 224, 176, 255};
    const SdlColor normal{232, 232, 232, 255};
    const SdlColor muted{172, 178, 185, 255};
    char header[512]{};
    snprintf(header, sizeof(header), "Armies: %s", g_panel_province_name.c_str());
    draw_text(header, g_panel_x + 20.0f, g_panel_y + 10.0f, title);
    draw_text(panel_intel_description(), g_panel_x + 20.0f, g_panel_y + 34.0f, muted);
    draw_text("` / Esc — close", g_panel_x + g_panel_width - 210.0f, g_panel_y + 10.0f, muted);
    if (g_panel_intel_available && g_panel_intel_estimated_total >= 0) {
        char total[96]{};
        snprintf(total, sizeof(total), "Total: %s%d",
                 g_panel_intel_accuracy <= 0 ? "" : "~", g_panel_intel_estimated_total);
        draw_text(total, g_panel_x + g_panel_width - 210.0f, g_panel_y + 34.0f, title);
    }

    if (!g_panel_intel_available) {
        draw_rectangle(g_panel_x + 14.0f, g_panel_y + 82.0f, g_panel_width - 28.0f, 118.0f,
                       0.085f, 0.065f, 0.052f, 1.0f);
        draw_text("Insufficient scouting data.",
                  g_panel_x + 34.0f, g_panel_y + 105.0f, title);
        draw_text("A Scout Report, scout/spy, scrying, or an owned/allied",
                  g_panel_x + 34.0f, g_panel_y + 140.0f, muted);
        draw_text("province is required.",
                  g_panel_x + 34.0f, g_panel_y + 163.0f, muted);
    } else {
    const float column_gap = 10.0f;
    const float column_width = (g_panel_width - 28.0f - column_gap) * 0.5f;
    const float left_x = g_panel_x + 14.0f;
    const float right_x = left_x + column_width + column_gap;
    const float content_top = g_panel_y + 116.0f;
    const float content_bottom = g_panel_y + g_panel_height - 14.0f;
    const float content_height = std::max(1.0f, content_bottom - content_top);

    draw_rectangle(g_panel_x + 14.0f, g_panel_y + 67.0f, g_panel_width - 28.0f, 42.0f,
                   0.085f, 0.065f, 0.052f, 1.0f);
    draw_game_sprite(GAME_STAT_SPRITE_CATEGORY, GAME_SWORD_ICON,
                     left_x + 5.0f, g_panel_y + 70.0f, 34.0f, 34.0f, GAME_STAT_SPRITE_VARIANT);
    draw_game_sprite(GAME_STAT_SPRITE_CATEGORY, GAME_SHIELD_ICON,
                     right_x + 5.0f, g_panel_y + 70.0f, 34.0f, 34.0f, GAME_STAT_SPRITE_VARIANT);
    size_t mobile_commanders = 0;
    size_t defence_commanders = 0;
    for (const ArmyGroup& group : g_panel_groups) {
        if (group.province_defence || group.independent) {
            defence_commanders += group.commanders.size();
        } else {
            mobile_commanders += group.commanders.size();
        }
    }
    char mobile_heading[256]{};
    char defence_heading[320]{};
    char defence_value[32]{};
    if (g_panel_intel_accuracy <= 0) {
        snprintf(defence_value, sizeof(defence_value), "%d", g_panel_defence_value);
    } else {
        snprintf(defence_value, sizeof(defence_value), "?");
    }
    snprintf(mobile_heading, sizeof(mobile_heading), "Mobile Armies · Commanders: %llu",
             static_cast<unsigned long long>(mobile_commanders));
    snprintf(defence_heading, sizeof(defence_heading),
             "Defence & Independents · Commanders: %llu · PD: %s",
             static_cast<unsigned long long>(defence_commanders), defence_value);
    draw_text(mobile_heading, left_x + 47.0f, g_panel_y + 75.0f, normal);
    draw_text(defence_heading, right_x + 47.0f, g_panel_y + 75.0f, normal);
    draw_rectangle(right_x - column_gap * 0.5f, g_panel_y + 67.0f, 1.0f, content_bottom - g_panel_y - 67.0f,
                   0.42f, 0.31f, 0.17f, 1.0f);

    const float cards_width = std::max(80.0f, column_width - PANEL_SCROLLBAR_WIDTH - PANEL_SCROLLBAR_GAP);
    const float left_content = get_column_content_height(0, cards_width);
    const float right_content = get_column_content_height(1, cards_width);
    configure_panel_scrollbar(0, left_x + cards_width + PANEL_SCROLLBAR_GAP,
                              content_top, content_height, left_content);
    configure_panel_scrollbar(1, right_x + cards_width + PANEL_SCROLLBAR_GAP,
                              content_top, content_height, right_content);

    g_panel_hits.clear();
    g_panel_deployment_hits.clear();
    glEnable(GL_SCISSOR_TEST);
    glScissor(static_cast<GLint>(left_x), static_cast<GLint>(g_drawable_height - content_bottom),
              static_cast<GLsizei>(cards_width), static_cast<GLsizei>(content_height));
    render_panel_column(0, left_x, cards_width, static_cast<float>(g_panel_scroll_left), content_top, content_bottom);
    glScissor(static_cast<GLint>(right_x), static_cast<GLint>(g_drawable_height - content_bottom),
              static_cast<GLsizei>(cards_width), static_cast<GLsizei>(content_height));
    render_panel_column(1, right_x, cards_width, static_cast<float>(g_panel_scroll_right), content_top, content_bottom);
    glDisable(GL_SCISSOR_TEST);
    draw_panel_scrollbar(0);
    draw_panel_scrollbar(1);
    }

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

#include "deployment_stage13b.inc"

void swap_window_hook(void* window) {
    if (g_panel_visible) {
        render_panel(window);
        render_deployment_overlay(window);
    }
    g_original_swap_window(window);
}

#include "file_unit_view_stage9a.inc"

void open_native_prototype_view(const PanelEntry& entry) {
    if (entry.type <= 0 || entry.type > MAX_UNIT_TYPE) {
        log_line(L"NATIVE PROTOTYPE VIEW ABORTED: invalid unit type.");
        return;
    }
    wchar_t diagnostic[384]{};
    swprintf(diagnostic, L"NATIVE PROTOTYPE VIEW OPEN: type=%ld mode=%ld owner=%ld province=%ld",
             entry.type, entry.prototype_view_mode, entry.owner, g_panel_province);
    log_line(diagnostic);
    g_native_unit_view_active = true;
    g_panel_visible = false;
    const auto view = reinterpret_cast<GamePrototypeViewFunction>(game_address(GAME_PROTOTYPE_VIEW_FUNCTION_RVA));
    view(entry.type, entry.prototype_view_mode, static_cast<uint32_t>(entry.owner), g_panel_province);
    g_native_unit_view_active = false;
    swprintf(diagnostic, L"NATIVE PROTOTYPE VIEW CLOSED: type=%ld", entry.type);
    log_line(diagnostic);
}

void open_native_unit_view(int32_t unit_index) {
    if (unit_index < 0 || unit_index > MAX_UNIT_INDEX || unit_index > game_int32(HIGHEST_UNIT_RVA)) {
        log_line(L"NATIVE UNIT VIEW ABORTED: invalid unit index.");
        return;
    }
    const auto* record = static_cast<const unsigned char*>(game_address(
        UNIT_ARRAY_RVA + static_cast<uintptr_t>(unit_index) * UNIT_RECORD_SIZE));
    const int32_t hp = read_field<int16_t>(record + 0x5A);
    const int32_t province = read_field<int16_t>(record + 0x5C);
    if (hp <= 0 || province != g_panel_province) {
        wchar_t diagnostic[256]{};
        swprintf(diagnostic, L"NATIVE UNIT VIEW ABORTED: unit=%ld hp=%ld province=%ld panel_province=%ld",
                 unit_index, hp, province, g_panel_province);
        log_line(diagnostic);
        return;
    }

    wchar_t diagnostic[384]{};
    swprintf(diagnostic, L"NATIVE UNIT VIEW OPEN: unit=%ld type=%d hp=%ld province=%ld",
             unit_index, static_cast<int>(read_field<int16_t>(record + 0x58)), hp, province);
    log_line(diagnostic);
    g_native_unit_view_active = true;
    g_panel_visible = false;
    const auto view = reinterpret_cast<GameUnitViewFunction>(game_address(GAME_UNIT_VIEW_FUNCTION_RVA));
    view(static_cast<uint32_t>(unit_index), nullptr, 1, 0);
    g_native_unit_view_active = false;
    swprintf(diagnostic, L"NATIVE UNIT VIEW CLOSED: unit=%ld", unit_index);
    log_line(diagnostic);
}

void toggle_panel() {
    if (g_panel_visible) {
        g_panel_visible = false;
        g_deployment_visible = false;
        g_panel_scroll_drag = -1;
        g_panel_scroll_drag_offset = 0;
        log_line(L"PANEL CLOSED");
        return;
    }
    dump_selected_army();
    rebuild_panel_entries();
    g_panel_visible = true;
    wchar_t buffer[704]{};
    swprintf(buffer, L"PANEL OPENED: province=%ld player=%ld intel=%ld accuracy=%ld estimated_total=%ld army_groups=%llu entries=%llu mobile_records=%ld independent_records=%ld stealth_live=%ld stealth_file=%ld",
             g_panel_province, g_panel_player, g_panel_intel_available ? 1 : 0,
             g_panel_intel_accuracy, g_panel_intel_estimated_total,
             static_cast<unsigned long long>(g_panel_groups.size()),
             static_cast<unsigned long long>(g_panel_entries.size()),
             g_panel_mobile_records, g_panel_independent_records,
             g_panel_stealth_filtered_records, g_panel_stealth_filtered_file_records);
    log_line(buffer);
}

void set_mouse_position(int32_t x, int32_t y) {
    const float scale_x = static_cast<float>(g_drawable_width) / std::max(1, g_window_width);
    const float scale_y = static_cast<float>(g_drawable_height) / std::max(1, g_window_height);
    g_mouse_x = x * scale_x;
    g_mouse_y = y * scale_y;
}

void update_mouse_position(const unsigned char* bytes) {
    int32_t x = 0;
    int32_t y = 0;
    memcpy(&x, bytes + 20, sizeof(x));
    memcpy(&y, bytes + 24, sizeof(y));
    set_mouse_position(x, y);
}

bool mouse_inside_panel() {
    return g_mouse_x >= g_panel_x && g_mouse_x <= g_panel_x + g_panel_width &&
           g_mouse_y >= g_panel_y && g_mouse_y <= g_panel_y + g_panel_height;
}

bool process_panel_mouse_event(uint32_t type, const unsigned char* bytes) {
    if (type == SDL_MOUSEMOTION_EVENT || type == SDL_MOUSEBUTTONDOWN_EVENT || type == SDL_MOUSEBUTTONUP_EVENT) {
        update_mouse_position(bytes);
    }
    if (!g_panel_visible || (type != SDL_MOUSEMOTION_EVENT && type != SDL_MOUSEBUTTONDOWN_EVENT &&
                             type != SDL_MOUSEBUTTONUP_EVENT && type != SDL_MOUSEWHEEL_EVENT)) {
        return false;
    }

    if (g_deployment_visible) {
        return process_deployment_mouse_event(type, bytes);
    }

    if (type == SDL_MOUSEWHEEL_EVENT) {
        // Scrolling is deliberately scrollbar-only in this stage. If a wheel event
        // does reach this hook, consume it rather than zooming the strategic map.
        return true;
    }
    if (type == SDL_MOUSEMOTION_EVENT && g_panel_scroll_drag >= 0) {
        const int32_t column = g_panel_scroll_drag;
        set_panel_scroll(column, panel_scroll_for_thumb_top(
            column, g_mouse_y - g_panel_scroll_drag_offset));
        return true;
    }
    if (type == SDL_MOUSEBUTTONUP_EVENT && bytes[16] == 1 && g_panel_scroll_drag >= 0) {
        const int32_t column = g_panel_scroll_drag;
        g_panel_scroll_drag = -1;
        g_panel_scroll_drag_offset = 0;
        wchar_t diagnostic[256]{};
        swprintf(diagnostic, L"PANEL SCROLLBAR DRAG END: column=%ld scroll=%ld max=%ld",
                 column, panel_scroll_value(column), g_panel_scrollbars[column].max_scroll);
        log_line(diagnostic);
        return true;
    }
    if (!mouse_inside_panel()) {
        return false;
    }
    if (type == SDL_MOUSEBUTTONDOWN_EVENT && bytes[16] == 1) {
        for (int32_t column = 0; column < 2; ++column) {
            const PanelScrollbar& scrollbar = g_panel_scrollbars[column];
            if (!scrollbar.visible ||
                g_mouse_x < scrollbar.track_x - 2.0f ||
                g_mouse_x > scrollbar.track_x + scrollbar.track_width + 2.0f ||
                g_mouse_y < scrollbar.track_y ||
                g_mouse_y > scrollbar.track_y + scrollbar.track_height) {
                continue;
            }

            if (g_mouse_y >= scrollbar.thumb_y &&
                g_mouse_y <= scrollbar.thumb_y + scrollbar.thumb_height) {
                g_panel_scroll_drag = column;
                g_panel_scroll_drag_offset = g_mouse_y - scrollbar.thumb_y;
                wchar_t diagnostic[256]{};
                swprintf(diagnostic, L"PANEL SCROLLBAR DRAG START: column=%ld scroll=%ld max=%ld",
                         column, panel_scroll_value(column), scrollbar.max_scroll);
                log_line(diagnostic);
            } else {
                const int32_t previous = panel_scroll_value(column);
                const int32_t delta = g_mouse_y < scrollbar.thumb_y
                    ? -scrollbar.page_scroll : scrollbar.page_scroll;
                set_panel_scroll(column, previous + delta);
                wchar_t diagnostic[256]{};
                swprintf(diagnostic, L"PANEL SCROLLBAR PAGE: column=%ld scroll=%ld->%ld max=%ld",
                         column, previous, panel_scroll_value(column), scrollbar.max_scroll);
                log_line(diagnostic);
            }
            return true;
        }

        for (const PanelDeploymentHit& hit : g_panel_deployment_hits) {
            if (g_mouse_x >= hit.x && g_mouse_x <= hit.x + hit.width &&
                g_mouse_y >= hit.y && g_mouse_y <= hit.y + hit.height) {
                open_deployment_view(hit.commander);
                return true;
            }
        }

        bool entry_clicked = false;
        for (const PanelCardHit& hit : g_panel_hits) {
            if (g_mouse_x >= hit.x && g_mouse_x <= hit.x + hit.width &&
                g_mouse_y >= hit.y && g_mouse_y <= hit.y + hit.height) {
                const PanelEntry& entry = g_panel_entries[hit.entry];
                wchar_t buffer[1024]{};
                swprintf(buffer,
                         L"PANEL ENTRY CLICKED: type=%ld owner=%ld commander=%ld count=%ld unit=%ld sacred=%ld blessed=%ld prophet=%ld pretender=%ld leadership=%ld name=\"%s\"",
                         entry.type, entry.owner, entry.leader, entry.count, entry.unit_index,
                         entry.sacred ? 1 : 0, entry.blessed ? 1 : 0, entry.prophet ? 1 : 0,
                         entry.pretender ? 1 : 0, entry.leadership_class, ascii_text(entry.name.c_str()).c_str());
                log_line(buffer);
                entry_clicked = true;
                if (entry.province_defence) {
                    open_native_prototype_view(entry);
                } else if (entry.file_only) {
                    open_file_only_unit_view(entry);
                } else {
                    open_native_unit_view(entry.unit_index);
                }
                break;
            }
        }
        if (!entry_clicked) {
            log_line(L"PANEL CLICK NO ENTRY");
        }
    }
    return true;
}
