#include <PR/ultratypes.h>

void resetAP(int restartGame);
void collectMissionItem(u8 missionIndex, u8 difficulty);
void collectObjectiveItem(u8 missionIndex, u8 difficulty, u8 objIndex);
void collectChallengeItem(u32 challengeIndex);
void collectFiringRangeItem(s32 weaponIndex, s32 difficulty);
void collectDeviceTrainingItem(s32 deviceIndex);
void collectHolotrainingItem(s32 holoIndex);
void collectCompleteCheatItem(u8 missionIndex);
void collectTimedCheatItem(u8 missionIndex);
void collectClassicWeaponCheatItem(u8 weaponIndex);
void collectMPFeatureItem(u32 mpFeature);
void collectAlternateExitItem(u8 missionIndex, u8 difficulty, u8 exitNum);
void collectPickupItem(u8 missionIndex, u32 padnum);
void collectChallengePickupItem(u8 challengeIndex, u32 weaponnum);
void collectGlassItem(u32 padnum, u8 missionIndex);
void printSentItemMessage(const char* itemname, const char* recipient, const char* location);
void initializeStartingItems();
void handleItem(int itemID, const char* itemname, const char* sender, const char* location, int itemIndex);
void updateMissionStars();
void updateChallengeStars();
void GetNextProgressiveWeapon(int weaponNumbersArray[], int currentWeaponNumber);
void giveTrap(int *trap, s32 *trapTime, s32 amount, u8 trapName);
void spawnBuddy(void);
int getPickupLocation(u8 missionIndex, u32 padnum);
int getGlassLocation(u32 padnum, u8 missionIndex);