#include "esp.h"

#include "../glow/glow.h"

namespace
{
    ImColor team_color(c_entity* entity)
    {
        if (auto color = f::glow.get_team_color(entity->m_team_num()))
            return ImColor(*color);

        return ImColor(255, 255, 255);
    }
}

void c_esp::render()
{
    if (!g_tf2.engine_client->is_in_game() || !g_tf2.engine_client->is_connected() || g_tf2.engine_vgui->is_game_ui_visible())
        return;

    render_players();
    render_buildings();
    render_world();
}

void c_esp::render_players()
{
    for (auto* entity : g_entities->get_group(e_ent_group::players))
    {
        if (!entity)
            continue;

        if (entity == g_entities->local_player || entity->is_dead() || entity->is_dormant())
            continue;

        if (entity->m_team_num() == g_entities->local_player->m_team_num() && g_vars->esp.players.team_check)
            continue;

        vec2 pos;
        vec2 size;

        if (!g_tf2.calc_bbox(entity, pos, size))
            continue;

        // a lil retarded but we ball
        const int box_x = static_cast<int>(std::round(pos.x));
        const int box_y = static_cast<int>(std::round(pos.y));
        const int box_w = static_cast<int>(std::round(size.x));
        const int box_h = static_cast<int>(std::round(size.y));

        if (g_vars->esp.players.box)
            g_draw->box(box_x, box_y, box_w, box_h, true, team_color(entity));

        player_info_t info;
        if (g_tf2.engine_client->get_player_info(entity->entidx(), &info) && g_vars->esp.players.name)
            g_draw->string(fonts::FONT_INTER_ESP, pos.x + size.x / 2, pos.y - 18.0f, true, e_text_align::TEXT_CENTER, ImColor(255, 255, 255), info.name);

        if (g_vars->esp.players.healthbar)
        {
            const int health_value = entity->health();
            const int max_health = entity->max_health();
            const float health = std::clamp(static_cast<float>(health_value) / static_cast<float>(max_health), 0.0f, 1.0f);
            const auto color = g_tf2.health_color(health_value, max_health);

            constexpr int bar_width = 2;
            constexpr int bar_gap = 4;

            const int bar_x = box_x - bar_width - bar_gap;
            const int bar_y = box_y - 1;
            const int bar_height = box_h;
            const int filled_height = static_cast<int>(std::round(bar_height * health));
            const int health_y = bar_y + bar_height - filled_height;

            g_draw->filled_box(bar_x - 1, bar_y - 1, bar_width + 2, bar_height + 2, ImColor(0, 0, 0, 255));
            g_draw->filled_box(bar_x, bar_y, bar_width, bar_height, ImColor(0, 0, 0, 100));
            if (filled_height > 0)
                g_draw->filled_box(bar_x, health_y, bar_width, filled_height, color);

            if (health_value < max_health)
                g_draw->string(fonts::FONT_INTER_ESP, bar_x - 3, health_y - 8, true, e_text_align::TEXT_RIGHT, ImColor(255, 255, 255), std::to_string(health_value));
        }

        vec3 distance = entity->m_origin() - g_entities->local_player->m_origin();
        float dist = glm::length(distance) / 41.f;
        std::string distance_text = std::format("[{}m]", static_cast<int>(dist));

        if (g_vars->esp.players.distance)
            g_draw->string(fonts::FONT_INTER_ESP, pos.x + size.x / 2, pos.y + size.y, true, e_text_align::TEXT_CENTER, ImColor(255, 255, 255), distance_text);
    }
}

void c_esp::render_buildings()
{
    for (auto* entity : g_entities->get_group(e_ent_group::buildings))
    {
        if (!entity || entity->is_dormant())
            continue;

        if (entity->m_team_num() == g_entities->local_player->m_team_num() && g_vars->esp.buildings.team_check)
            continue;

        vec2 pos;
        vec2 size;

        if (!g_tf2.calc_bbox(entity, pos, size))
            continue;

        int health_value = 0;
        int max_health = 0;
        std::string name_text;

        switch (entity->get_class_id())
        {
        case e_class_ids::CObjectSentrygun:
        {
            auto* sentry = entity->as<c_sentry>();
            health_value = sentry->health();
            name_text = "Sentry";

            if (sentry->is_mini_building())
                max_health = SENTRYGUN_MAX_HEALTH_MINI;
            else if (sentry->upgrade_level() == 1)
                max_health = SENTRYGUN_MAX_HEALTH_1;
            else if (sentry->upgrade_level() == 2)
                max_health = SENTRYGUN_MAX_HEALTH_2;
            else
                max_health = SENTRYGUN_MAX_HEALTH_3;
            break;
        }
        case e_class_ids::CObjectDispenser:
        {
            auto* dispenser = entity->as<c_dispenser>();
            health_value = dispenser->health();
            name_text = "Dispenser";

            if (dispenser->upgrade_level() == 1)
                max_health = DISPENSER_MAX_HEALTH_1;
            else if (dispenser->upgrade_level() == 2)
                max_health = DISPENSER_MAX_HEALTH_2;
            else
                max_health = DISPENSER_MAX_HEALTH_3;
            break;
        }
        case e_class_ids::CObjectTeleporter:
        {
            auto* teleporter = entity->as<c_teleporter>();
            health_value = teleporter->health();
            name_text = "Teleporter";

            if (teleporter->upgrade_level() == 1)
                max_health = TELEPORTER_MAX_HEALTH_1;
            else if (teleporter->upgrade_level() == 2)
                max_health = TELEPORTER_MAX_HEALTH_2;
            else
                max_health = TELEPORTER_MAX_HEALTH_3;
            break;
        }
        default:
            continue;
        }

        // also fixes it drawing on engi buildings that are still in the toolbox thing
        if (health_value == 0)
            continue;

        const int box_x = static_cast<int>(std::round(pos.x));
        const int box_y = static_cast<int>(std::round(pos.y));
        const int box_w = static_cast<int>(std::round(size.x));
        const int box_h = static_cast<int>(std::round(size.y));

        if (g_vars->esp.buildings.box)
            g_draw->box(box_x, box_y, box_w, box_h, true, team_color(entity));

        if (g_vars->esp.buildings.name)
            g_draw->string(fonts::FONT_INTER_ESP, pos.x + size.x / 2, pos.y - 18.0f, true, e_text_align::TEXT_CENTER, ImColor(255, 255, 255), name_text);

        if (g_vars->esp.buildings.healthbar && max_health > 0)
        {
            const float health = std::clamp(static_cast<float>(health_value) / static_cast<float>(max_health), 0.0f, 1.0f);
            const auto color = g_tf2.health_color(health_value, max_health);

            constexpr int bar_width = 2;
            constexpr int bar_gap = 4;

            const int bar_x = box_x - bar_width - bar_gap;
            const int bar_y = box_y - 1;
            const int bar_height = box_h;
            const int filled_height = static_cast<int>(std::round(bar_height * health));
            const int health_y = bar_y + bar_height - filled_height;

            g_draw->filled_box(bar_x - 1, bar_y - 1, bar_width + 2, bar_height + 2, ImColor(0, 0, 0, 255));
            g_draw->filled_box(bar_x, bar_y, bar_width, bar_height, ImColor(0, 0, 0, 100));
            if (filled_height > 0)
                g_draw->filled_box(bar_x, health_y, bar_width, filled_height, color);

            if (health_value < max_health)
                g_draw->string(fonts::FONT_INTER_ESP, bar_x - 3, health_y - 8, true, e_text_align::TEXT_RIGHT, ImColor(255, 255, 255), std::to_string(health_value));
        }

        if (g_vars->esp.buildings.distance)
        {
            vec3 distance = entity->m_origin() - g_entities->local_player->m_origin();
            float dist = glm::length(distance) / 41.f;
            std::string distance_text = std::format("[{}m]", static_cast<int>(dist));

            g_draw->string(fonts::FONT_INTER_ESP, pos.x + size.x / 2, pos.y + size.y, true, e_text_align::TEXT_CENTER, ImColor(255, 255, 255), distance_text);
        }
    }
}

void c_esp::render_world()
{
    // todo
}