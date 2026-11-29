#include "menu.h"
#include "components.h"

#include <format>

static void draw_aimbot_tab(const ImVec4& accent, float col_w, float col_h, float gap)
{
    using namespace ImGui;

    BeginGroup();
    {
        BeginSection("general", ImVec2(col_w, section_fit), accent);
        {
            FlatCheckbox("enabled", &g_vars->aimbot.enabled, accent);
            FlatKeybind("aim key", &g_vars->aimbot.key, accent);
        }
        EndSection();

        BeginSection("hitscan", ImVec2(col_w, section_fit), accent);
        {
            auto& cfg = g_vars->aimbot.hitscan;
            static const char* const bones[] = { "auto", "head", "body", "pelvis", "chest" };
            const combo_item_t filters[] = {
                { "players", &cfg.target_players },
                { "buildings", &cfg.target_buildings },
                { "ignore friends", &cfg.ignore_friends },
                { "ignore cloaked", &cfg.ignore_cloaked },
            };

            FlatCheckbox("enabled", &cfg.enabled, accent);
            FlatMultiCombo("filters", filters, IM_ARRAYSIZE(filters), accent);
            FlatCombo("bone", &cfg.bone.value, bones, IM_ARRAYSIZE(bones), accent);
            FlatSliderFloat("fov", &cfg.fov, 0.f, 180.f, "%.1f", accent);
            FlatCheckbox("auto shoot", &cfg.auto_shoot, accent);
        }
        EndSection();

        BeginSection("draw", ImVec2(col_w, section_fit), accent);
        {
            static const char* const path_styles[] = { "line", "separators", "boxes" };
            FlatCheckbox("hitbox matrix", &g_vars->aimbot.draw.draw_hitbox, accent);
            FlatCheckbox("aim angle", &g_vars->aimbot.draw.draw_aim_angle, accent);
            FlatCheckbox("simulation path", &g_vars->aimbot.draw.draw_path, accent);
            FlatCheckbox("path bbox", &g_vars->aimbot.draw.path_bbox, accent);
            FlatCombo("path style", &g_vars->aimbot.draw.path_style, path_styles, IM_ARRAYSIZE(path_styles), accent);
            FlatSliderFloat("path time", &g_vars->aimbot.draw.path_duration, 0.5f, 15.f, "%.1fs", accent);
            FlatColorEdit("path color", &g_vars->aimbot.draw.path_color, accent);
            FlatCheckbox("projectile path", &g_vars->aimbot.draw.draw_projectile_path, accent);
            FlatColorEdit("projectile path color", &g_vars->aimbot.draw.projectile_path_color, accent);
        }
        EndSection();
    }
    EndGroup();

    SameLine(0.f, gap);

    BeginGroup();
    {
        BeginSection("projectile", ImVec2(col_w, section_fit), accent);
        {
            auto& cfg = g_vars->aimbot.projectile;
            static const char* const aim_positions[] = { "feet", "body", "head", "auto" };
            static const char* const move_methods[] = { "forward only", "from velocity" };

            const combo_item_t filters[] = {
                { "players", &cfg.target_players },
                { "buildings", &cfg.target_buildings },
                { "ignore friends", &cfg.ignore_friends },
                { "ignore cloaked", &cfg.ignore_cloaked },
            };

            FlatCheckbox("enabled", &cfg.enabled, accent);
            FlatMultiCombo("filters", filters, IM_ARRAYSIZE(filters), accent);
            FlatSliderFloat("fov", &cfg.fov, 0.f, 180.f, "%.1f", accent);
            FlatSliderFloat("hitchance", &cfg.hitchance, 0.f, 100.f, "%.0f%%", accent);
            FlatSliderFloat("sim time", &cfg.max_simulation_time, 0.1f, 5.f, "%.1fs", accent);
            FlatSliderInt("max targets", &cfg.max_targets, 1, 10, "%d", accent);
            FlatCheckbox("multipoint", &cfg.multipoint, accent);
            FlatCheckbox("auto shoot", &cfg.auto_shoot, accent);
            FlatCombo("aim position", &cfg.aim_position, aim_positions, IM_ARRAYSIZE(aim_positions), accent);
            FlatCombo("move method", &cfg.movement_method, move_methods, IM_ARRAYSIZE(move_methods), accent);
            const combo_item_t strafe_prediction[] = {
                { "ground", &cfg.ground_strafe_prediction },
                { "air", &cfg.air_strafe_prediction },
            };

            FlatMultiCombo("strafe prediction", strafe_prediction, IM_ARRAYSIZE(strafe_prediction), accent);
        }
        EndSection();


        BeginSection("melee", ImVec2(col_w, section_fit), accent);
        {
            auto& cfg = g_vars->aimbot.melee;
            static const char* const bones[] = { "auto", "body", "chest", "pelvis" };

            const combo_item_t filters[] = {
                { "players", &cfg.target_players },
                { "buildings", &cfg.target_buildings },
                { "ignore friends", &cfg.ignore_friends },
                { "ignore cloaked", &cfg.ignore_cloaked },
            };

            FlatCheckbox("enabled", &cfg.enabled, accent);
            FlatMultiCombo("filters", filters, IM_ARRAYSIZE(filters), accent);
            FlatSliderFloat("fov", &cfg.fov, 0.f, 180.f, "%.1f", accent);
            FlatCombo("aim position", &cfg.bone.value, bones, IM_ARRAYSIZE(bones), accent);
            FlatCheckbox("auto swing", &cfg.auto_swing, accent);
            FlatCheckbox("predict swing", &cfg.predict_swing, accent);
            if (cfg.predict_swing)
                FlatSliderFloat("predict amount", &cfg.predict_amount, 0.f, 0.4f, "%.2fs", accent);
        }
        EndSection();

    }
    EndGroup();
}

static void draw_esp_tab(const ImVec4& accent, float col_w, float col_h, float gap)
{
    using namespace ImGui;

    BeginGroup();
    {
        BeginSection("players", ImVec2(col_w, section_fit), accent);
        {
            auto& cfg = g_vars->esp.players;
            FlatCheckbox("box", &cfg.box, accent);
            FlatCheckbox("name", &cfg.name, accent);
            FlatCheckbox("health bar", &cfg.healthbar, accent);
            FlatCheckbox("distance", &cfg.distance, accent);
            FlatCheckbox("team check", &cfg.team_check, accent);
        }
        EndSection();

        BeginSection("glow", ImVec2(col_w, section_fit), accent);
        {
            auto& cfg = g_vars->glow;

            const combo_item_t targets[] = {
                { "players", &cfg.players },
                { "buildings", &cfg.buildings },
                { "ignore teammates", &cfg.ignore_teammates },
            };

            FlatCheckbox("enabled", &cfg.enabled, accent);
            FlatMultiCombo("targets", targets, IM_ARRAYSIZE(targets), accent);
            FlatSliderInt("thickness", &cfg.thickness, 1, 3, "%d", accent);
            FlatColorEdit("red", &cfg.red_color, accent);
            FlatColorEdit("blu", &cfg.blu_color, accent);
            FlatColorEdit("green", &cfg.green_color, accent);
            FlatColorEdit("yellow", &cfg.yellow_color, accent);
        }
        EndSection();
    }
    EndGroup();

    SameLine(0.f, gap);

    BeginGroup();
    {
        BeginSection("buildings", ImVec2(col_w, section_fit), accent);
        {
            auto& cfg = g_vars->esp.buildings;
            FlatCheckbox("box", &cfg.box, accent);
            FlatCheckbox("name", &cfg.name, accent);
            FlatCheckbox("health bar", &cfg.healthbar, accent);
            FlatCheckbox("distance", &cfg.distance, accent);
            FlatCheckbox("team check", &cfg.team_check, accent);
        }
        EndSection();

        BeginSection("chams", ImVec2(col_w, section_fit), accent);
        {
            auto& cfg = g_vars->chams;

            const combo_item_t targets[] = {
                { "players", &cfg.players },
                { "buildings", &cfg.buildings },
                { "ignore teammates", &cfg.ignore_teammates },
            };

            FlatCheckbox("enabled", &cfg.enabled, accent);
            FlatMultiCombo("targets", targets, IM_ARRAYSIZE(targets), accent);
            FlatCheckbox("through walls", &cfg.through_walls, accent);
            FlatSliderFloat("alpha", &cfg.alpha, 0.f, 1.f, "%.2f", accent);
        }
        EndSection();
    }
    EndGroup();
}

static void draw_misc_tab(const ImVec4& accent, float col_w, float col_h, float gap)
{
    using namespace ImGui;

    BeginGroup();
    {
        BeginSection("movement", ImVec2(col_w, section_fit), accent);
        {
            auto& move = g_vars->movement;

            FlatCheckbox("bunnyhop", &move.bunnyhop, accent);
            FlatCheckbox("auto strafe", &move.auto_strafe, accent);

            if (move.auto_strafe)
            {
                FlatSliderFloat("turn scale", &move.auto_strafe_turn_scale, 0.f, 1.f, "%.1f", accent);
                FlatSliderFloat("max delta", &move.auto_strafe_max_delta, 0.f, 180.f, "%.0f", accent);
            }
        }
        EndSection();

        BeginSection("removals", ImVec2(col_w, section_fit), accent);
        {
            FlatCheckbox("no punch", &g_vars->removals.no_punch, accent);
        }
        EndSection();

        BeginSection("automations", ImVec2(col_w, section_fit), accent);
        {
            FlatCheckbox("auto detonate", &g_vars->automations.auto_det, accent);
            FlatSliderInt("auto detonate range", &g_vars->automations.auto_det_range, 1, 100, "%d%%", accent);
        }
        EndSection();
    }
    EndGroup();

    SameLine(0.f, gap);

    BeginGroup();
    {
        BeginSection("killfeed", ImVec2(col_w, section_fit), accent);
        {
            static const char* const icons[] = { "none", "sawblade", "pumpkin", "armageddon", "trains", "skull", "saxxy" };
            static const char* const overlays[] = { "none", "australium", "crit" };
            static const char* const domination[] = { "none", "domination", "revenge", "both" };

            FlatCheckbox("preserve", &g_vars->killfeed.preserve, accent);
            FlatCombo("icon", &g_vars->killfeed.icon.value, icons, IM_ARRAYSIZE(icons), accent);
            FlatCombo("overlay", &g_vars->killfeed.overlays.value, overlays, IM_ARRAYSIZE(overlays), accent);
            FlatCombo("domination", &g_vars->killfeed.domination.value, domination, IM_ARRAYSIZE(domination), accent);
        }
        EndSection();
    }
    EndGroup();
}

static void draw_settings_tab(const ImVec4& accent, float col_w, float col_h, float gap)
{
    using namespace ImGui;

    BeginSection("interface", ImVec2(col_w, section_fit), accent);
    {
        FlatCheckbox("optimized rendering", &g_vars->gui.optimized_rendering, accent);
        FlatColorEdit("accent color", &g_vars->gui.accent_color.value, accent);
        // gonna hardcode this one to 1 since it looks like shit on any other number
        //FlatSliderFloat("ui scale", &ui_font_scale, 0.7f, 1.3f, "%.2f", accent);
    }
    EndSection();

    SameLine(0.f, gap);

    BeginSection("configs", ImVec2(col_w, section_fit), accent);
    {
        static char name_buf[64] = "";
        static int selected = 0;
        static float message_timer = 0.f;
        static char message[64] = "";
        static ImVec4 message_color(1.f, 1.f, 1.f, 1.f);

        auto configs = list_configs();

        std::vector<const char*> items;
        items.reserve(configs.size());
        for (auto& n : configs)
            items.push_back(n.c_str());

        if (selected >= static_cast<int>(items.size()))
            selected = items.empty() ? 0 : static_cast<int>(items.size()) - 1;

        FlatInputText("name", name_buf, sizeof(name_buf), "config name...", accent);

        const float avail = GetContentRegionAvail().x - section_pad;
        const float btn_gap = 8.f;
        const float btn_w = (avail - btn_gap * 2.f) / 3.f;

        const bool do_save = FlatButtonEx("save", btn_w, accent, true);
        SameLine(0.f, btn_gap);
        const bool do_load = FlatButtonEx("load", btn_w, accent, false);
        SameLine(0.f, btn_gap);
        const bool do_delete = FlatButtonEx("delete", btn_w, accent, false);

        if (!items.empty())
            FlatCombo("saved", &selected, items.data(), static_cast<int>(items.size()), accent);
        else
            TextColored(ImVec4(0.5f, 0.51f, 0.56f, 1.f), "no configs saved");

        const auto flash = [&](bool ok, const char* text)
            {
                message_color = ok ? ImVec4(0.45f, 0.85f, 0.55f, 1.f) : ImVec4(0.9f, 0.35f, 0.35f, 1.f);
                snprintf(message, sizeof(message), "%s", text);
                message_timer = 2.f;
            };

        if (do_save)
        {
            std::string name = name_buf;

            if (name.empty() && !items.empty())
                name = items[selected];

            if (!name.empty() && save_config(name))
                flash(true, "saved");
            else
                flash(false, "save failed");
        }

        if (do_load && !items.empty())
        {
            if (load_config(items[selected]))
            {
                snprintf(name_buf, sizeof(name_buf), "%s", items[selected]);
                flash(true, "loaded");
            }
            else
            {
                flash(false, "load failed");
            }
        }

        if (do_delete && !items.empty())
        {
            if (delete_config(items[selected]))
            {
                selected = 0;
                flash(true, "deleted");
            }
            else
            {
                flash(false, "delete failed");
            }
        }

        if (message_timer > 0.f)
        {
            message_timer -= GetIO().DeltaTime;
            TextColored(message_color, "%s", message);
        }

        TextColored(ImVec4(0.5f, 0.51f, 0.56f, 1.f), "active: %s", active_config().empty() ? "none" : active_config().c_str());
    }
    EndSection();
}

void c_main_menu::draw()
{
    using namespace ImGui;
    static int current_tab = 0;
    SetNextWindowSize(ImVec2(500.f, 400.f), ImGuiCond_Always);

    ImVec4 accent = g_vars->gui.accent_color.value;
    ImVec4 accent_hovered = ImVec4(accent.x * 1.1f, accent.y * 1.1f, accent.z * 1.1f, accent.w);
    ImVec4 accent_active = ImVec4(accent.x * 0.9f, accent.y * 0.9f, accent.z * 0.9f, accent.w);

    PushStyleColor(ImGuiCol_FrameBg, ImVec4(accent.x, accent.y, accent.z, 0.15f));
    PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(accent.x, accent.y, accent.z, 0.40f));
    PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(accent.x, accent.y, accent.z, 0.67f));
    PushStyleColor(ImGuiCol_TitleBgActive, accent);
    PushStyleColor(ImGuiCol_CheckMark, accent);
    PushStyleColor(ImGuiCol_SliderGrab, accent_active);
    PushStyleColor(ImGuiCol_SliderGrabActive, accent);
    PushStyleColor(ImGuiCol_Button, ImVec4(accent.x, accent.y, accent.z, 0.40f));
    PushStyleColor(ImGuiCol_ButtonHovered, accent_hovered);
    PushStyleColor(ImGuiCol_ButtonActive, accent_active);
    PushStyleColor(ImGuiCol_Header, ImVec4(accent.x, accent.y, accent.z, 0.45f));
    PushStyleColor(ImGuiCol_HeaderHovered, accent_hovered);
    PushStyleColor(ImGuiCol_HeaderActive, accent_active);
    PushStyleColor(ImGuiCol_Tab, ImVec4(accent.x, accent.y, accent.z, 0.25f));
    PushStyleColor(ImGuiCol_TabHovered, accent_hovered);
    PushStyleColor(ImGuiCol_TabActive, accent);
    PushStyleColor(ImGuiCol_TabUnfocused, ImVec4(accent.x, accent.y, accent.z, 0.15f));
    PushStyleColor(ImGuiCol_TabUnfocusedActive, ImVec4(accent.x, accent.y, accent.z, 0.40f));
    PushStyleColor(ImGuiCol_NavHighlight, accent);
    PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.065f, 0.067f, 0.082f, 1.f));

    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
    PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
    PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
    PushStyleVar(ImGuiStyleVar_ScrollbarSize, 6.f);

    Begin("zephyr", nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar);
    {
        ImDrawList* dl = GetWindowDrawList();
        const ImVec2 wp = GetWindowPos();
        const ImVec2 ws = GetWindowSize();
        const float scale = ws.x / 760.f; // scales it down, so it looks better
        const float header_h = 40.f * scale;
        const float edge_pad = 14.f * scale;
        const float tab_gap = 2.f * scale;

        const float header_y = wp.y;

        dl->AddRectFilled(ImVec2(wp.x, header_y), ImVec2(wp.x + ws.x, header_y + header_h), IM_COL32(255, 255, 255, 6));
        dl->AddLine(ImVec2(wp.x, header_y + header_h), ImVec2(wp.x + ws.x, header_y + header_h), IM_COL32(255, 255, 255, 18));

        const char* title = "zephyr";
        const char* version = " v1.0";
        const ImVec2 title_size = CalcTextSize(title);
        const ImVec2 version_size = CalcTextSize(version);
        const ImVec2 title_pos(wp.x + edge_pad, header_y + (header_h - title_size.y) * 0.5f);

        dl->AddText(title_pos, IM_COL32(235, 236, 242, 255), title);
        dl->AddText(ImVec2(title_pos.x + title_size.x, title_pos.y), ColorConvertFloat4ToU32(ImVec4(accent.x, accent.y, accent.z, 1.f)), version);

        struct tab_info_t { const char* label; const char* icon; };
        const tab_info_t tabs[] = {
            { "aimbot", ICON_LC_USER_ROUND },
            { "esp", ICON_LC_EYE },
            { "misc", ICON_LC_SLIDERS_HORIZONTAL },
            { "settings", ICON_LC_SETTINGS },
        };
        constexpr int tab_count = IM_ARRAYSIZE(tabs);

        float total_tabs_w = 0.f;
        ImVec2 tab_sizes[tab_count];
        for (int i = 0; i < tab_count; ++i)
        {
            tab_sizes[i] = CalcTabSize(tabs[i].label, tabs[i].icon, true, header_h * 0.7f);
            total_tabs_w += tab_sizes[i].x + (i > 0 ? tab_gap : 0.f);
        }

        float current_tab_x = wp.x + ws.x - edge_pad - total_tabs_w;
        const float tabs_y = header_y + (header_h - (header_h * 0.7f)) * 0.5f;

        for (int i = 0; i < tab_count; ++i)
        {
            if (TabButton(tabs[i].label, tabs[i].label, tabs[i].icon, current_tab == i,
                ImVec2(current_tab_x, tabs_y), tab_sizes[i], true, accent, false))
            {
                current_tab = i;
            }
            current_tab_x += tab_sizes[i].x + tab_gap;
        }

        const float content_margin = 16.f * scale;
        const float scrollbar_w = GetStyle().ScrollbarSize;

        const float right_gap = (content_margin - scrollbar_w) * 0.5f;
        const float content_w = ws.x - content_margin - right_gap + 1.f;

        SetCursorScreenPos(ImVec2(wp.x + content_margin, header_y + header_h + content_margin));

        const float col_w = (ws.x - content_margin * 2.f - 16.f) * 0.5f;
        const float col_h = ws.y - header_h - content_margin * 2.f;

        BeginChild("tab_content", ImVec2(content_w, col_h), ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground);
        {
            switch (current_tab)
            {
            case 0: draw_aimbot_tab(accent, col_w, col_h, 16.f); break;
            case 1: draw_esp_tab(accent, col_w, col_h, 16.f); break;
            case 2: draw_misc_tab(accent, col_w, col_h, 16.f); break;
            case 3: draw_settings_tab(accent, col_w, col_h, 16.f); break;
            }
        }
        EndChild();

        if ((IsAnyItemHovered() || IsWindowHovered()) && IsMouseClicked(ImGuiMouseButton_Left))
            g_tf2.surface->play_sound("ui/buttonclick.wav");
    }
    End();

    PopStyleVar(4);
    PopStyleColor(20);
}