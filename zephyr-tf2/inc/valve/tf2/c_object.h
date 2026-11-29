#pragma once

#include "c_entity.h"

class c_sentry : public c_entity {
public:
    netvar(ammo_shells, int, "DT_ObjectSentrygun", "m_iAmmoShells");
    netvar(ammo_rockets, int, "DT_ObjectSentrygun", "m_iAmmoRockets");
    netvar(state, int, "DT_ObjectSentrygun", "m_iState");
    netvar(is_controlled_by_player, c_base_handle, "DT_ObjectSentrygun", "m_bPlayerControlled");
    netvar(shield_level, int, "DT_ObjectSentrygun", "m_nShieldLevel");
    netvar(is_shielded, bool, "DT_ObjectSentrygun", "m_bShielded");
    netvar(enemy, c_base_handle, "DT_ObjectSentrygun", "m_hEnemy");
    netvar(autoaim_target, c_base_handle, "DT_ObjectSentrygun", "m_hAutoAimTarget");
    netvar(kills, int, "DT_ObjectSentrygun", "m_iKills");
    netvar(assists, int, "DT_ObjectSentrygun", "m_iAssists");
    netvar(health, int, "DT_ObjectSentrygun", "m_iHealth");

    int max_ammo_shells() {
        if ((upgrade_level() == 1) || is_mini_building())
            return SENTRYGUN_MAX_SHELLS_1;
        else
            return SENTRYGUN_MAX_SHELLS_3; // both 2 and 3 are 200
    }

    void get_ammo_count(int& shells, int& max_shells, int& rockets, int& max_rockets) {
        const bool is_mini = is_mini_building();

        shells = ammo_shells();
        max_shells = max_ammo_shells();
        rockets = is_mini ? 0 : ammo_rockets();
        max_rockets = (is_mini || (upgrade_level() < 3)) ? 0 : SENTRYGUN_MAX_ROCKETS;
    }
};

class c_dispenser : public c_entity {
public:
    netvar(health, int, "DT_ObjectDispenser", "m_iHealth");
    netvar(state, int, "DT_ObjectDispenser", "m_iState");
    netvar(ammo_metal, int, "DT_ObjectDispenser", "m_iAmmoMetal");

    int max_metal() { return DISPENSER_MAX_METAL_AMMO; }
};

class c_teleporter : public c_entity {
public:
    netvar(health, int, "DT_ObjectTeleporter", "m_iHealth");
    netvar(state, int, "DT_ObjectTeleporter", "m_iState");
    netvar(recharge, float, "DT_ObjectTeleporter", "m_flRechargeTime");
    netvar(cur_charge, float, "DT_ObjectTeleporter", "m_flCurrentRechargeDuration");
    netvar(used, int, "DT_ObjectTeleporter", "m_iTimesUsed");
    netvar(exit_yaw, float, "DT_ObjectTeleporter", "m_flYawToExit");
    netvar(match, bool, "DT_ObjectTeleporter", "m_bMatchBuilding");
};