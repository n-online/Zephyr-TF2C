#include "entities.h"

void c_entities::get_local()
{
    local_player = nullptr;
    local_weapon = nullptr;

    auto local = g_tf2.entity_list->get_client_entity(g_tf2.engine_client->get_local_player());
    if (!local) return;

    local_player = local->as<c_entity>();

    const c_base_handle weapon_handle = local_player->m_active_weapon();
    // yuck
    if (weapon_handle == 0xFFFFFFFF) return;

    auto weapon = g_tf2.entity_list->get_client_entity(weapon_handle & 0xFFF);
    if (!weapon) return;

    local_weapon = weapon->as<c_weapon>();
}

// todo: recode
void c_entities::update()
{
    entities.clear();
    groups.clear();

    for (int i = 0; i < g_tf2.entity_list->get_highest_ent_index(); i++)
    {
        auto* entity = g_tf2.entity_list->get_client_entity(i);

        if (!entity)
            continue;

        auto* tf_entity = entity->as<c_entity>();

        if (!tf_entity)
            continue;

        entities.push_back(tf_entity);

        switch (tf_entity->get_client_class()->get_class())
        {
        case e_class_ids::CTFPlayer:
            groups[e_ent_group::players].push_back(tf_entity);
            break;

        case e_class_ids::CObjectSentrygun:
            groups[e_ent_group::sentries].push_back(tf_entity);
            groups[e_ent_group::buildings].push_back(tf_entity);
            break;

        case e_class_ids::CObjectDispenser:
            groups[e_ent_group::dispensers].push_back(tf_entity);
            groups[e_ent_group::buildings].push_back(tf_entity);
            break;

        case e_class_ids::CObjectTeleporter:
            groups[e_ent_group::teleporters].push_back(tf_entity);
            groups[e_ent_group::buildings].push_back(tf_entity);
            break;

        case e_class_ids::CTFGrenadePipebombProjectile:
        {
            auto thrower = tf_entity->as<c_grenade>()->m_thrower();

            // bleh
            auto* owner = g_tf2.entity_list->get_client_entity_from_handle(thrower);

            if (owner == g_entities->local_player)
                groups[e_ent_group::local_sticky].push_back(tf_entity);
            else
                groups[e_ent_group::enemy_sticky].push_back(tf_entity);

            break;
        }

        default:
            break;
        }
    }

    get_local();
}