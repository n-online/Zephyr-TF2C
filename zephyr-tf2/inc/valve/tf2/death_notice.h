#pragma once

#include "definitions.h"

class CHudTexture;

// https://github.com/ValveSoftware/source-sdk-2013/blob/master/src/game/client/tf/hud_basedeathnotice.cpp

//-----------------------------------------------------------------------------
// Player entries in a death notice
//-----------------------------------------------------------------------------
struct DeathNoticePlayer
{
	DeathNoticePlayer()
	{
		szName[0] = 0;
		iTeam = TEAM_UNASSIGNED;
	}

	char szName[MAX_PLAYER_NAME_LENGTH * 2];
	int iTeam;
};

//-----------------------------------------------------------------------------
// Contents of each entry in our list of death notices
//-----------------------------------------------------------------------------
struct DeathNoticeItem
{
	DeathNoticeItem()
	{
		iconDeath = nullptr;
		iconCritDeath = nullptr;
		iconPreKillerName = nullptr;
		iconPostKillerName = nullptr;
		iconPostVictimName = nullptr;

		bSelfInflicted = false;
		bLocalPlayerInvolved = false;
		bCrit = false;
		flCreationTime = 0.0f;

		iWeaponID = -1;
		iKillerID = -1;
		iVictimID = -1;
		iCount = 0;

		bSpecialScore = false;
		bPersistent = false;

		szIcon[0] = 0;
		wzInfoText[0] = 0;
		wzInfoTextEnd[0] = 0;
		wzPreKillerText[0] = 0;
	}

	DeathNoticePlayer Killer;
	DeathNoticePlayer Victim;

	char szIcon[32];

	wchar_t wzInfoText[32];
	wchar_t wzInfoTextEnd[32];
	wchar_t wzPreKillerText[32];

	CHudTexture* iconDeath;
	CHudTexture* iconCritDeath;

	CHudTexture* iconPreKillerName;
	CHudTexture* iconPostKillerName;
	CHudTexture* iconPostVictimName;

	bool bSelfInflicted;
	bool bLocalPlayerInvolved;
	bool bCrit;

	float flCreationTime;

	int iWeaponID;
	int iKillerID;
	int iVictimID;
	int iCount;

	bool bSpecialScore;
	bool bPersistent;
};