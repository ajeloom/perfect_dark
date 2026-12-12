#include "itemhandler.h"
#include <ultra64.h>
#include <stdio.h>
#include <stdint.h>
#include "bss.h"
#include "game/bondgun.h"
#include "game/cheats.h"
#include "game/chr.h"
#include "game/chraction.h"
#include "game/hudmsg.h"
#include "game/inv.h"
#include "game/lv.h"
#include "game/menu.h"
#include "game/objectives.h"
#include "game/pdmode.h"
#include "game/player.h"
#include "game/playermgr.h"
#include "game/propobj.h"
#include "game/title.h"
#include "lib/ailist.h"
#include "lib/main.h"
#include "lib/rng.h"
#include "lib/snd.h"
#include "lib/str.h"
#include "lib/vi.h"
#include "archipelago.h"
#include "aphudmsg.h"
#include "console.h"

#define AP_ITEM_AGENT_START 95
#define AP_ITEM_SPECIAL_AGENT_START 116
#define AP_ITEM_PERFECT_AGENT_START 137
#define AP_ITEM_CHALLENGE_START 158
#define AP_ITEM_PROGRESSIVE_WEAPON 188
#define AP_ITEM_CHEAT_START 189
#define AP_ITEM_CLASSIC_WEAPON_CHEAT_START 223
#define AP_ITEM_DATADYNE_MASTER_KEY 231
#define AP_ITEM_G5_BUILDING_MASTER_KEY 232
#define AP_ITEM_AREA_51_MASTER_KEY 233
#define AP_ITEM_AIR_FORCE_ONE_MASTER_KEY 234
#define AP_ITEM_CHEESE 235
#define AP_ITEM_VICTORY 240
#define AP_ITEM_CHARACTER_START 246

#define AP_ITEM_PROG_PISTOL 241
#define AP_ITEM_PROG_SMG 242
#define AP_ITEM_PROG_RIFLE 243
#define AP_ITEM_PROG_EXPLOSIVE 244
#define AP_ITEM_PROG_OTHER_WEAPON 245

#define AP_ITEM_AMMO_REFILL 261
#define AP_ITEM_SHIELD_REFILL 262
#define AP_ITEM_HEALTH_REFILL 263
#define AP_ITEM_BUDDY 264

#define AP_ITEM_DEFECTION 265
#define AP_ITEM_INVESTIGATION 266
#define AP_ITEM_EXTRACTION 267
#define AP_ITEM_VILLA 268
#define AP_ITEM_CHICAGO 269
#define AP_ITEM_G5 270
#define AP_ITEM_INFILTRATION 271
#define AP_ITEM_RESCUE 272
#define AP_ITEM_ESCAPE 273
#define AP_ITEM_AIRBASE 274
#define AP_ITEM_AFO 275
#define AP_ITEM_CRASHSITE 276
#define AP_ITEM_PELAGIC 277
#define AP_ITEM_DEEPSEA 278
#define AP_ITEM_DEFENSE 279
#define AP_ITEM_ATTACKSHIP 280
#define AP_ITEM_SKEDARRUINS 281
#define AP_ITEM_MBR 282
#define AP_ITEM_MAIANSOS 283
#define AP_ITEM_WAR 284
#define AP_ITEM_DUEL 285

#define AP_ITEM_DK_TRAP 300
#define AP_ITEM_SMALL_JO_TRAP 301
#define AP_ITEM_SMALL_CHARACTERS_TRAP 302
#define AP_ITEM_SLOW_MOTION_TRAP 303
#define AP_ITEM_ENEMY_ROCKETS_TRAP 304
#define AP_ITEM_PERFECT_DARKNESS_TRAP 305
#define AP_ITEM_FAST_ANIMATIONS_TRAP 306
#define AP_ITEM_SKEDAR_TRAP 307
#define AP_ITEM_NBOMB_TRAP 308
#define AP_ITEM_CLOAK_TRAP 309

#define AP_AGENT_OBJ_OFFSET 1
#define AP_SPECIAL_AGENT_OBJ_OFFSET 62
#define AP_PERFECT_AGENT_OBJ_OFFSET 144
#define AP_MISSION_OFFSET 247
#define AP_CHALLENGE_OFFSET 310
#define AP_FIRING_RANGE_OFFSET 340
#define AP_DEVICE_TRAINING_OFFSET 439
#define AP_HOLOTRAINING_OFFSET 449
#define AP_COMPLETE_CHEAT_OFFSET 456
#define AP_TIMED_CHEAT_OFFSET 473
#define AP_CLASSIC_WEAPON_CHEAT_OFFSET 490
#define AP_COLLECT_ALL_STARS_LOCATION 498
#define AP_MPFEATURE_OFFSET 499
#define AP_ALTERNATE_EXIT_OFFSET 579
#define AP_PICKUPSANITY_OFFSET 2000

extern int selectedFileSlot;
extern struct slotdata savedSlots[4];

u32 completedMissions[NUM_SOLOSTAGES][3];
u32 completedAgentObjectives[NUM_SOLOSTAGES][3];
u32 completedSpecialAgentObjectives[NUM_SOLOSTAGES][4];
u32 completedPerfectAgentObjectives[NUM_SOLOSTAGES][5];
u32 completedChallenges[30];
u32 completedTrainingMedals[33][3];

u32 unlockedMissions[NUM_SOLOSTAGES][3];
u32 unlockedChallenges[30];
u32 unlockedWeapons[94];
u32 unlockedCheats[42];
u32 unlockedCharacters[6];

extern int completionGoal;
extern int skedarRequirements;

int cheeseCount = 0;
extern int requiredCheese;

int missionStars = 0;
extern int requiredMissionStars;

int challengeStars = 0;
extern int requiredChallengeStars;

int progressiveWeapon = 0;
extern int weaponProgressionType;
extern int allowProgWeaponInChallenges;

int progressivePistol = 0;
int progressiveSMG = 0;
int progressiveRifle = 0;
int progressiveExplosive = 0;
int progressiveOtherWeapon = 0;

extern int hasAgent;
extern int hasSpecialAgent;
extern int hasPerfectAgent;
extern int missionsInItemPool;
extern int challengesInItemPool;
extern int hasChallenges;
extern int hasWeaponTraining;
extern int hasDeviceTraining;
extern int hasHolotraining;
extern int hasCompletionCheats;
extern int hasTimedCheats;
extern int hasWeaponCheats;

extern int hasNPCs;
extern int hasAlternateExits;
extern int hasPickupsanity;
extern int hasGlassanity;

extern bool showLocationName;

int dkModeTrap = 0;
int smallJoTrap = 0;
int smallCharactersTrap = 0;
int slowMotionTrap = 0;
int enemyRocketsTrap = 0;
int perfectDarknessTrap = 0;
int fastAnimationsTrap = 0;
int skedarTrap = 0;
int nbombTrap = 0;
int cloakTrap = 0;

extern s32 dkModeTrapTime;
extern s32 smallJoTrapTime;
extern s32 smallCharactersTrapTime;
extern s32 slowMotionTrapTime;
extern s32 enemyRocketsTrapTime;
extern s32 perfectDarknessTrapTime;
extern s32 fastAnimationsTrapTime;
extern s32 skedarTrapTime;
extern s32 nbombTrapTime;
extern s32 cloakTrapTime;

extern s8 trapSlots[9];

int ammoRefills = 0;
int shieldRefills = 0;
int healthRefills = 0;
int buddyCount = 0;

extern int randomBuddyWeapons;

bool hasVictory = false;

int progressiveWeaponNumbers[43] = {
    WEAPON_UNARMED,
    WEAPON_COMBATKNIFE,
    WEAPON_PSYCHOSISGUN,
    WEAPON_TRANQUILIZER,
    WEAPON_KL01313,
    WEAPON_CC13,
    WEAPON_LASER,
    WEAPON_CROSSBOW,
    WEAPON_SNIPERRIFLE,
    WEAPON_FALCON2,
    WEAPON_FALCON2_SILENCER,
    WEAPON_FALCON2_SCOPE,
    WEAPON_PP9I,
    WEAPON_MAGSEC4,
    WEAPON_DY357MAGNUM,
    WEAPON_SHOTGUN,
    WEAPON_KF7SPECIAL,
    WEAPON_DMC,
    WEAPON_ZZT,
    WEAPON_CMP150,
    WEAPON_DRAGON,
    WEAPON_REAPER,
    WEAPON_AR34,
    WEAPON_CYCLONE,
    WEAPON_LAPTOPGUN,
    WEAPON_TIMEDMINE,
    WEAPON_PROXIMITYMINE,
    WEAPON_GRENADE,
    WEAPON_SLAYER,
    WEAPON_REMOTEMINE,
    WEAPON_NBOMB,
    WEAPON_K7AVENGER,
    WEAPON_CALLISTO,
    WEAPON_AR53,
    WEAPON_ROCKETLAUNCHER,
    WEAPON_DEVASTATOR,
    WEAPON_SUPERDRAGON,
    WEAPON_MAULER,
    WEAPON_PHOENIX,
    WEAPON_RCP45,
    WEAPON_RCP120,
    WEAPON_DY357LX,
    WEAPON_FARSIGHT,
};

// Orders weapons based on their progression, with better on top
int progWeaponInvPosition[] = {
	0,      // WEAPON_NONE
	1,      // WEAPON_UNARMED
	35,     // WEAPON_FALCON2
	34,     // WEAPON_FALCON2_SILENCER
	33,     // WEAPON_FALCON2_SCOPE
	31,     // WEAPON_MAGSEC4
	7,      // WEAPON_MAULER
	6,      // WEAPON_PHOENIX
	30,     // WEAPON_DY357MAGNUM
	3,      // WEAPON_DY357LX
	25,     // WEAPON_CMP150
	21,     // WEAPON_CYCLONE
	12,     // WEAPON_CALLISTO
	4,      // WEAPON_RCP120
	20,     // WEAPON_LAPTOPGUN
	24,     // WEAPON_DRAGON
	13,     // WEAPON_K7AVENGER
	22,     // WEAPON_AR34
	8,     // WEAPON_SUPERDRAGON
	29,     // WEAPON_SHOTGUN
	23,     // WEAPON_REAPER
	36,     // WEAPON_SNIPERRIFLE
	2,      // WEAPON_FARSIGHT
	9,      // WEAPON_DEVASTATOR
	10,      // WEAPON_ROCKETLAUNCHER
	16,     // WEAPON_SLAYER
	43,     // WEAPON_COMBATKNIFE
	37,      // WEAPON_CROSSBOW
	41,     // WEAPON_TRANQUILIZER
	38,     // WEAPON_LASER
	17,     // WEAPON_GRENADE
	14,     // WEAPON_NBOMB
	19,     // WEAPON_TIMEDMINE
	18,     // WEAPON_PROXIMITYMINE
	15,     // WEAPON_REMOTEMINE
	44,     // WEAPON_COMBATBOOST
	32,     // WEAPON_PP9I
	39,     // WEAPON_CC13
	40,     // WEAPON_KL01313
	28,     // WEAPON_KF7SPECIAL
	26,     // WEAPON_ZZT
	27,     // WEAPON_DMC
	11,     // WEAPON_AR53
	5,      // WEAPON_RCP45
	42,     // WEAPON_PSYCHOSISGUN
    100,    // WEAPON_NIGHTVISION
    101,    // WEAPON_EYESPY
    102,    // WEAPON_XRAYSCANNER
    103,    // WEAPON_IRSCANNER
    104,    // WEAPON_CLOAKINGDEVICE
    105,    // WEAPON_HORIZONSCANNER
    106,    // WEAPON_TESTER
	107,    // WEAPON_ROCKETLAUNCHER_34
	108,    // WEAPON_ECMMINE
	109,    // WEAPON_DATAUPLINK
	110,    // WEAPON_RTRACKER
	111,    // WEAPON_PRESIDENTSCANNER
	112,    // WEAPON_DOORDECODER
	113,    // WEAPON_AUTOSURGEON
	114,    // WEAPON_EXPLOSIVES
	115,    // WEAPON_SKEDARBOMB
    116,    // WEAPON_COMMSRIDER
    117,    // WEAPON_TRACERBUG
    118,    // WEAPON_TARGETAMPLIFIER
    119,    // WEAPON_DISGUISE40
    120,    // WEAPON_DISGUISE41
    121,    // WEAPON_FLIGHTPLANS
    122,    // WEAPON_RESEARCHTAPE
    123,    // WEAPON_BACKUPDISK
    124,    // WEAPON_KEYCARD45
    125,    // WEAPON_KEYCARD46
    126,    // WEAPON_KEYCARD47
    127,    // WEAPON_KEYCARD48
    128,    // WEAPON_KEYCARD49
    129,    // WEAPON_KEYCARD4A
    130,    // WEAPON_KEYCARD4B
    131,    // WEAPON_KEYCARD4C
    132,    // WEAPON_SUITCASE
    133,    // WEAPON_BRIEFCASE
    134,    // WEAPON_SHIELDTECHITEM
    135,    // WEAPON_NECKLACE
    136,    // WEAPON_HAMMER
    137,    // WEAPON_SCREWDRIVER
    138,    // WEAPON_ROCKET
    139,    // WEAPON_HOMINGROCKET
    140,    // WEAPON_GRENADEROUND
    141,    // WEAPON_BOLT
    142,    // WEAPON_BRIEFCASE2
    143,    // WEAPON_SKROCKET
    144,    // WEAPON_CHOPPERGUN
    145,    // WEAPON_WATCHLASER
    146,    // WEAPON_MPSHIELD
    147,    // WEAPON_DISABLED
    148,    // WEAPON_SUICIDEPILL
};

int progressivePistolNumbers[11] = {
    WEAPON_UNARMED,
    WEAPON_CC13,
    WEAPON_FALCON2,
    WEAPON_FALCON2_SILENCER,
    WEAPON_FALCON2_SCOPE,
    WEAPON_PP9I,
    WEAPON_MAGSEC4,
    WEAPON_DY357MAGNUM,
    WEAPON_MAULER,
    WEAPON_PHOENIX,
    WEAPON_DY357LX,
};

int progressiveSMGNumbers[10] = {
    WEAPON_UNARMED,
    WEAPON_KL01313,
    WEAPON_DMC,
    WEAPON_ZZT,
    WEAPON_CMP150,
    WEAPON_CYCLONE,
    WEAPON_LAPTOPGUN,
    WEAPON_CALLISTO,
    WEAPON_RCP45,
    WEAPON_RCP120,
};

int progressiveRifleNumbers[7] = {
    WEAPON_UNARMED,
    WEAPON_KF7SPECIAL,
    WEAPON_DRAGON,
    WEAPON_AR34,
    WEAPON_K7AVENGER,
    WEAPON_AR53,
    WEAPON_SUPERDRAGON,
};

int progressiveExplosiveNumbers[9] = {
    WEAPON_UNARMED,
    WEAPON_TIMEDMINE,
    WEAPON_PROXIMITYMINE,
    WEAPON_GRENADE,
    WEAPON_SLAYER,
    WEAPON_REMOTEMINE,
    WEAPON_NBOMB,
    WEAPON_ROCKETLAUNCHER,
    WEAPON_DEVASTATOR,
};

int progressiveOtherWeaponNumbers[10] = {
    WEAPON_UNARMED,
    WEAPON_COMBATKNIFE,
    WEAPON_PSYCHOSISGUN,
    WEAPON_TRANQUILIZER,   
    WEAPON_LASER,
    WEAPON_CROSSBOW,
    WEAPON_SNIPERRIFLE,
    WEAPON_SHOTGUN,
    WEAPON_REAPER,
    WEAPON_FARSIGHT,
};

void resetAP(int restartGame)
{
	s32 i;
	s32 j;

	for (i = 0; i < NUM_SOLOSTAGES; i++) {
		for (j = 0; j < 3; j++) {
			unlockedMissions[i][j] = 0;
			completedMissions[i][j] = 0;
			completedAgentObjectives[i][j] = 0;
		}

		for (j = 0; j < 4; j++) {
			completedSpecialAgentObjectives[i][j] = 0;
		}

		for (j = 0; j < 5; j++) {
			completedPerfectAgentObjectives[i][j] = 0;
		}
	}

	for (i = 0; i < ARRAYCOUNT(unlockedChallenges); i++) {
		unlockedChallenges[i] = 0;
		completedChallenges[i] = 0;
	}

	for (i = 0; i < ARRAYCOUNT(unlockedWeapons); i++) {
		unlockedWeapons[i] = 0;
	}

    unlockedWeapons[WEAPON_NONE] = 1;
    unlockedWeapons[WEAPON_UNARMED] = 1;
    unlockedWeapons[WEAPON_DISABLED] = 1;

    for (i = 0; i < ARRAYCOUNT(unlockedCheats); i++) {
		unlockedCheats[i] = 0;
	}

    for (i = 0; i < ARRAYCOUNT(unlockedCharacters); i++) {
		unlockedCharacters[i] = 0;
	}

    for (i = 0; i < ARRAYCOUNT(completedTrainingMedals); i++) {
        for (j = 0; j < 3; j++) {
            completedTrainingMedals[i][j] = 0;
        }
	}

    completionGoal = 0;
    skedarRequirements = 0;
    cheeseCount = 0;
    missionStars = 0;
    challengeStars = 0;

    hasNPCs = 0;
    hasPickupsanity = 0;
    hasGlassanity = 0;

    hasVictory = false;

    // Reset traps
    if (g_Vars.stagenum == STAGE_CITRAINING) {
        dkModeTrap = 0;
        smallJoTrap = 0;
        smallCharactersTrap = 0;
        slowMotionTrap = 0;
        enemyRocketsTrap = 0;
        perfectDarknessTrap = 0;
        fastAnimationsTrap = 0;
        skedarTrap = 0;
        nbombTrap = 0;
        cloakTrap = 0;

        dkModeTrapTime = 0;
        smallJoTrapTime = 0;
        smallCharactersTrapTime = 0;
        slowMotionTrapTime = 0;
        enemyRocketsTrapTime = 0;
        perfectDarknessTrapTime = 0;
        fastAnimationsTrapTime = 0;
        skedarTrapTime = 0;
        nbombTrapTime = 0;
        cloakTrapTime = 0;
    }

    // Reset trap slots
    for (s32 i = 0; i < ARRAYCOUNT(trapSlots); i++) {
		trapSlots[i] = -1;
	}

    if (restartGame) {
        titleSetNextStage(STAGE_CITRAINING);
        setNumPlayers(1);
        titleSetNextMode(TITLEMODE_SKIP);
        mainChangeToStage(STAGE_CITRAINING);
    }
}

void collectMissionItem(u8 missionIndex, u8 difficulty)
{
    uint64_t location = 3 * missionIndex + difficulty + AP_MISSION_OFFSET;
    InternalCollectAPItem(location);
}

void collectObjectiveItem(u8 missionIndex, u8 difficulty, u8 objIndex)
{
    int APOffset;
    int difficultyOffset;
    switch (difficulty) {
        case 0:
            APOffset = AP_AGENT_OBJ_OFFSET;
            difficultyOffset = 3;
            break;
        case 1:
            APOffset = AP_SPECIAL_AGENT_OBJ_OFFSET;
            difficultyOffset = 4;
            break;
        case 2:
            APOffset = AP_PERFECT_AGENT_OBJ_OFFSET;
            difficultyOffset = 5;
            break;
    }

    uint64_t location = difficultyOffset * missionIndex + objIndex + APOffset;
    InternalCollectAPItem(location);
    
}

void collectChallengeItem(u32 challengeIndex)
{
    uint64_t location = challengeIndex + AP_CHALLENGE_OFFSET;
	if (hasChallenges == 1) {
		InternalCollectAPItem(location);
	}
}

void collectFiringRangeItem(s32 weaponIndex, s32 difficulty)
{
    uint64_t location = 3 * (weaponIndex - 2) + difficulty + AP_FIRING_RANGE_OFFSET;
	if (hasWeaponTraining == 1) {
		InternalCollectAPItem(location);
	}
}

void collectDeviceTrainingItem(s32 deviceIndex)
{
    uint64_t location = deviceIndex + AP_DEVICE_TRAINING_OFFSET;
	if (hasDeviceTraining == 1) {
		InternalCollectAPItem(location);
	}
}

void collectHolotrainingItem(s32 holoIndex)
{
    uint64_t location = holoIndex + AP_HOLOTRAINING_OFFSET;
	if (hasHolotraining == 1) {
		InternalCollectAPItem(location);
	}
}

void collectCompleteCheatItem(u8 missionIndex)
{
    uint64_t location = missionIndex + AP_COMPLETE_CHEAT_OFFSET;
	if (hasCompletionCheats == 1) {
		InternalCollectAPItem(location);
	}
}

void collectTimedCheatItem(u8 missionIndex)
{
    uint64_t location = missionIndex + AP_TIMED_CHEAT_OFFSET;
	if (hasTimedCheats == 1) {
		InternalCollectAPItem(location);
	}
}

void collectClassicWeaponCheatItem(u8 weaponIndex)
{
    uint64_t location = (weaponIndex - WEAPON_PP9I) + AP_CLASSIC_WEAPON_CHEAT_OFFSET;
	if (hasWeaponCheats == 1) {
		InternalCollectAPItem(location);
	}
}

void collectMPFeatureItem(u32 mpFeature)
{
    uint64_t location = mpFeature + AP_MPFEATURE_OFFSET;
	if (hasChallenges == 1) {
		InternalCollectAPItem(location);
	}
}

void collectAlternateExitItem(u8 missionIndex, u8 difficulty, u8 exitNum)
{
    if (missionIndex == SOLOSTAGEINDEX_G5BUILDING) {
        missionIndex = 0;
    }
    else if (missionIndex == SOLOSTAGEINDEX_ESCAPE) {
        missionIndex = 1;
    }
    else if (missionIndex == SOLOSTAGEINDEX_AIRBASE) {
        missionIndex = 2;
    }

    uint64_t location = (missionIndex * 6) + (difficulty * 2) + AP_ALTERNATE_EXIT_OFFSET + exitNum;
	if (hasAlternateExits >= 1) {
		InternalCollectAPItem(location);
	}
}

void collectPickupItem(u8 missionIndex, u32 padnum)
{
    uint64_t location = getPickupLocation(missionIndex, padnum);

	if (hasPickupsanity == 1 && location != 0) {
		InternalCollectAPItem(location);
	}
}

void collectGlassItem(u32 padnum, u8 missionIndex)
{
    int location = getGlassLocation(padnum, missionIndex);
	if (hasGlassanity == 1) {
		InternalCollectAPItem(location);
	}
}

char* CheckString(const char* string)
{
    char *buffer;
    buffer = malloc(strlen(string) + 1);
    strcpy(buffer, string);

    for (s32 i = 0; i < strlen(string); i++) {
        if (string[i] > 127) {
            buffer[i] = 63;
        }
    }

    return buffer;
}

void printSentItemMessage(const char* itemname, const char* recipient, const char* location)
{
    char buffer[300] = "";

    itemname = CheckString(itemname);
    recipient = CheckString(recipient);
    location = CheckString(location);

    if (showLocationName) {
        sprintf(buffer, "Sent %s's %s (%s)\n", recipient, itemname, location);
    }
    else {
        sprintf(buffer, "Sent %s's %s\n", recipient, itemname);
    }

    apHudmsgCreate(buffer, HUDMSGTYPE_DEFAULT);
}

void initializeStartingItems()
{
    s32 i;

    if (!missionsInItemPool) {
        for (i = 0; i < 21; i++) {
            if (hasAgent) {
                unlockedMissions[i][0] = 1;
            }

            if (hasSpecialAgent) {
                unlockedMissions[i][1] = 1;
            }

            if (hasPerfectAgent) {
                unlockedMissions[i][2] = 1;
            }
        }
    }

    if (!challengesInItemPool) {
        for (i = 0; i < 30; i++) {
            unlockedChallenges[i] = 1;   
        }
    }

    if (hasPickupsanity
            && !hasAgent
            && !hasSpecialAgent
            && !hasPerfectAgent) {
        for (i = 0; i < 21; i++) {
            unlockedMissions[i][0] = 1;
            unlockedMissions[i][1] = 1;
            unlockedMissions[i][2] = 1;
        }
    }
}

void handleItem(int itemID, const char* itemname, const char* sender, const char* location, int itemIndex)
{
    char buffer[300] = "";

    if (itemIndex > savedSlots[selectedFileSlot].lastReceivedItemIndex) {
        itemname = CheckString(itemname);
        sender = CheckString(sender);
        location = CheckString(location);

        if (showLocationName) {
            sprintf(buffer, "%s found your %s (%s)\n", sender, itemname, location);
        }
        else {
            sprintf(buffer, "%s found your %s\n", sender, itemname);
        }
        
        if (strcmp(sender, "You") == 0) {
            sprintf(buffer, "Found %s\n", itemname);
        } 
        else {
            sprintf(buffer, "Received %s\n", itemname);
        }

        apHudmsgCreate(buffer, HUDMSGTYPE_DEFAULT);

        savedSlots[selectedFileSlot].lastReceivedItemIndex = itemIndex;

        // Only set traps given while playing
        if (itemID == AP_ITEM_DK_TRAP) {
            giveTrap(&dkModeTrap, &dkModeTrapTime, TICKS(1800), TRAP_DKMODE);
            return;
        }

        if (itemID == AP_ITEM_SMALL_JO_TRAP) {
            giveTrap(&smallJoTrap, &smallJoTrapTime, TICKS(1800), TRAP_SMALLJO);
            return;
        }

        if (itemID == AP_ITEM_SMALL_CHARACTERS_TRAP) {
            giveTrap(&smallCharactersTrap, &smallCharactersTrapTime, TICKS(1800), TRAP_SMALLCHARACTERS);
            return;
        }

        if (itemID == AP_ITEM_SLOW_MOTION_TRAP) {
            giveTrap(&slowMotionTrap, &slowMotionTrapTime, TICKS(1800), TRAP_SLOMO);
            return;
        }

        if (itemID == AP_ITEM_ENEMY_ROCKETS_TRAP) {
            giveTrap(&enemyRocketsTrap, &enemyRocketsTrapTime, TICKS(1800), TRAP_ENEMYROCKETS);
            return;
        }

        if (itemID == AP_ITEM_PERFECT_DARKNESS_TRAP) {
            giveTrap(&perfectDarknessTrap, &perfectDarknessTrapTime, TICKS(900), TRAP_PERFECTDARKNESS);
            return;
        }

        if (itemID == AP_ITEM_FAST_ANIMATIONS_TRAP) {
            giveTrap(&fastAnimationsTrap, &fastAnimationsTrapTime, TICKS(1800), TRAP_FASTANIMATIONS);
            return;
        }

        if (itemID == AP_ITEM_SKEDAR_TRAP) {
            giveTrap(&skedarTrap, &skedarTrapTime, TICKS(1800), TRAP_SKEDAR);    
            return;
        }

        if (itemID == AP_ITEM_NBOMB_TRAP) {
            giveTrap(&nbombTrap, &nbombTrapTime, TICKS(0), TRAP_NBOMB);    
            return;
        }

        if (itemID == AP_ITEM_CLOAK_TRAP) {
            giveTrap(&cloakTrap, &cloakTrapTime, TICKS(1800), TRAP_CLOAK); 
            return;
        }

        // Filler
        if (itemID == AP_ITEM_AMMO_REFILL) {
            ammoRefills++;

            if (g_Vars.stagenum != STAGE_CITRAINING) {
                ammoRefills--;

                if (!g_Vars.in_cutscene && !hasVictory) {
                    sndStart(var80095200, SFX_PICKUP_AMMO, NULL, -1, -1, -1, -1, -1);
                }

                bgunGiveAmmoForProgressiveWeapons();
            }
            return;
        }

        if (itemID == AP_ITEM_SHIELD_REFILL) {
            shieldRefills++;

            if (g_Vars.stagenum != STAGE_CITRAINING
                    && playerGetShieldFrac() < 1) {
                shieldRefills--;

                if (!g_Vars.in_cutscene && !hasVictory) {
                    sndStart(var80095200, SFX_PICKUP_SHIELD, NULL, -1, -1, -1, -1, -1);
                }

                for (s32 i = 0; i < PLAYERCOUNT(); i++) {
                    setCurrentPlayerNum(i);

                    chrSetShield(g_Vars.currentplayer->prop->chr, 8);
                }
            }

            return;
        }

        if (itemID == AP_ITEM_HEALTH_REFILL) {
            healthRefills++;

            if (g_Vars.stagenum != STAGE_CITRAINING) {
                healthRefills--;

                for (s32 i = 0; i < PLAYERCOUNT(); i++) {
                    setCurrentPlayerNum(i);

                    playerDisplayHealth();
                    g_Vars.currentplayer->bondhealth = 1;
                }
            }

            return;
        }

        if (itemID == AP_ITEM_BUDDY 
                && g_Vars.stagenum != STAGE_CITRAINING
                && !g_Vars.normmplayerisrunning
                && !hasVictory) {
            spawnBuddy();
            return;
        }
    }

    if (itemID == AP_ITEM_CHEESE) {
        if (completionGoal == 1) {
            cheeseCount += 1;
            if (cheeseCount >= requiredCheese 
                    && g_Vars.stagenum == STAGE_CITRAINING 
                    && !hasVictory) {
                hasVictory = true;
                g_MissionConfig.stagenum = STAGE_CREDITS;
                titleSetNextStage(g_MissionConfig.stagenum);
                lvSetDifficulty(g_MissionConfig.difficulty);
                titleSetNextMode(TITLEMODE_SKIP);
                mainChangeToStage(g_MissionConfig.stagenum);
                viBlack(true);
            }
        }
        return;
    }

    // Character
    if (itemID >= AP_ITEM_CHARACTER_START) {
        unlockedCharacters[itemID - AP_ITEM_CHARACTER_START] = 1;
        return;
    }

    // Progressive Weapon
    if ((weaponProgressionType == WEAPONPROG_ALLGUNS || weaponProgressionType == WEAPONPROG_ONEGUN) 
            && itemID == AP_ITEM_PROGRESSIVE_WEAPON) {
        if (progressiveWeapon < ARRAYCOUNT(progressiveWeaponNumbers) - 1) {
            progressiveWeapon += 1;
        }

        unlockedWeapons[progressiveWeaponNumbers[progressiveWeapon]] = 1;

        for (s32 i = 0; i < PLAYERCOUNT(); i++) {
			setCurrentPlayerNum(i);

            if (g_Vars.stagenum != STAGE_CITRAINING && !g_Vars.normmplayerisrunning) {
                // Co-operative
                if (weaponProgressionType == WEAPONPROG_ALLGUNS) {
                    invGiveSingleWeapon(progressiveWeaponNumbers[progressiveWeapon]);
                    
                    if (g_Vars.currentplayer->gunctrl.weaponnum != WEAPON_UNARMED) {
                        bgunEquipWeapon2(HAND_RIGHT, progressiveWeaponNumbers[progressiveWeapon]);
                    }
                }
                else if (weaponProgressionType == WEAPONPROG_ONEGUN) {
                    invRemoveLockedWeapons();

                    invGetProgressiveWeapons();

                    // Swap weapons if it is not in your inventory or still holding previous progressive weapon
                    if (g_Vars.currentplayer->gunctrl.weaponnum == progressiveWeaponNumbers[progressiveWeapon - 1]
                            || !invHasSingleWeaponExcAllGuns(g_Vars.currentplayer->gunctrl.weaponnum)) {
                        bgunEquipWeapon2(HAND_RIGHT, progressiveWeaponNumbers[progressiveWeapon]);
                    }
                }
            }
            else if (g_Vars.stagenum != STAGE_CITRAINING
                        && g_Vars.normmplayerisrunning 
                        && allowProgWeaponInChallenges == 1) {
                // Allow Progressive Weapons in Challenges
                if (weaponProgressionType == WEAPONPROG_ALLGUNS) {
                    invGiveSingleWeapon(progressiveWeaponNumbers[progressiveWeapon]);
                    
                    if (g_Vars.currentplayer->gunctrl.weaponnum != WEAPON_UNARMED) {
                        bgunEquipWeapon2(HAND_RIGHT, progressiveWeaponNumbers[progressiveWeapon]);
                    }
                }
                else if (weaponProgressionType == WEAPONPROG_ONEGUN) {
                    invRemoveLockedWeapons();

                    invGetProgressiveWeapons();

                    // Swap weapons if it is not in your inventory or still holding previous progressive weapon
                    if (g_Vars.currentplayer->gunctrl.weaponnum == progressiveWeaponNumbers[progressiveWeapon - 1]
                            || !invHasSingleWeaponExcAllGuns(g_Vars.currentplayer->gunctrl.weaponnum)) {
                        bgunEquipWeapon2(HAND_RIGHT, progressiveWeaponNumbers[progressiveWeapon]);
                    }
                }
            }
		}

        return;
    }

    // Master Keys
    if (itemID == AP_ITEM_DATADYNE_MASTER_KEY) {
        unlockedWeapons[WEAPON_NECKLACE] = 1;
        unlockedWeapons[WEAPON_KEYCARD4C] = 1;
        return;
    }
    else if (itemID == AP_ITEM_G5_BUILDING_MASTER_KEY) {
        unlockedWeapons[WEAPON_KEYCARD45] = 1;
        unlockedWeapons[WEAPON_KEYCARD46] = 1;
        return;
    }
    else if (itemID == AP_ITEM_AREA_51_MASTER_KEY) {
        unlockedWeapons[WEAPON_KEYCARD4B] = 1;
        unlockedWeapons[WEAPON_KEYCARD47] = 1;
        unlockedWeapons[WEAPON_KEYCARD48] = 1;
        return;
    }
    else if (itemID == AP_ITEM_AIR_FORCE_ONE_MASTER_KEY) {
        unlockedWeapons[WEAPON_KEYCARD49] = 1;
        unlockedWeapons[WEAPON_HAMMER] = 1;
        unlockedWeapons[WEAPON_SCREWDRIVER] = 1;
        return;
    }

    // Give mission on every difficulty set
    if (itemID >= AP_ITEM_DEFECTION) {
        u8 missionIndex = itemID - AP_ITEM_DEFECTION;

        if (hasAgent) {
            unlockedMissions[missionIndex][0] = 1;
        }

        if (hasSpecialAgent) {
            unlockedMissions[missionIndex][1] = 1;
        }

        if (hasPerfectAgent) {
            unlockedMissions[missionIndex][2] = 1;
        }

        // Give Skedar Ruins on all difficulties if no difficulty is set
        if (itemID == AP_ITEM_SKEDARRUINS
                && !hasAgent
                && !hasSpecialAgent
                && !hasPerfectAgent) {
            unlockedMissions[missionIndex][0] = 1;
            unlockedMissions[missionIndex][1] = 1;
            unlockedMissions[missionIndex][2] = 1;
        }

        return;
    }

    // Victory
    if (itemID == AP_ITEM_VICTORY) {
        ReachedGoal();
        hasVictory = true;
        return;
    }

    // Progressive Weapon Type
    if (weaponProgressionType == WEAPONPROG_TYPES && itemID >= AP_ITEM_PROG_PISTOL) {
        if (itemID == AP_ITEM_PROG_PISTOL) {
            if (progressivePistol < ARRAYCOUNT(progressivePistolNumbers) - 1) {
                progressivePistol += 1;
            }
            unlockedWeapons[progressivePistolNumbers[progressivePistol]] = 1;
            GetNextProgressiveWeapon(progressivePistolNumbers, progressivePistol);
        }
        else if (itemID == AP_ITEM_PROG_SMG) {
            if (progressiveSMG < ARRAYCOUNT(progressiveSMGNumbers) - 1) {
                progressiveSMG += 1;
            }
            unlockedWeapons[progressiveSMGNumbers[progressiveSMG]] = 1;
            GetNextProgressiveWeapon(progressiveSMGNumbers, progressiveSMG);
        }
        else if (itemID == AP_ITEM_PROG_RIFLE) {
            if (progressiveRifle < ARRAYCOUNT(progressiveRifleNumbers) - 1) {
                progressiveRifle += 1;
            }
            unlockedWeapons[progressiveRifleNumbers[progressiveRifle]] = 1;
            GetNextProgressiveWeapon(progressiveRifleNumbers, progressiveRifle);
        }
        else if (itemID == AP_ITEM_PROG_EXPLOSIVE) {
            if (progressiveExplosive < ARRAYCOUNT(progressiveExplosiveNumbers) - 1) {
                progressiveExplosive += 1;
            }
            unlockedWeapons[progressiveExplosiveNumbers[progressiveExplosive]] = 1;
            GetNextProgressiveWeapon(progressiveExplosiveNumbers, progressiveExplosive);
        }
        else if (itemID == AP_ITEM_PROG_OTHER_WEAPON) {
            if (progressiveOtherWeapon < ARRAYCOUNT(progressiveOtherWeaponNumbers) - 1) {
                progressiveOtherWeapon += 1;
            }
            unlockedWeapons[progressiveOtherWeaponNumbers[progressiveOtherWeapon]] = 1;
            GetNextProgressiveWeapon(progressiveOtherWeaponNumbers, progressiveOtherWeapon);
        }

        return;
    }    

    // Weapons, Missions, Challenges, Cheats
    if (itemID < AP_ITEM_AGENT_START) {
        u8 weaponnum = itemID - 1;
        unlockedWeapons[weaponnum] = 1;

        if (weaponnum == WEAPON_CROSSBOW) {
            unlockedWeapons[WEAPON_BOLT] = 1;
        }

        // Get starting weapons during the mission
        if (weaponProgressionType == WEAPONPROG_DISABLED && !g_Vars.normmplayerisrunning) {    
            switch (weaponnum) {
                case WEAPON_FALCON2:
                    if (g_Vars.stagenum == STAGE_INVESTIGATION
                            || g_Vars.stagenum == STAGE_INFILTRATION) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_FALCON2_SILENCER:
                    if (g_Vars.stagenum == STAGE_DEFECTION
                            || g_Vars.stagenum == STAGE_G5BUILDING
                            || g_Vars.stagenum == STAGE_RESCUE
                            || g_Vars.stagenum == STAGE_PELAGIC) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_FALCON2_SCOPE:
                    if (g_Vars.stagenum == STAGE_EXTRACTION
                            || g_Vars.stagenum == STAGE_CHICAGO
                            || g_Vars.stagenum == STAGE_ESCAPE
                            || g_Vars.stagenum == STAGE_CRASHSITE
                            || g_Vars.stagenum == STAGE_DEEPSEA
                            || g_Vars.stagenum == STAGE_SKEDARRUINS
                            || g_Vars.stagenum == STAGE_DUEL) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_SNIPERRIFLE:
                    if (g_Vars.stagenum == STAGE_VILLA
                            && g_MissionConfig.difficulty <= DIFF_SA) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_LAPTOPGUN:
                    if ((g_Vars.stagenum == STAGE_VILLA
                                && g_MissionConfig.difficulty == DIFF_PA)
                            || (g_Vars.stagenum == STAGE_AIRFORCEONE
                                && g_MissionConfig.difficulty == DIFF_A)
                            || g_Vars.stagenum == STAGE_PELAGIC) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_REMOTEMINE:
                    if ((g_Vars.stagenum == STAGE_G5BUILDING
                                && g_MissionConfig.difficulty >= DIFF_SA)
                            || g_Vars.stagenum == STAGE_CRASHSITE) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_CROSSBOW:
                    if (g_Vars.stagenum == STAGE_AIRBASE) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_TIMEDMINE:
                    if (g_Vars.stagenum == STAGE_AIRFORCEONE
                            && g_MissionConfig.difficulty == DIFF_A) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_NBOMB:
                    if (g_Vars.stagenum == STAGE_PELAGIC) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_SHOTGUN:
                    if (g_Vars.stagenum == STAGE_DEEPSEA) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_AR34:
                case WEAPON_LASER:
                    if (g_Vars.stagenum == STAGE_DEFENSE) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_COMBATKNIFE:
                    if (g_Vars.stagenum == STAGE_ATTACKSHIP) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_CALLISTO:
                case WEAPON_DEVASTATOR:
                    if (g_Vars.stagenum == STAGE_SKEDARRUINS) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_MAULER:
                    if (g_Vars.stagenum == STAGE_MBR) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
                case WEAPON_PHOENIX:
                    if (g_Vars.stagenum == STAGE_MAIANSOS) {
                        invGiveSingleWeapon(weaponnum);
                    }
                    break;
            }
        }
        else if (weaponProgressionType == WEAPONPROG_VANILLA_ALLGUNS) {
            if (g_Vars.stagenum != STAGE_CITRAINING
                    && ((g_Vars.normmplayerisrunning 
                        && allowProgWeaponInChallenges == 1)
                    || !g_Vars.normmplayerisrunning)) {
                invGiveSingleWeapon(weaponnum);
            }
        }

        // Get starting mission items during the mission
        switch (weaponnum) {
            case WEAPON_ECMMINE:
                if (g_Vars.stagenum == STAGE_DEFECTION) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_DATAUPLINK:
                if (g_Vars.stagenum == STAGE_DEFECTION
                        || g_Vars.stagenum == STAGE_INVESTIGATION
                        || g_Vars.stagenum == STAGE_RESCUE
                        || g_Vars.stagenum == STAGE_DEFENSE) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_EYESPY:
                if (g_Vars.stagenum == STAGE_INVESTIGATION
                        || g_Vars.stagenum == STAGE_G5BUILDING
                        || g_Vars.stagenum == STAGE_AIRBASE
                        || g_Vars.stagenum == STAGE_MBR) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_NIGHTVISION:
                if (g_Vars.stagenum == STAGE_EXTRACTION
                        || g_Vars.stagenum == STAGE_CRASHSITE) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_RTRACKER:
                if (g_Vars.stagenum == STAGE_VILLA
                        || g_Vars.stagenum == STAGE_SKEDARRUINS) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_TRACERBUG:
                if (g_Vars.stagenum == STAGE_CHICAGO
                        && g_MissionConfig.difficulty == DIFF_PA) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_DOORDECODER:
                if (g_Vars.stagenum == STAGE_G5BUILDING) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_COMMSRIDER:
            case WEAPON_EXPLOSIVES:
                if (g_Vars.stagenum == STAGE_INFILTRATION) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_XRAYSCANNER:
                if (g_Vars.stagenum == STAGE_RESCUE
                        || g_Vars.stagenum == STAGE_PELAGIC) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_HORIZONSCANNER:
                if (g_Vars.stagenum == STAGE_AIRBASE
                        || g_Vars.stagenum == STAGE_CRASHSITE) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_COMBATBOOST:
                if (g_Vars.stagenum == STAGE_AIRFORCEONE
                        || g_Vars.stagenum == STAGE_DEFENSE) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_PRESIDENTSCANNER:
                if (g_Vars.stagenum == STAGE_CRASHSITE
                        && g_MissionConfig.difficulty == DIFF_A) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_IRSCANNER:
                if (g_Vars.stagenum == STAGE_DEEPSEA
                        || g_Vars.stagenum == STAGE_SKEDARRUINS) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_BACKUPDISK:
                if (g_Vars.stagenum == STAGE_DEEPSEA
                        && g_MissionConfig.difficulty == DIFF_PA) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_TARGETAMPLIFIER:
                if (g_Vars.stagenum == STAGE_SKEDARRUINS) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_CLOAKINGDEVICE:
            case WEAPON_SKEDARBOMB:
                if (g_Vars.stagenum == STAGE_MBR) {
                    invGiveSingleWeapon(weaponnum);
                }
                break;
            case WEAPON_AUTOSURGEON:
            case WEAPON_SUITCASE:
                break;
        }
    }
    else if (itemID < AP_ITEM_SPECIAL_AGENT_START && itemID >= AP_ITEM_AGENT_START) {
        // Agent
        unlockedMissions[itemID - AP_ITEM_AGENT_START][0]= 1;
    }
    else if (itemID < AP_ITEM_PERFECT_AGENT_START && itemID >= AP_ITEM_SPECIAL_AGENT_START) {
        // Special Agent
        unlockedMissions[itemID - AP_ITEM_SPECIAL_AGENT_START][1]= 1;
    }
    else if (itemID < AP_ITEM_CHALLENGE_START && itemID >= AP_ITEM_PERFECT_AGENT_START) {
        // Perfect Agent
        unlockedMissions[itemID - AP_ITEM_PERFECT_AGENT_START][2]= 1;
    }
    else if (itemID < AP_ITEM_CHEAT_START  && itemID >= AP_ITEM_CHALLENGE_START) {
        unlockedChallenges[itemID - AP_ITEM_CHALLENGE_START] = 1;
    }
    else if (itemID < AP_ITEM_CHEESE && itemID >= AP_ITEM_CHEAT_START) {
        unlockedCheats[itemID - AP_ITEM_CHEAT_START] = 1;

        // Classic weapon cheats
        if (itemID >= AP_ITEM_CLASSIC_WEAPON_CHEAT_START) {
            unlockedWeapons[itemID - 186] = 1;
        }
    }
}

void updateMissionStars()
{
    missionStars += 1;
    if (completionGoal == 0 && skedarRequirements >= 1) {
        if (missionStars >= requiredMissionStars
                && challengeStars >= requiredChallengeStars) {
            uint64_t location = AP_COLLECT_ALL_STARS_LOCATION;
            InternalCollectAPItem(location);
        }
    }

    return;
}

void updateChallengeStars()
{
    challengeStars += 1;
    if (completionGoal == 0 && skedarRequirements >= 1) {
        if (missionStars >= requiredMissionStars
                && challengeStars >= requiredChallengeStars) {
            uint64_t location = AP_COLLECT_ALL_STARS_LOCATION;
            InternalCollectAPItem(location);
        }
    }
    
    return;
}

void GetNextProgressiveWeapon(int weaponNumbersArray[], int currentWeaponNumber) {
    for (s32 i = 0; i < PLAYERCOUNT(); i++) {
        setCurrentPlayerNum(i);

        if (g_Vars.stagenum != STAGE_CITRAINING && !g_Vars.normmplayerisrunning) {
            // Co-operative
            if (currentWeaponNumber > 1) {
                invRemoveItemByNum(weaponNumbersArray[currentWeaponNumber - 1]);
            }

            invGiveSingleWeapon(weaponNumbersArray[currentWeaponNumber]);
            
            // Switch to weapon if you are still holding the one that was removed
            if (g_Vars.currentplayer->gunctrl.weaponnum == weaponNumbersArray[currentWeaponNumber - 1]) {
                bgunEquipWeapon2(HAND_RIGHT, weaponNumbersArray[currentWeaponNumber]);
            }
        }
        else if (g_Vars.stagenum != STAGE_CITRAINING
                && g_Vars.normmplayerisrunning 
                && allowProgWeaponInChallenges == 1) {
            // Allow Progressive Weapons in Challenges
            if (currentWeaponNumber > 1) {
                invRemoveItemByNum(weaponNumbersArray[currentWeaponNumber - 1]);
            }

            invGiveSingleWeapon(weaponNumbersArray[currentWeaponNumber]);

            // Switch to weapon if you are still holding the one that was removed
            if (g_Vars.currentplayer->gunctrl.weaponnum == weaponNumbersArray[currentWeaponNumber - 1]) {
                bgunEquipWeapon2(HAND_RIGHT, weaponNumbersArray[currentWeaponNumber]);
            }
        }
    }
}

void giveTrap(int *trap, s32 *trapTime, s32 amount, u8 trapName)
{
    if (*trap == 0) {
        addTrapToSlot(trapName);
    }

    *trap += 1;
    *trapTime += amount;
}

void spawnBuddy(void)
{
    struct prop *prop = NULL;
    struct chrdata *chr;

    setCurrentPlayerNum(0);

    // If no buddy cheats are active, spawn Velvet
    if ((g_CheatsActiveBank0 & (
                    1 << CHEAT_PUGILIST
                    | 1 << CHEAT_HOTSHOT
                    | 1 << CHEAT_HITANDRUN
                    | 1 << CHEAT_ALIEN)) == 0) {
        if (g_Vars.stagenum == STAGEINDEX_AIRBASE) {
            prop = chrSpawnAtCoord(BODY_DARK_COMBAT, HEAD_VD,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta / 2),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        } else if (g_Vars.stagenum == STAGEINDEX_MBR) {
            prop = chrSpawnAtCoord(BODY_MRBLONDE, HEAD_MRBLONDE,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        } else {
            prop = chrSpawnAtCoord(BODY_DARK_COMBAT, HEAD_VD,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta / 2),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        }

        if (prop) {
            chr = prop->chr;
            chr->flags |= CHRFLAG0_SKIPSAFETYCHECKS;
            chr->flags2 |= CHRFLAG1_IGNORECOVER | CHRFLAG1_NOOP_00200000 | CHRFLAG1_AIVSAI_ADVANTAGED;
            chr->team = TEAM_ALLY;
            chr->squadron = SQUADRON_01;
            chr->hidden |= CHRHFLAG_DETECTED;
            chr->voicebox = VOICEBOX_FEMALE;
            chr->teamscandist = 50;
            chr->accuracyrating = 100;
            chr->speedrating = 100;

            if (g_Vars.stagenum == STAGEINDEX_AIRBASE) {
                chrAddHealth(chr, 40);
            } else {
                chrAddHealth(chr, 20);
            }

            chrSetMaxDamage(chr, 4);

            chr->chrflags |= CHRCFLAG_NEVERSLEEP;
            chr->hidden |= CHRHFLAG_CLOAKED;
            chr->cloakfadefinished = true;
            chr->cloakfadefrac = 0;

            if (randomBuddyWeapons) {
                u32 randomWeapon = (rngRandom() % 33) + 2;
                chrGiveWeapon(chr, playermgrGetModelOfWeapon(randomWeapon), randomWeapon, 0);
            }
            else {
                chrGiveWeapon(chr, MODEL_CHRFALCON2, WEAPON_FALCON2, 0);
            }
        }
    }

    if (cheatIsActive(CHEAT_PUGILIST)) {
        if (g_Vars.stagenum == STAGEINDEX_MBR) {
            prop = chrSpawnAtCoord(BODY_MRBLONDE, HEAD_MRBLONDE,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        } else {
            prop = chrSpawnAtCoord(BODY_CARRINGTON, HEAD_JAMIE,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_PUGILIST_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        }

        if (prop) {
            chr = prop->chr;
            chr->flags |= CHRFLAG0_SKIPSAFETYCHECKS | CHRFLAG0_CHUCKNORRIS;
            chr->flags2 |= CHRFLAG1_IGNORECOVER | CHRFLAG1_NOOP_00200000 | CHRFLAG1_AIVSAI_ADVANTAGED | CHRFLAG1_ADJUSTPUNCHSPEED | CHRFLAG1_HANDCOMBATONLY;
            chr->team = TEAM_ALLY;
            chr->squadron = SQUADRON_01;
            chr->teamscandist = 100;
            chr->hidden |= CHRHFLAG_DETECTED;
            chr->voicebox = VOICEBOX_MALE1;
            chr->accuracyrating = 100;
            chr->speedrating = 100;

            if (g_Vars.stagenum == STAGEINDEX_AIRBASE) {
                chrAddHealth(chr, 40);
            } else {
                chrAddHealth(chr, 20);
            }

            chr->chrflags |= CHRCFLAG_NEVERSLEEP;
            chr->hidden |= CHRHFLAG_CLOAKED;
            chr->cloakfadefinished = true;
            chr->cloakfadefrac = 0;

            chrSetMaxDamage(chr, 20);
        }
    }

    if (cheatIsActive(CHEAT_HITANDRUN)) {
        if (g_Vars.stagenum == STAGEINDEX_MBR) {
            prop = chrSpawnAtCoord(BODY_MRBLONDE, HEAD_MRBLONDE,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        } else {
            prop = chrSpawnAtCoord(BODY_MRBLONDE, HEAD_MARK2,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        }

        if (prop) {
            chr = prop->chr;
            chr->flags |= CHRFLAG0_SKIPSAFETYCHECKS;
            chr->flags2 |= CHRFLAG1_PUNCHHARDER | CHRFLAG1_NOOP_00200000 | CHRFLAG1_AIVSAI_ADVANTAGED;
            chr->team = TEAM_ALLY;
            chr->squadron = SQUADRON_01;
            chr->hidden |= CHRHFLAG_DETECTED;
            chr->voicebox = VOICEBOX_MALE2;
            chr->teamscandist = 50;
            chr->accuracyrating = 50;
            chr->speedrating = 100;

            if (g_Vars.stagenum == STAGEINDEX_AIRBASE) {
                chrAddHealth(chr, 20);
            } else {
                chrAddHealth(chr, 10);
            }

            chrSetMaxDamage(chr, 10);

            chr->chrflags |= CHRCFLAG_NEVERSLEEP;
            chr->hidden |= CHRHFLAG_CLOAKED;
            chr->cloakfadefinished = true;
            chr->cloakfadefrac = 0;

            if (randomBuddyWeapons) {
                u32 randomWeapon = (rngRandom() % 33) + 2;
                chrGiveWeapon(chr, playermgrGetModelOfWeapon(randomWeapon), randomWeapon, 0);
            }
            else {
                chrGiveWeapon(chr, MODEL_CHRAVENGER, WEAPON_K7AVENGER, 0);
            }
        }
    }

    if (cheatIsActive(CHEAT_HOTSHOT)) {
        if (g_Vars.stagenum == STAGEINDEX_MBR) {
            prop = chrSpawnAtCoord(BODY_MRBLONDE, HEAD_MRBLONDE,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        } else {
            prop = chrSpawnAtCoord(BODY_CISOLDIER, HEAD_CHRIST,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        }

        if (prop) {
            chr = prop->chr;
            chr->flags |= CHRFLAG0_SKIPSAFETYCHECKS;
            chr->flags2 |= CHRFLAG1_IGNORECOVER | CHRFLAG1_NOOP_00200000 | CHRFLAG1_AIVSAI_ADVANTAGED;
            chr->team = TEAM_ALLY;
            chr->squadron = SQUADRON_01;
            chr->hidden |= CHRHFLAG_DETECTED;
            chr->voicebox = VOICEBOX_MALE0;
            chr->teamscandist = 100;
            chr->accuracyrating = 50;
            chr->speedrating = 100;

            if (g_Vars.stagenum == STAGEINDEX_AIRBASE) {
                chrAddHealth(chr, 40);
            } else {
                chrAddHealth(chr, 20);
            }

            chrSetMaxDamage(chr, 10);

            chr->chrflags |= CHRCFLAG_NEVERSLEEP;
            chr->hidden |= CHRHFLAG_CLOAKED;
            chr->cloakfadefinished = true;
            chr->cloakfadefrac = 0;

            if (randomBuddyWeapons) {
                u32 randomWeapon = (rngRandom() % 33) + 2;
                chrGiveWeapon(chr, playermgrGetModelOfWeapon(randomWeapon), randomWeapon, 0);
                randomWeapon = (rngRandom() % 33) + 2;
                chrGiveWeapon(chr, playermgrGetModelOfWeapon(randomWeapon), randomWeapon, OBJFLAG_WEAPON_LEFTHANDED);
            }
            else {
                chrGiveWeapon(chr, MODEL_CHRDY357TRENT, WEAPON_DY357LX, 0);
                chrGiveWeapon(chr, MODEL_CHRDY357, WEAPON_DY357MAGNUM, OBJFLAG_WEAPON_LEFTHANDED);
            }
        }
    }

    if (cheatIsActive(CHEAT_ALIEN)) {
        if (g_Vars.stagenum == STAGEINDEX_MBR) {
            prop = chrSpawnAtCoord(BODY_MRBLONDE, HEAD_MRBLONDE,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        } else {
            prop = chrSpawnAtCoord(BODY_ELVIS1, HEAD_MAIAN_S,
                    &g_Vars.currentplayer->prop->pos,
                    g_Vars.currentplayer->prop->rooms,
                    BADDEG2RAD(g_Vars.currentplayer->vv_theta),
                    ailistFindById(GAILIST_INIT_DEFAULT_BUDDY),
                    SPAWNFLAG_ALLOWONSCREEN);
        }

        if (prop) {
            chr = prop->chr;
            chr->flags |= CHRFLAG0_SKIPSAFETYCHECKS;
            chr->flags2 |= CHRFLAG1_PUNCHHARDER | CHRFLAG1_IGNORECOVER | CHRFLAG1_NOOP_00200000 | CHRFLAG1_AIVSAI_ADVANTAGED;
            chr->team = TEAM_ALLY;
            chr->squadron = SQUADRON_01;
            chr->hidden |= CHRHFLAG_DETECTED;
            chr->voicebox = VOICEBOX_MALE0;
            chr->teamscandist = 150;
            chr->accuracyrating = 100;
            chr->speedrating = 100;

            if (g_Vars.stagenum == STAGEINDEX_AIRBASE) {
                chrAddHealth(chr, 40);
            } else {
                chrAddHealth(chr, 20);
            }

            chrSetMaxDamage(chr, 10);

            chr->chrflags |= CHRCFLAG_NEVERSLEEP;
            chr->hidden |= CHRHFLAG_CLOAKED;
            chr->cloakfadefinished = true;
            chr->cloakfadefrac = 0;

            if (randomBuddyWeapons) {
                u32 randomWeapon = (rngRandom() % 33) + 2;
                chrGiveWeapon(chr, playermgrGetModelOfWeapon(randomWeapon), randomWeapon, 0);
            }
            else {
                chrGiveWeapon(chr, MODEL_CHRRCP120, WEAPON_RCP120, 0);
            }
        }
    }
}

int getPickupLocation(u8 missionIndex, u32 padnum)
{
    int location;
    
    if ((missionIndex == SOLOSTAGEINDEX_VILLA && padnum >= 8000)
            || (missionIndex == SOLOSTAGEINDEX_CHICAGO && padnum == 10000)
            || (missionIndex == SOLOSTAGEINDEX_G5BUILDING && padnum == 12000)
            || (missionIndex == SOLOSTAGEINDEX_DEFENSE && padnum == 30000)) {
        location = padnum;
    }
    else {
        location = (2000 * missionIndex) + padnum + AP_PICKUPSANITY_OFFSET;
    }

    return location;
}

int getGlassLocation(u32 padnum, u8 missionIndex)
{
    // Get matching pad for Extraction
    if (missionIndex == SOLOSTAGEINDEX_EXTRACTION) {
        switch (padnum) {
            case PAD_ARK_0111: // "dD Central: Top Glass Railing (stairs between roof and 4F)": 40291, # 273
            case PAD_ARK_0112: // "dD Central: Bottom Glass Railing (stairs between roof and 4F)": 40292, # 274
            case 279: // "dD Central: 4F Glass Railing 1": 40297, # 279
            case 280: // "dD Central: 4F Glass Railing 4": 40298, # 280
            case 275: // "dD Central: Top Glass Railing (stairs between 4F and 2F)": 40293, # 275
            case 276: // "dD Central: Bottom Glass Railing (stairs between 4F and 2F)": 40294, # 276
                padnum += 18;
                break;
            case PAD_ARK_0110: // "dD Central: Top Window (stairs between roof and 4F)": 40284, # 272
            case PAD_ARK_010F: // "dD Central: Middle Window (stairs between roof and 4F)": 40283, # 271
            case 268: // "dD Central: Cassandra's Office Window (left)": 40280, # 268
            case 269: // "dD Central: Cassandra's Office Window (middle)": 40281, # 269
            case 267: // "dD Central: Cassandra's Office Window (right)": 40279, # 267
            case 270: // "dD Central: Cassandra's Office Window (top)": 40282, # 270
            case 246: // "dD Central: Middle Window (stairs between 4F and 2F)": 40258, # 246
                padnum += 12;
                break;
            case PAD_ARK_00F4: // "dD Central: Bottom Window (stairs between roof and 4F)": 40257, # 244
            case 243: // "dD Central: 4F Window 1": 40256, # 243
            case 227: // "dD Central: 4F Window 2": 40240, # 227
            case 222: // "dD Central: 4F Window 3": 40235, # 222
            case 218: // "dD Central: 4F Window 4": 40231, # 218
            case 219: // "dD Central: 4F Window 5": 40232, # 219
            case 213: // "dD Central: 4F Window 6": 40226, # 213
            case 212: // "dD Central: 4F Window 7": 40225, # 212
            case 234: // "dD Central: 4F Window 8": 40247, # 234
            case 242: // "dD Central: 4F Window 9": 40255, # 242
            case 282: // "dD Central: 4F Glass Railing 2": 40295, # 282
            case 247: // "dD Central: Top Window (stairs between 4F and 2F)": 40260, # 247
            case 261: // "dD Central: 3F Glass 1 (near elevator)": 40274, # 261
            case 263: // "dD Central: 3F Glass 2 (near elevator)": 40276, # 263
            case 262: // "dD Central: 3F Glass 3 (near elevator)": 40275, # 262
            case 241: // "dD Central: 3F Window 1": 40254, # 241
            case 235: // "dD Central: 3F Window 2": 40248, # 235
            case 211: // "dD Central: 3F Window 3": 40224, # 211
            case 214: // "dD Central: 3F Window 4": 40227, # 214
            case 220: // "dD Central: 3F Window 5": 40233, # 220
            case 217: // "dD Central: 3F Window 6": 40230, # 217
            case 223: // "dD Central: 3F Window 7": 40236, # 223
            case 226: // "dD Central: 3F Window 8": 40239, # 226
            case 228: // "dD Central: 3F Window 9": 40241, # 228
            case 232: // "dD Central: 3F Window 10": 40245, # 232
            case 231: // "dD Central: 3F Window 11": 40244, # 231
            case 256: // "dD Central: 3F Window 12": 40269, # 256
            case 257: // "dD Central: 3F Window 13": 40270, # 257
            case 254: // "dD Central: 3F Window 14": 40267, # 254
            case 255: // "dD Central: 3F Window 15": 40268, # 255
            // case 249: // "dD Central: 3F Window 16": 40262, # Unreachable on extraction
            // case 238: // "dD Central: 3F Window 17": 40251, # Unreachable on extraction
            // case 239: // "dD Central: 3F Window 18": 40252, # Unreachable on extraction
            case 260: // "dD Central: 2F Glass 1 (near elevator)": 40273, # 260
            case 258: // "dD Central: 2F Glass 2 (near elevator)": 40271, # 258
            case 259: // "dD Central: 2F Glass 3 (near elevator)": 40272, # 259
            case 236: // "dD Central: 2F Window 1": 40249, # 236
            case 210: // "dD Central: 2F Window 2": 40223, # 210
            case 215: // "dD Central: 2F Window 3": 40228, # 215
            // case 221: // "dD Central: 2F Window 4": 40234, # Unreachable on extraction
            // case 216: // "dD Central: 2F Window 5": 40229, # Unreachable on extraction
            case 224: // "dD Central: 2F Window 6": 40237, # 224
            case 225: // "dD Central: 2F Window 7": 40238, # 225
            case 229: // "dD Central: 2F Window 8": 40242, # 229
            case 233: // "dD Central: 2F Window 9": 40246, # 233
            case 230: // "dD Central: 2F Window 10": 40243, # 230
            case 248: // "dD Central: 2F Window 11": 40261, # 248
            case 250: // "dD Central: 2F Window 12": 40263, # 250
            case 251: // "dD Central: 2F Window 13": 40264, # 251
            case 252: // "dD Central: 2F Window 14": 40265, # 252
            case 253: // "dD Central: 2F Window 15": 40266, # 253
            case 237: // "dD Central: 2F Window 16": 40250, # 237
            case 240: // "dD Central: 2F Window 17": 40253, # 240
                padnum += 13;
                break;
            case 281: // "dD Central: 4F Glass Railing 3": 40296, # 281
                padnum = 296;
                break;
            case 245: // "dD Central: Bottom Window (stairs between 4F and 2F)": 40259, # 245
                padnum = 259;
                break;
            case 208: // "dD Central: Left Elevator Glass 1": 40287, # 208
            case 209: // "dD Central: Left Elevator Glass 2": 40288, # 209
                padnum += 79;
                break;
            case 207: // "dD Central: Right Elevator Glass 1": 40289, # 207
                padnum = 289;
                break;
            case 206: // "dD Central: Right Elevator Glass 2": 40290, # 206
                padnum = 290;
                break;
            case 597: // "dD Central: 1F Left Elevator Glass 1": 40584, # 597
                padnum = 584;
                break;
            case 592: // "dD Central: 1F Left Elevator Glass 2": 40589, # 592
                padnum = 589;
                break;
            case 590: // "dD Central: 1F Left Elevator Glass 3": 40591, # 590
                padnum = 591;
                break;
            case 593: // "dD Central: 1F Right Elevator Glass 1": 40588, # 593
                padnum = 588;
                break;
            case 591: // "dD Central: 1F Right Elevator Glass 2": 40590, # 591
                padnum = 590;
                break;
            case 589: // "dD Central: 1F Right Elevator Glass 3": 40592, # 589
                padnum = 592;
                break;
            case 596: // "dD Central: 1F Glass Railing 1": 40585, # 596
                padnum = 585;
                break;
            case 595: // "dD Central: 1F Glass Railing 2": 40586, # 595
                padnum = 586;
                break;
            case 594: // "dD Central: 1F Glass Railing 3": 40587, # 594
                padnum = 587;
                break;
            case 588: // "dD Central: 1F Glass Railing 4": 40593, # 588
                padnum = 593;
                break;
            case 587: // "dD Central: 1F Glass Railing 5": 40594, # 587
                padnum = 594;
                break;
            default:
                break;
        }
    }

    switch (missionIndex) {
        case SOLOSTAGEINDEX_DEFECTION:
        case SOLOSTAGEINDEX_EXTRACTION:
        case SOLOSTAGEINDEX_MBR:
            missionIndex = 0;
            break;
        case SOLOSTAGEINDEX_INVESTIGATION:
            missionIndex = 1;
            break;
        case SOLOSTAGEINDEX_VILLA:
            missionIndex = 2;
            break;
        case SOLOSTAGEINDEX_CHICAGO:
            missionIndex = 3;
            break;
        case SOLOSTAGEINDEX_G5BUILDING:
            missionIndex = 4;
            break;
        case SOLOSTAGEINDEX_RESCUE:
        case SOLOSTAGEINDEX_ESCAPE:
        case SOLOSTAGEINDEX_MAIANSOS:
            missionIndex = 5;
            break;
        case SOLOSTAGEINDEX_AIRBASE:
            missionIndex = 6;
            break;
        case SOLOSTAGEINDEX_PELAGIC:
            missionIndex = 7;
            break;
        case SOLOSTAGEINDEX_DEEPSEA:
            missionIndex = 8;
            break;
        case SOLOSTAGEINDEX_DEFENSE:
            missionIndex = 9;
            break;
        case SOLOSTAGEINDEX_ATTACKSHIP:
            missionIndex = 10;
            break;
    }

    u32 location = 40000 + (2000 * missionIndex) + padnum;
    return location;
}