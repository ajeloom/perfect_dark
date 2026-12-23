#include "archipelago.h"
#include "apmenu.h"

#include "apclient.hpp"
#include "apuuid.hpp"
#include "defaultdatapackagestore.hpp"
#include <map>

extern "C" {
    #include "console.h"
    #include "itemhandler.h"
    #include "random.h"
}

using nlohmann::json;

#ifdef __EMSCRIPTEN__
#define DATAPACKAGE_CACHE "/settings/datapackage.json"
#define UUID_FILE "/settings/uuid"
#else
#define DATAPACKAGE_CACHE "datapackage.json"
#define UUID_FILE "uuid"
#define CERT_STORE "cacert.pem"
#endif

bool ap_sync_queued = false;
APClient* ap;

#define VERSION_TUPLE {0, 6, 7}

char* clientVersion = "0.8.3";

extern bool showConsole;
HANDLE inputThread = NULL;

std::string URI;
std::string slotName;
std::string password;
char status[32] = "Not connected\n";

char buffer[200];

bool error = false;
bool connected = false;
bool roomInfo = false;
bool roomUpdate = false;

int nextCheckToGet = 0;
extern int lastReceivedItemIndex;

int completionGoal;
int skedarRequirements;

int requiredCheese;

int missionLogic;
int hasAgent;
int hasSpecialAgent;
int hasPerfectAgent;

extern int missionStars;
int requiredMissionStars = 0;
int missionsInItemPool;

extern int cheeseCount;

extern int progressiveWeapon;
extern int progressivePistol;
extern int progressiveSMG;
extern int progressiveRifle;
extern int progressiveExplosive;
extern int progressiveOtherWeapon;
int weaponProgressionType;
int allowProgWeaponInChallenges;

int hasMasterKey;

int hasChallenges;
extern int challengeStars;
int requiredChallengeStars;
int challengeLogic;
int challengesInItemPool;
int shorterChallenges = 0;

int hasWeaponTraining;
int hasDeviceTraining;
int hasHolotraining;

int hasCompletionCheats = -1;
int hasTimedCheats = -1;
int hasWeaponCheats = -1;
int areCheatsInItemPool = -1;

int hasNPCs;
extern u32 unlockedCharacters[6];

int hasAlternateExits;
int hasPickupsanity;
int hasGlassanity;
int hasInvincibleMissionObjs;

extern int randomMusic;
extern int randomEnemyHeads;
extern int randomEnemyBodies;
extern int randomEnemyWeapons;
extern int randomBuddyWeapons;
extern int randomChallengeStages;

extern int disableBlur;

extern u32 completedMissions[21][3];
extern u32 completedChallenges[30];
extern u32 completedTrainingMedals[33][3];

std::map<int, int> completedLocations;

int failedToConnectTotal = 0;

int deathLink;
bool pendingDeathLink;
char deathLinkMessage[200];

std::map<int, std::string> itemNames = {
    // {1, "NONE"},
    // {2, "UNARMED"},
    {3, "Falcon 2"},
    {4, "Falcon 2 (Silencer)"},
    {5, "Falcon 2 (Scope)"},
    {6, "MagSec 4"},
    {7, "Mauler"},
    {8, "Phoenix"},
    {9, "DY357 Magnum"},
    {10, "DY357-LX"},
    {11, "CMP150"},
    {12, "Cyclone"},
    {13, "Callisto NTG"},
    {14, "RC-P120"},
    {15, "Laptop Gun"},
    {16, "Dragon"},
    {17, "K7 Avenger"},
    {18, "AR34"},
    {19, "SuperDragon"},
    {20, "Shotgun"},
    {21, "Reaper"},
    {22, "Sniper Rifle"},
    {23, "FarSight XR-20"},
    {24, "Devastator"},
    {25, "Rocket Launcher"},
    {26, "Slayer"},
    {27, "Combat Knife"},
    {28, "Crossbow"},
    {29, "Tranquilizer"},
    {30, "Laser"},
    {31, "Grenade"},
    {32, "N-Bomb"},
    {33, "Timed Mine"},
    {34, "Proximity Mine"},
    {35, "Remote Mine"},
    {36, "Combat Boost"},
    {37, "PP9i"},
    {38, "CC13"},
    {39, "KL01313"},
    {40, "KF7 Special"},
    {41, "ZZT (9mm)"},
    {42, "DMC"},
    {43, "AR53"},
    {44, "RC-P45"},
    {45, "Psychosis Gun"},
    {46, "Night Vision"},
    {47, "CamSpy"},
    {48, "X-Ray Scanner"},
    {49, "IR Scanner"},
    {50, "Cloaking Device"},
    {51, "Horizon Scanner"},
    // {52, "TESTER"},
    // {53, "ROCKETLAUNCHER_34"},
    {54, "ECM Mine"},
    {55, "Data Uplink"},
    {56, "R-Tracker"},
    {57, "President Scanner"},
    {58, "Door Decoder"},
    {59, "Alien Medpack"},
    {60, "Explosives"},
    {61, "Skedar Bomb"},
    {62, "Comms Rider"},
    {63, "Tracer Bug"},
    {64, "Target Amplifier"},
    {65, "Lab Clothes"},
    {66, "Stewardess Disguise"},
    {67, "Flight Plans"},
    {68, "Research Tape"},
    {69, "Backup Disk"},
    {70, "G5 Building Level 1 Key Card"},
    {71, "G5 Building Level 2 Key Card"},
    {72, "Medlab 2 Key Card"},
    {73, "Op Room Key Card"},
    {74, "Air Force One Lift Key Card"},
    {75, "Cellar Key Card"},
    {76, "Area 51 Lift Key Card"},
    {77, "Cassandra's Office Key Card"},
    {78, "Suitcase"},
    // {79, "WEAPON_BRIEFCASE"},
    {80, "Shield Tech Item"},
    {81, "De Vries' Necklace"},
    {82, "Air Force One Left Room Key Card"}, // "HAMMER"
    {83, "Air Force One Right Room Key Card"}, // "SCREWDRIVER"
    // {84, "ROCKET"},
    // {85, "HOMINGROCKET"},
    // {86, "GRENADEROUND"},
    // {87, "BOLT"},
    {88, "Briefcase"},
    // {89, "SKROCKET"},
    // {90, "CHOPPERGUN"},
    // {91, "WATCHLASER"},
    {92, "Shield"},
    // {93, "DISABLED"},
    // {94, "SUICIDEPILL"},
    {95, "dD Defection (Agent)"},
    {96, "dD Investigation (Agent)"},
    {97, "dD Extraction (Agent)"},
    {98, "Carrington Villa (Agent)"},
    {99, "Chicago (Agent)"},
    {100, "G5 Building (Agent)"},
    {101, "A51 Infiltration (Agent)"},
    {102, "A51 Rescue (Agent)"},
    {103, "A51 Escape (Agent)"},
    {104, "Air Base (Agent)"},
    {105, "Air Force One (Agent)"},
    {106, "Crash Site (Agent)"},
    {107, "Pelagic II (Agent)"},
    {108, "Deep Sea (Agent)"},
    {109, "CI Defense (Agent)"},
    {110, "Attack Ship (Agent)"},
    {111, "Skedar Ruins (Agent)"},
    {112, "Mr. Blonde's Revenge (Agent)"},
    {113, "Maian SOS (Agent)"},
    {114, "WAR! (Agent)"},
    {115, "The Duel (Agent)"},
    {116, "dD Defection (Special Agent)"},
    {117, "dD Investigation (Special Agent)"},
    {118, "dD Extraction (Special Agent)"},
    {119, "Carrington Villa (Special Agent)"},
    {120, "Chicago (Special Agent)"},
    {121, "G5 Building (Special Agent)"},
    {122, "A51 Infiltration (Special Agent)"},
    {123, "A51 Rescue (Special Agent)"},
    {124, "A51 Escape (Special Agent)"},
    {125, "Air Base (Special Agent)"},
    {126, "Air Force One (Special Agent)"},
    {127, "Crash Site (Special Agent)"},
    {128, "Pelagic II (Special Agent)"},
    {129, "Deep Sea (Special Agent)"},
    {130, "CI Defense (Special Agent)"},
    {131, "Attack Ship (Special Agent)"},
    {132, "Skedar Ruins (Special Agent)"},
    {133, "Mr. Blonde's Revenge (Special Agent)"},
    {134, "Maian SOS (Special Agent)"},
    {135, "WAR! (Special Agent)"},
    {136, "The Duel (Special Agent)"},
    {137, "dD Defection (Perfect Agent)"},
    {138, "dD Investigation (Perfect Agent)"},
    {139, "dD Extraction (Perfect Agent)"},
    {140, "Carrington Villa (Perfect Agent)"},
    {141, "Chicago (Perfect Agent)"},
    {142, "G5 Building (Perfect Agent)"},
    {143, "A51 Infiltration (Perfect Agent)"},
    {144, "A51 Rescue (Perfect Agent)"},
    {145, "A51 Escape (Perfect Agent)"},
    {146, "Air Base (Perfect Agent)"},
    {147, "Air Force One (Perfect Agent)"},
    {148, "Crash Site (Perfect Agent)"},
    {149, "Pelagic II (Perfect Agent)"},
    {150, "Deep Sea (Perfect Agent)"},
    {151, "CI Defense (Perfect Agent)"},
    {152, "Attack Ship (Perfect Agent)"},
    {153, "Skedar Ruins (Perfect Agent)"},
    {154, "Mr. Blonde's Revenge (Perfect Agent)"},
    {155, "Maian SOS (Perfect Agent)"},
    {156, "WAR! (Perfect Agent)"},
    {157, "The Duel (Perfect Agent)"},
    {158, "Challenge 1"},
    {159, "Challenge 2"},
    {160, "Challenge 3"},
    {161, "Challenge 4"},
    {162, "Challenge 5"},
    {163, "Challenge 6"},
    {164, "Challenge 7"},
    {165, "Challenge 8"},
    {166, "Challenge 9"},
    {167, "Challenge 10"},
    {168, "Challenge 11"},
    {169, "Challenge 12"},
    {170, "Challenge 13"},
    {171, "Challenge 14"},
    {172, "Challenge 15"},
    {173, "Challenge 16"},
    {174, "Challenge 17"},
    {175, "Challenge 18"},
    {176, "Challenge 19"},
    {177, "Challenge 20"},
    {178, "Challenge 21"},
    {179, "Challenge 22"},
    {180, "Challenge 23"},
    {181, "Challenge 24"},
    {182, "Challenge 25"},
    {183, "Challenge 26"},
    {184, "Challenge 27"},
    {185, "Challenge 28"},
    {186, "Challenge 29"},
    {187, "Challenge 30"},
    {188, "Progressive Weapon"},
    {189, "Hurricane Fists Cheat"},
    {190, "Cloaking Device Cheat"},
    {191, "Invincible Cheat"},
    {192, "All Guns in Solo Cheat"},
    {193, "Unlimited Ammo Cheat"},
    {194, "Unlimited Ammo, No Reloads Cheat"},
    {195, "Slo-mo Single Player Cheat"},
    {196, "DK Mode Cheat"},
    {197, "Trent's Magnum Cheat"},
    {198, "FarSight Cheat"},
    {199, "Small Jo Cheat"},
    {200, "Small Characters Cheat"},
    {201, "Enemy Shields Cheat"},
    {202, "Jo Shield Cheat"},
    {203, "Super Shield Cheat"},
    {204, "Classic Sight Cheat"},
    {205, "Team Heads Only Cheat"},
    {206, "Play as Elvis Cheat"},
    {207, "Enemy Rockets Cheat"},
    {208, "Unlimited Ammo - Laptop Sentry Gun Cheat"},
    {209, "Marquis of Queensbury Rules Cheat"},
    {210, "Perfect Darkness Cheat"},
    {211, "Pugilist Cheat"},
    {212, "Hotshot Cheat"},
    {213, "Hit and Run Cheat"},
    {214, "Alien Cheat"},
    {215, "R-Tracker/Weapon Cache Locations Cheat"},
    {216, "Rocket Launcher Cheat"},
    {217, "Sniper Rifle Cheat"},
    {218, "X-Ray Scanner Cheat"},
    {219, "SuperDragon Cheat"},
    {220, "Laptop Gun Cheat"},
    {221, "Phoenix Cheat"},
    {222, "Psychosis Gun Cheat"},
    {223, "PP9i Cheat"},
    {224, "CC13 Cheat"},
    {225, "KL01313 Cheat"},
    {226, "KF7 Special Cheat"},
    {227, "ZZT (9mm) Cheat"},
    {228, "DMC Cheat"},
    {229, "AR53 Cheat"},
    {230, "RC-P45 Cheat"},
    {231, "dataDyne Master Key"},
    {232, "G5 Building Master Key"},
    {233, "Area 51 Master Key"},
    {234, "Air Force One Master Key"},
    {235, "Cheese"},
    // {236, "Trap"},
    {240, "Victory"},
    {241, "Progressive Pistol"},
    {242, "Progressive SMG"},
    {243, "Progressive Rifle"},
    {244, "Progressive Explosive"},
    {245, "Progressive Other Weapon"},
    {246, "Carrington"},
    {247, "Cassandra"},
    {248, "Dr. Caroll"},
    {249, "Jonathan"},
    {250, "Elvis"},
    {251, "President"},
    {261, "Ammo Refill"},
    {262, "Shield Refill"},
    {263, "Health Refill"},
    {264, "Buddy"},
    {265, "dD Defection"},
    {266, "dD Investigation"},
    {267, "dD Extraction"},
    {268, "Carrington Villa"},
    {269, "Chicago"},
    {270, "G5 Building"},
    {271, "A51 Infiltration"},
    {272, "A51 Rescue"},
    {273, "A51 Escape"},
    {274, "Air Base"},
    {275, "Air Force One"},
    {276, "Crash Site"},
    {277, "Pelagic II"},
    {278, "Deep Sea"},
    {279, "CI Defense"},
    {280, "Attack Ship"},
    {281, "Skedar Ruins"},
    {282, "Mr. Blonde's Revenge"},
    {283, "Maian SOS"},
    {284, "WAR!"},
    {285, "The Duel"},
    {300, "DK Mode Trap"},
    {301, "Small Jo Trap"},
    {302, "Small Characters Trap"},
    {303, "Slow Motion Trap"},
    {304, "Enemy Rockets Trap"},
    {305, "Perfect Darkness Trap"},
    {306, "Fast Animations Trap"},
    {307, "Skedar Trap"},
    {308, "N-Bomb Trap"},
    {309, "Cloak Trap"},
};

std::map<int, std::string> locationNames = {
    {1, "dD Defection (Agent): Gain entrance to laboratory"},
    {4, "dD Investigation (Agent): Holograph radioactive isotope"},
    {5, "dD Investigation (Agent): Locate Dr. Caroll"},
    {7, "dD Extraction (Agent): Access foyer elevator"},
    {8, "dD Extraction (Agent): Defeat Cassandra's bodyguards"},
    {9, "dD Extraction (Agent): Rendezvous at helipad"},
    {10, "Carrington Villa (Agent): Save the negotiator"},
    {11, "Carrington Villa (Agent): Activate wind generator"},
    {12, "Carrington Villa (Agent): Rescue Carrington"},
    {13, "Chicago (Agent): Retrieve drop point equipment"},
    {14, "Chicago (Agent): Create vehicular diversion"},
    {15, "Chicago (Agent): Gain entry to G5 Building"},
    {16, "G5 Building (Agent): Holograph meeting conspirators"},
    {17, "G5 Building (Agent): Retrieve Dr. Caroll backup from safe"},
    {18, "G5 Building (Agent): Exit building"},
    {19, "A51 Infiltration (Agent): Shut down air intercept radar"},
    {20, "A51 Infiltration (Agent): Gain access to hangar lift"},
    {21, "A51 Infiltration (Agent): Make contact with CI spy"},
    {22, "A51 Rescue (Agent): Obtain and use lab technician disguise"},
    {23, "A51 Rescue (Agent): Gain access to autopsy lab"},
    {24, "A51 Rescue (Agent): Rescue the crash Survivor"},
    {25, "A51 Escape (Agent): Rendezvous with CI spy"},
    {26, "A51 Escape (Agent): Locate secret hangar"},
    {27, "A51 Escape (Agent): Escape from Area 51"},
    {28, "Air Base (Agent): Obtain disguise and enter base"},
    {29, "Air Base (Agent): Subvert security monitoring system"},
    {30, "Air Base (Agent): Board Air Force One"},
    {31, "Air Force One (Agent): Locate President"},
    {32, "Air Force One (Agent): Get President to escape capsule"},
    {33, "Air Force One (Agent): Detach UFO from Air Force One"},
    {34, "Crash Site (Agent): Activate distress beacon"},
    {35, "Crash Site (Agent): Retire Presidential clone"},
    {36, "Crash Site (Agent): Locate and rescue President"},
    {37, "Pelagic II (Agent): Disable primary power source"},
    {38, "Pelagic II (Agent): Deactivate GPS and autopilot"},
    {39, "Pelagic II (Agent): Rendezvous and escape with Elvis"},
    {40, "Deep Sea (Agent): Reactivate teleportals"},
    {41, "Deep Sea (Agent): Disable Cetan megaweapon"},
    {42, "Deep Sea (Agent): Escape from Cetan ship"},
    {43, "CI Defense (Agent): Release hostages"},
    {44, "CI Defense (Agent): Retrieve experimental weapon"},
    {45, "CI Defense (Agent): Deactivate bomb"},
    {46, "Attack Ship (Agent): Disable shield system"},
    {47, "Attack Ship (Agent): Access navigational systems"},
    {48, "Attack Ship (Agent): Gain control of bridge"},
    {49, "Skedar Ruins (Agent): Identify temple targets"},
    {50, "Skedar Ruins (Agent): Activate bridge"},
    {51, "Skedar Ruins (Agent): Assassinate Skedar leader"},
    {52, "Mr. Blonde's Revenge (Agent): Locate and escort Cassandra to helipad"},
    {55, "Maian SOS (Agent): Activate distress signal"},
    {58, "WAR! (Agent): Kill Skedar King"},
    {61, "The Duel (Agent): Defeat dataDyne guard"},
    {62, "dD Defection (Special Agent): Disable internal security hub"},
    {63, "dD Defection (Special Agent): Obtain keycode necklace"},
    {64, "dD Defection (Special Agent): Disable external comms hub"},
    {65, "dD Defection (Special Agent): Gain entrance to laboratory"},
    {66, "dD Investigation (Special Agent): Holograph radioactive isotope"},
    {67, "dD Investigation (Special Agent): Start security maintenance cycle"},
    {68, "dD Investigation (Special Agent): Shut down experiments"},
    {69, "dD Investigation (Special Agent): Locate Dr. Caroll"},
    {70, "dD Extraction (Special Agent): Access foyer elevator"},
    {71, "dD Extraction (Special Agent): Destroy dataDyne hovercopter"},
    {72, "dD Extraction (Special Agent): Defeat Cassandra's bodyguards"},
    {73, "dD Extraction (Special Agent): Rendezvous at helipad"},
    {74, "Carrington Villa (Special Agent): Save the negotiator"},
    {75, "Carrington Villa (Special Agent): Eliminate rooftop snipers"},
    {76, "Carrington Villa (Special Agent): Activate wind generator"},
    {77, "Carrington Villa (Special Agent): Rescue Carrington"},
    {78, "Chicago (Special Agent): Retrieve drop point equipment"},
    {79, "Chicago (Special Agent): Prepare escape point"},
    {80, "Chicago (Special Agent): Create vehicular diversion"},
    {81, "Chicago (Special Agent): Gain entry to G5 Building"},
    {82, "G5 Building (Special Agent): Deactivate laser grid systems"},
    {83, "G5 Building (Special Agent): Holograph meeting conspirators"},
    {84, "G5 Building (Special Agent): Retrieve Dr. Caroll backup from safe"},
    {85, "G5 Building (Special Agent): Exit building"},
    {86, "A51 Infiltration (Special Agent): Shut down air intercept radar"},
    {87, "A51 Infiltration (Special Agent): Plant comms device on antenna"},
    {88, "A51 Infiltration (Special Agent): Gain access to hangar lift"},
    {89, "A51 Infiltration (Special Agent): Make contact with CI spy"},
    {90, "A51 Rescue (Special Agent): Locate conspiracy evidence"},
    {91, "A51 Rescue (Special Agent): Obtain and use lab technician disguise"},
    {92, "A51 Rescue (Special Agent): Gain access to autospy lab"},
    {93, "A51 Rescue (Special Agent): Rescue the crash Survivor"},
    {94, "A51 Escape (Special Agent): Rendezvous with CI spy"},
    {95, "A51 Escape (Special Agent): Locate secret hangar"},
    {96, "A51 Escape (Special Agent): Revive Maian Bodyguard"},
    {97, "A51 Escape (Special Agent): Escape from Area 51"},
    {98, "Air Base (Special Agent): Obtain disguise and enter base"},
    {99, "Air Base (Special Agent): Check in equipment"},
    {100, "Air Base (Special Agent): Subvert security monitoring system"},
    {101, "Air Base (Special Agent): Board Air Force One"},
    {102, "Air Force One (Special Agent): Locate and retrieve equipment"},
    {103, "Air Force One (Special Agent): Locate President"},
    {104, "Air Force One (Special Agent): Get President to escape capsule"},
    {105, "Air Force One (Special Agent): Detach UFO from Air Force One"},
    {106, "Crash Site (Special Agent): Retrieve Presidential medical scanner"},
    {107, "Crash Site (Special Agent): Activate distress beacon"},
    {108, "Crash Site (Special Agent): Retire Presidential clone"},
    {109, "Crash Site (Special Agent): Locate and rescue President"},
    {110, "Pelagic II (Special Agent): Disable primary power source"},
    {111, "Pelagic II (Special Agent): Deactivate GPS and autopilot"},
    {112, "Pelagic II (Special Agent): Activate Moon Pool lift"},
    {113, "Pelagic II (Special Agent): Rendezvous and escape with Elvis"},
    {114, "Deep Sea (Special Agent): Reactivate teleportals"},
    {115, "Deep Sea (Special Agent): Disable Cetan megaweapon"},
    {116, "Deep Sea (Special Agent): Secure control room"},
    {117, "Deep Sea (Special Agent): Escape from Cetan ship"},
    {118, "CI Defense (Special Agent): Reactivate automatic defenses"},
    {119, "CI Defense (Special Agent): Release hostages"},
    {120, "CI Defense (Special Agent): Retrieve experimental weapon"},
    {121, "CI Defense (Special Agent): Deactivate bomb"},
    {122, "Attack Ship (Special Agent): Disable shield system"},
    {123, "Attack Ship (Special Agent): Access navigational systems"},
    {124, "Attack Ship (Special Agent): Sabotage engine systems"},
    {125, "Attack Ship (Special Agent): Gain control of bridge"},
    {126, "Skedar Ruins (Special Agent): Identify temple targets"},
    {127, "Skedar Ruins (Special Agent): Activate bridge"},
    {128, "Skedar Ruins (Special Agent): Gain access to Inner Sanctum"},
    {129, "Skedar Ruins (Special Agent): Assassinate Skedar leader"},
    {130, "Mr. Blonde's Revenge (Special Agent): Plant explosive device in lab lift"},
    {131, "Mr. Blonde's Revenge (Special Agent): Locate and escort Cassandra to helipad"},
    {134, "Maian SOS (Special Agent): Sabotage enemy medical experiment"},
    {135, "Maian SOS (Special Agent): Activate distress signal"},
    {138, "WAR! (Special Agent): Kill Skedar King"},
    {139, "WAR! (Special Agent): Kill Skedar King 2"},
    {142, "The Duel (Special Agent): Defeat dataDyne guard"},
    {143, "The Duel (Special Agent): Defeat Jonathan Dark"},
    {144, "dD Defection (Perfect Agent): Disable internal security hub"},
    {145, "dD Defection (Perfect Agent): Obtain keycode necklace"},
    {146, "dD Defection (Perfect Agent): Download project files"},
    {147, "dD Defection (Perfect Agent): Disable external comms hub"},
    {148, "dD Defection (Perfect Agent): Gain entrance to laboratory"},
    {149, "dD Investigation (Perfect Agent): Holograph radioactive isotope"},
    {150, "dD Investigation (Perfect Agent): Start security maintenance cycle"},
    {151, "dD Investigation (Perfect Agent): Shut down experiments"},
    {152, "dD Investigation (Perfect Agent): Obtain experimental technologies"},
    {153, "dD Investigation (Perfect Agent): Locate Dr. Caroll"},
    {154, "dD Extraction (Perfect Agent): Access foyer elevator"},
    {155, "dD Extraction (Perfect Agent): Reactivate office elevator"},
    {156, "dD Extraction (Perfect Agent): Destroy dataDyne hovercopter"},
    {157, "dD Extraction (Perfect Agent): Defeat Cassandra's bodyguards"},
    {158, "dD Extraction (Perfect Agent): Rendezvous at helipad"},
    {159, "Carrington Villa (Perfect Agent): Eliminate rooftop snipers"},
    {160, "Carrington Villa (Perfect Agent): Activate wind generator"},
    {161, "Carrington Villa (Perfect Agent): Locate and eliminate dataDyne hackers"},
    {162, "Carrington Villa (Perfect Agent): Capture dataDyne guard"},
    {163, "Carrington Villa (Perfect Agent): Rescue Carrington"},
    {164, "Chicago (Perfect Agent): Retrieve drop point equipment"},
    {165, "Chicago (Perfect Agent): Attach tracer to limousine"},
    {166, "Chicago (Perfect Agent): Prepare escape route"},
    {167, "Chicago (Perfect Agent): Create vehicular diversion"},
    {168, "Chicago (Perfect Agent): Gain entry to G5 Building"},
    {169, "G5 Building (Perfect Agent): Disable damping field generator"},
    {170, "G5 Building (Perfect Agent): Deactivate laser grid systems"},
    {171, "G5 Building (Perfect Agent): Holograph meeting conspirators"},
    {172, "G5 Building (Perfect Agent): Retrieve Dr. Caroll backup from safe"},
    {173, "G5 Building (Perfect Agent): Exit building"},
    {174, "A51 Infiltration (Perfect Agent): Shut down air intercept radar"},
    {175, "A51 Infiltration (Perfect Agent): Plant comms device on antenna"},
    {176, "A51 Infiltration (Perfect Agent): Disable all robot interceptors"},
    {177, "A51 Infiltration (Perfect Agent): Gain access to hangar lift"},
    {178, "A51 Infiltration (Perfect Agent): Make contact with CI spy"},
    {179, "A51 Rescue (Perfect Agent): Destroy computer records"},
    {180, "A51 Rescue (Perfect Agent): Locate conspiracy evidence"},
    {181, "A51 Rescue (Perfect Agent): Obtain and use lab technician disguise"},
    {182, "A51 Rescue (Perfect Agent): Gain access to autospy lab"},
    {183, "A51 Rescue (Perfect Agent): Rescue the crash Survivor"},
    {184, "A51 Escape (Perfect Agent): Locate alien tech medpack"},
    {185, "A51 Escape (Perfect Agent): Rendezvous with CI spy"},
    {186, "A51 Escape (Perfect Agent): Locate secret hangar"},
    {187, "A51 Escape (Perfect Agent): Revive Maian Bodyguard"},
    {188, "A51 Escape (Perfect Agent): Escape from Area 51"},
    {189, "Air Base (Perfect Agent): Obtain disguise and enter base"},
    {190, "Air Base (Perfect Agent): Check in equipment"},
    {191, "Air Base (Perfect Agent): Subvert security monitoring system"},
    {192, "Air Base (Perfect Agent): Obtain flight plans from safe"},
    {193, "Air Base (Perfect Agent): Board Air Force One"},
    {194, "Air Force One (Perfect Agent): Locate and retrieve equipment"},
    {195, "Air Force One (Perfect Agent): Locate President"},
    {196, "Air Force One (Perfect Agent): Get President to escape capsule"},
    {197, "Air Force One (Perfect Agent): Secure Air Force One flight path"},
    {198, "Air Force One (Perfect Agent): Detach UFO from Air Force One"},
    {199, "Crash Site (Perfect Agent): Retrieve Presidential medical scanner"},
    {200, "Crash Site (Perfect Agent): Activate distress beacon"},
    {201, "Crash Site (Perfect Agent): Shut down enemy jamming device"},
    {202, "Crash Site (Perfect Agent): Retire Presidential clone"},
    {203, "Crash Site (Perfect Agent): Locate and rescue President"},
    {204, "Pelagic II (Perfect Agent): Disable primary power source"},
    {205, "Pelagic II (Perfect Agent): Secure laboratories and research data"},
    {206, "Pelagic II (Perfect Agent): Deactivate GPS and autopilot"},
    {207, "Pelagic II (Perfect Agent): Activate Moon Pool lift"},
    {208, "Pelagic II (Perfect Agent): Rendezvous and escape with Elvis"},
    {209, "Deep Sea (Perfect Agent): Reactivate teleportals"},
    {210, "Deep Sea (Perfect Agent): Disable Cetan megaweapon"},
    {211, "Deep Sea (Perfect Agent): Secure control room"},
    {212, "Deep Sea (Perfect Agent): Restore Dr. Caroll's personality"},
    {213, "Deep Sea (Perfect Agent): Escape from Cetan ship"},
    {214, "CI Defense (Perfect Agent): Reactivate automatic defenses"},
    {215, "CI Defense (Perfect Agent): Release hostages"},
    {216, "CI Defense (Perfect Agent): Retrieve experimental weapon"},
    {217, "CI Defense (Perfect Agent): Destroy sensitive information"},
    {218, "CI Defense (Perfect Agent): Deactivate bomb"},
    {219, "Attack Ship (Perfect Agent): Disable shield system"},
    {220, "Attack Ship (Perfect Agent): Open hangar doors"},
    {221, "Attack Ship (Perfect Agent): Access navigational systems"},
    {222, "Attack Ship (Perfect Agent): Sabotage engine systems"},
    {223, "Attack Ship (Perfect Agent): Gain control of bridge"},
    {224, "Skedar Ruins (Perfect Agent): Identify temple targets"},
    {225, "Skedar Ruins (Perfect Agent): Activate bridge"},
    {226, "Skedar Ruins (Perfect Agent): Gain access to Inner Sanctum"},
    {227, "Skedar Ruins (Perfect Agent): Destroy secret Skedar army"},
    {228, "Skedar Ruins (Perfect Agent): Assassinate Skedar leader"},
    {229, "Mr. Blonde's Revenge (Perfect Agent): Plant explosive device in lab lift"},
    {230, "Mr. Blonde's Revenge (Perfect Agent): Eliminate dataDyne Captain"},
    {231, "Mr. Blonde's Revenge (Perfect Agent): Locate and escort Cassandra to helipad"},
    {234, "Maian SOS (Perfect Agent): Sabotage enemy medical experiment"},
    {235, "Maian SOS (Perfect Agent): Destroy captured Maian saucer"},
    {236, "Maian SOS (Perfect Agent): Activate distress signal"},
    {239, "WAR! (Perfect Agent): Kill Skedar King"},
    {240, "WAR! (Perfect Agent): Kill Skedar King 2"},
    {241, "WAR! (Perfect Agent): Kill Skedar King 3"},
    {244, "The Duel (Perfect Agent): Defeat dataDyne guard"},
    {245, "The Duel (Perfect Agent): Defeat Jonathan Dark"},
    {246, "The Duel (Perfect Agent): Defeat Trent Easton"},
    {247, "Complete: dD Defection (Agent)"},
    {248, "Complete: dD Defection (Special Agent)"},
    {249, "Complete: dD Defection (Perfect Agent)"},
    {250, "Complete: dD Investigation (Agent)"},
    {251, "Complete: dD Investigation (Special Agent)"},
    {252, "Complete: dD Investigation (Perfect Agent)"},
    {253, "Complete: dD Extraction (Agent)"},
    {254, "Complete: dD Extraction (Special Agent)"},
    {255, "Complete: dD Extraction (Perfect Agent)"},
    {256, "Complete: Carrington Villa (Agent)"},
    {257, "Complete: Carrington Villa (Special Agent)"},
    {258, "Complete: Carrington Villa (Perfect Agent)"},
    {259, "Complete: Chicago (Agent)"},
    {260, "Complete: Chicago (Special Agent)"},
    {261, "Complete: Chicago (Perfect Agent)"},
    {262, "Complete: G5 Building (Agent)"},
    {263, "Complete: G5 Building (Special Agent)"},
    {264, "Complete: G5 Building (Perfect Agent)"},
    {265, "Complete: A51 Infiltration (Agent)"},
    {266, "Complete: A51 Infiltration (Special Agent)"},
    {267, "Complete: A51 Infiltration (Perfect Agent)"},
    {268, "Complete: A51 Rescue (Agent)"},
    {269, "Complete: A51 Rescue (Special Agent)"},
    {270, "Complete: A51 Rescue (Perfect Agent)"},
    {271, "Complete: A51 Escape (Agent)"},
    {272, "Complete: A51 Escape (Special Agent)"},
    {273, "Complete: A51 Escape (Perfect Agent)"},
    {274, "Complete: Air Base (Agent)"},
    {275, "Complete: Air Base (Special Agent)"},
    {276, "Complete: Air Base (Perfect Agent)"},
    {277, "Complete: Air Force One (Agent)"},
    {278, "Complete: Air Force One (Special Agent)"},
    {279, "Complete: Air Force One (Perfect Agent)"},
    {280, "Complete: Crash Site (Agent)"},
    {281, "Complete: Crash Site (Special Agent)"},
    {282, "Complete: Crash Site (Perfect Agent)"},
    {283, "Complete: Pelagic II (Agent)"},
    {284, "Complete: Pelagic II (Special Agent)"},
    {285, "Complete: Pelagic II (Perfect Agent)"},
    {286, "Complete: Deep Sea (Agent)"},
    {287, "Complete: Deep Sea (Special Agent)"},
    {288, "Complete: Deep Sea (Perfect Agent)"},
    {289, "Complete: CI Defense (Agent)"},
    {290, "Complete: CI Defense (Special Agent)"},
    {291, "Complete: CI Defense (Perfect Agent)"},
    {292, "Complete: Attack Ship (Agent)"},
    {293, "Complete: Attack Ship (Special Agent)"},
    {294, "Complete: Attack Ship (Perfect Agent)"},
    {295, "Complete: Skedar Ruins (Agent)"},
    {296, "Complete: Skedar Ruins (Special Agent)"},
    {297, "Complete: Skedar Ruins (Perfect Agent)"},
    {298, "Complete: Mr. Blonde's Revenge (Agent)"},
    {299, "Complete: Mr. Blonde's Revenge (Special Agent)"},
    {300, "Complete: Mr. Blonde's Revenge (Perfect Agent)"},
    {301, "Complete: Maian SOS (Agent)"},
    {302, "Complete: Maian SOS (Special Agent)"},
    {303, "Complete: Maian SOS (Perfect Agent)"},
    {304, "Complete: WAR! (Agent)"},
    {305, "Complete: WAR! (Special Agent)"},
    {306, "Complete: WAR! (Perfect Agent)"},
    {307, "Complete: The Duel (Agent)"},
    {308, "Complete: The Duel (Special Agent)"},
    {309, "Complete: The Duel (Perfect Agent)"},
    {310, "Complete: Challenge 1"},
    {311, "Complete: Challenge 2"},
    {312, "Complete: Challenge 3"},
    {313, "Complete: Challenge 4"},
    {314, "Complete: Challenge 5"},
    {315, "Complete: Challenge 6"},
    {316, "Complete: Challenge 7"},
    {317, "Complete: Challenge 8"},
    {318, "Complete: Challenge 9"},
    {319, "Complete: Challenge 10"},
    {320, "Complete: Challenge 11"},
    {321, "Complete: Challenge 12"},
    {322, "Complete: Challenge 13"},
    {323, "Complete: Challenge 14"},
    {324, "Complete: Challenge 15"},
    {325, "Complete: Challenge 16"},
    {326, "Complete: Challenge 17"},
    {327, "Complete: Challenge 18"},
    {328, "Complete: Challenge 19"},
    {329, "Complete: Challenge 20"},
    {330, "Complete: Challenge 21"},
    {331, "Complete: Challenge 22"},
    {332, "Complete: Challenge 23"},
    {333, "Complete: Challenge 24"},
    {334, "Complete: Challenge 25"},
    {335, "Complete: Challenge 26"},
    {336, "Complete: Challenge 27"},
    {337, "Complete: Challenge 28"},
    {338, "Complete: Challenge 29"},
    {339, "Complete: Challenge 30"},
    {340, "Firing Range: Falcon 2 - Bronze"},
    {341, "Firing Range: Falcon 2 - Silver"},
    {342, "Firing Range: Falcon 2 - Gold"},
    {343, "Firing Range: Falcon 2 (Silencer) - Bronze"},
    {344, "Firing Range: Falcon 2 (Silencer) - Silver"},
    {345, "Firing Range: Falcon 2 (Silencer) - Gold"},
    {346, "Firing Range: Falcon 2 (Scope) - Bronze"},
    {347, "Firing Range: Falcon 2 (Scope) - Silver"},
    {348, "Firing Range: Falcon 2 (Scope) - Gold"},
    {349, "Firing Range: MagSec 4 - Bronze"},
    {350, "Firing Range: MagSec 4 - Silver"},
    {351, "Firing Range: MagSec 4 - Gold"},
    {352, "Firing Range: Mauler - Bronze"},
    {353, "Firing Range: Mauler - Silver"},
    {354, "Firing Range: Mauler - Gold"},
    {355, "Firing Range: Phoenix - Bronze"},
    {356, "Firing Range: Phoenix - Silver"},
    {357, "Firing Range: Phoenix - Gold"},
    {358, "Firing Range: DY357 Magnum - Bronze"},
    {359, "Firing Range: DY357 Magnum - Silver"},
    {360, "Firing Range: DY357 Magnum - Gold"},
    {361, "Firing Range: DY357-LX - Bronze"},
    {362, "Firing Range: DY357-LX - Silver"},
    {363, "Firing Range: DY357-LX - Gold"},
    {364, "Firing Range: CMP150 - Bronze"},
    {365, "Firing Range: CMP150 - Silver"},
    {366, "Firing Range: CMP150 - Gold"},
    {367, "Firing Range: Cyclone - Bronze"},
    {368, "Firing Range: Cyclone - Silver"},
    {369, "Firing Range: Cyclone - Gold"},
    {370, "Firing Range: Callisto NTG - Bronze"},
    {371, "Firing Range: Callisto NTG - Silver"},
    {372, "Firing Range: Callisto NTG - Gold"},
    {373, "Firing Range: RC-P120 - Bronze"},
    {374, "Firing Range: RC-P120 - Silver"},
    {375, "Firing Range: RC-P120 - Gold"},
    {376, "Firing Range: Laptop Gun - Bronze"},
    {377, "Firing Range: Laptop Gun - Silver"},
    {378, "Firing Range: Laptop Gun - Gold"},
    {379, "Firing Range: Dragon - Bronze"},
    {380, "Firing Range: Dragon - Silver"},
    {381, "Firing Range: Dragon - Gold"},
    {382, "Firing Range: K7 Avenger - Bronze"},
    {383, "Firing Range: K7 Avenger - Silver"},
    {384, "Firing Range: K7 Avenger - Gold"},
    {385, "Firing Range: AR34 - Bronze"},
    {386, "Firing Range: AR34 - Silver"},
    {387, "Firing Range: AR34 - Gold"},
    {388, "Firing Range: SuperDragon - Bronze"},
    {389, "Firing Range: SuperDragon - Silver"},
    {390, "Firing Range: SuperDragon - Gold"},
    {391, "Firing Range: Shotgun - Bronze"},
    {392, "Firing Range: Shotgun - Silver"},
    {393, "Firing Range: Shotgun - Gold"},
    {394, "Firing Range: Reaper - Bronze"},
    {395, "Firing Range: Reaper - Silver"},
    {396, "Firing Range: Reaper - Gold"},
    {397, "Firing Range: Sniper Rifle - Bronze"},
    {398, "Firing Range: Sniper Rifle - Silver"},
    {399, "Firing Range: Sniper Rifle - Gold"},
    {400, "Firing Range: FarSight XR-20 - Bronze"},
    {401, "Firing Range: FarSight XR-20 - Silver"},
    {402, "Firing Range: FarSight XR-20 - Gold"},
    {403, "Firing Range: Devastator - Bronze"},
    {404, "Firing Range: Devastator - Silver"},
    {405, "Firing Range: Devastator - Gold"},
    {406, "Firing Range: Rocket Launcher - Bronze"},
    {407, "Firing Range: Rocket Launcher - Silver"},
    {408, "Firing Range: Rocket Launcher - Gold"},
    {409, "Firing Range: Slayer - Bronze"},
    {410, "Firing Range: Slayer - Silver"},
    {411, "Firing Range: Slayer - Gold"},
    {412, "Firing Range: Combat Knife - Bronze"},
    {413, "Firing Range: Combat Knife - Silver"},
    {414, "Firing Range: Combat Knife - Gold"},
    {415, "Firing Range: Crossbow - Bronze"},
    {416, "Firing Range: Crossbow - Silver"},
    {417, "Firing Range: Crossbow - Gold"},
    {418, "Firing Range: Tranquilizer - Bronze"},
    {419, "Firing Range: Tranquilizer - Silver"},
    {420, "Firing Range: Tranquilizer - Gold"},
    {421, "Firing Range: Laser - Bronze"},
    {422, "Firing Range: Laser - Silver"},
    {423, "Firing Range: Laser - Gold"},
    {424, "Firing Range: Grenade - Bronze"},
    {425, "Firing Range: Grenade - Silver"},
    {426, "Firing Range: Grenade - Gold"},
    // {427, "Firing Range: N-Bomb - Bronze"},
    // {428, "Firing Range: N-Bomb - Silver"},
    // {429, "Firing Range: N-Bomb - Gold"},
    {430, "Firing Range: Timed Mine - Bronze"},
    {431, "Firing Range: Timed Mine - Silver"},
    {432, "Firing Range: Timed Mine - Gold"},
    {433, "Firing Range: Proximity Mine - Bronze"},
    {434, "Firing Range: Proximity Mine - Silver"},
    {435, "Firing Range: Proximity Mine - Gold"},
    {436, "Firing Range: Remote Mine - Bronze"},
    {437, "Firing Range: Remote Mine - Silver"},
    {438, "Firing Range: Remote Mine - Gold"},
    {439, "Device Training: Data Uplink"},
    {440, "Device Training: ECM Mine"},
    {441, "Device Training: CamSpy"},
    {442, "Device Training: Night Vision"},
    {443, "Device Training: Door Decoder"},
    {444, "Device Training: R-Tracker"},
    {445, "Device Training: IR Scanner"},
    {446, "Device Training: X-Ray Scanner"},
    {447, "Device Training: Disguise"},
    {448, "Device Training: Cloaking Device"},
    {449, "Holotraining 1: Looking Around"},
    {450, "Holotraining 2: Movement 1"},
    {451, "Holotraining 3: Movement 2"},
    {452, "Holotraining 4: Unarmed Combat 1"},
    {453, "Holotraining 5: Unarmed Combat 2"},
    {454, "Holotraining 6: Live Combat 1"},
    {455, "Holotraining 7: Live Combat 2"},
    {456, "Cheat Unlock: Complete dD Defection"},
    {457, "Cheat Unlock: Complete dD Investigation"},
    {458, "Cheat Unlock: Complete dD Extraction"},
    {459, "Cheat Unlock: Complete Carrington Villa"},
    {460, "Cheat Unlock: Complete Chicago"},
    {461, "Cheat Unlock: Complete G5 Building"},
    {462, "Cheat Unlock: Complete A51 Infiltration"},
    {463, "Cheat Unlock: Complete A51 Rescue"},
    {464, "Cheat Unlock: Complete A51 Escape"},
    {465, "Cheat Unlock: Complete Air Base"},
    {466, "Cheat Unlock: Complete Air Force One"},
    {467, "Cheat Unlock: Complete Crash Site"},
    {468, "Cheat Unlock: Complete Pelagic II"},
    {469, "Cheat Unlock: Complete Deep Sea"},
    {470, "Cheat Unlock: Complete CI Defense"},
    {471, "Cheat Unlock: Complete Attack Ship"},
    {472, "Cheat Unlock: Complete Skedar Ruins"},
    {473, "Cheat Unlock: Complete dD Defection (Special Agent) in under 1:30"},
    {474, "Cheat Unlock: Complete dD Investigation (Perfect Agent) in under 6:30"},
    {475, "Cheat Unlock: Complete dD Extraction (Agent) in under 2:03"},
    {476, "Cheat Unlock: Complete Carrington Villa (Special Agent) in under 2:30"},
    {477, "Cheat Unlock: Complete Chicago (Perfect Agent) in under 2:00"},
    {478, "Cheat Unlock: Complete G5 Building (Agent) in under 1:40"},
    {479, "Cheat Unlock: Complete A51 Infiltration (Special Agent) in under 5:00"},
    {480, "Cheat Unlock: Complete A51 Rescue (Perfect Agent) in under 7:59"},
    {481, "Cheat Unlock: Complete A51 Escape (Agent) in under 3:50"},
    {482, "Cheat Unlock: Complete Air Base (Special Agent) in under 3:11"},
    {483, "Cheat Unlock: Complete Air Force One (Perfect Agent) in under 3:55"},
    {484, "Cheat Unlock: Complete Crash Site (Agent) in under 2:50"},
    {485, "Cheat Unlock: Complete Pelagic II (Special Agent) in under 7:07"},
    {486, "Cheat Unlock: Complete Deep Sea (Perfect Agent) in under 7:27"},
    {487, "Cheat Unlock: Complete CI Defense (Agent) in under 1:45"},
    {488, "Cheat Unlock: Complete Attack Ship (Special Agent) in under 5:17"},
    {489, "Cheat Unlock: Complete Skedar Ruins (Perfect Agent) in under 5:31"},
    {490, "Cheat Unlock: Get gold on Falcon 2, Falcon 2 (Silencer), and Falcon 2 (Scope)"},
    {491, "Cheat Unlock: Get gold on MagSec 4, Mauler, Phoenix, DY357 Magnum, and DY357-LX"},
    {492, "Cheat Unlock: Get gold on CMP150, Cyclone, Callisto NTG, and RC-P120"},
    {493, "Cheat Unlock: Get gold on Laptop Gun, Dragon, K7 Avenger, AR34, and SuperDragon"},
    {494, "Cheat Unlock: Get gold on Shotgun, Sniper Rifle, Rocket Launcher, and Slayer"},
    {495, "Cheat Unlock: Get gold on Timed Mine, Proximity Mine, and Remote Mine"},
    {496, "Cheat Unlock: Get gold on FarSight XR-20, Crossbow, Combat Knife, and Grenade"},
    {497, "Cheat Unlock: Get gold on Tranquilizer, Reaper, and Devastator"},
    {498, "Collect All Stars"},
    // {499, "Complete Challenges: Unused First Unlock"},
    {500, "Complete 1 Challenge: FarSight XR-20 Unlock"},
    {501, "Complete 7 Challenges: Tranquilizer Unlock"},
    {502, "Complete 4 Challenges: SuperDragon Unlock"},
    {503, "Complete 13 Challenges: Slayer Unlock"},
    {504, "Complete 3 Challenges: Falcon 2 (Silencer) Unlock"},
    {505, "Complete 8 Challenges: Falcon 2 (Scope) Unlock"},
    {506, "Complete 16 Challenges: Mauler Unlock"},
    {507, "Complete 14 Challenges: Phoenix Unlock"},
    {508, "Complete 20 Challenges: DY357-LX Unlock"},
    {509, "Complete 17 Challenges: Callisto NTG Unlock"},
    {510, "Complete 5 Challenges: Laptop Gun Unlock"},
    // {511, "Complete Challenges: K7 Avenger Unlock"},
    {512, "Complete 19 Challenges: RC-P120 Unlock"},
    {513, "Complete 2 Challenges: Shotgun Unlock"},
    {514, "Complete 9 Challenges: Reaper Unlock"},
    {515, "Complete 11 Challenges: Devastator Unlock"},
    {516, "Complete 18 Challenges: Crossbow Unlock"},
    {517, "Complete 21 Challenges: N-Bomb Unlock"},
    {518, "Complete 12 Challenges: Proximity Mine Unlock"},
    {519, "Complete 6 Challenges: Remote Mine Unlock"},
    // {520, "Complete Challenges: X-Ray Scanner Unlock"},
    // {521, "Complete Challenges: Shield Unlock"},
    {522, "Complete 10 Challenges: Cloaking Device Unlock"},
    {523, "Complete 15 Challenges: Combat Boost Unlock"},
    {524, "Complete 7 Challenges: Hard Bot Difficulty Unlock"},
    {525, "Complete 12 Challenges: Perfect Bot Difficulty Unlock"},
    // {526, "Complete Challenges: Unused 1B Unlock"},
    {527, "Complete 22 Challenges: Dark Bot Difficulty Unlock"},
    {528, "Complete 8 Challenges: Slow Motion Unlock"},
    {529, "Complete 3 Challenges: One-Hit Kills Unlock"},
    // {530, "Complete Challenges: King of the Hill Unlock"},
    {531, "Complete 2 Challenges: Hold the Briefcase Unlock"},
    {532, "Complete 4 Challenges: Capture the Case Unlock"},
    // {533, "Complete Challenges: Unused 22 Unlock"},
    {534, "Complete 17 Challenges: Car Park Unlock"},
    {535, "Complete 1 Challenge: Complex Unlock"},
    {536, "Complete 3 Challenges: Warehouse Unlock"},
    {537, "Complete 5 Challenges: Ravine Unlock"},
    {538, "Complete 6 Challenges: Temple Unlock"},
    {539, "Complete 9 Challenges: G5 Building Unlock"},
    {540, "Complete 11 Challenges: Grid Unlock"},
    {541, "Complete 12 Challenges: Felicity Unlock"},
    {542, "Complete 14 Challenges: Villa Unlock"},
    {543, "Complete 16 Challenges: Sewers Unlock"},
    {544, "Complete 22 Challenges: Ruins Unlock"},
    {545, "Complete 18 Challenges: Base Unlock"},
    // {546, "Complete Challenges: Unused 2F Unlock"},
    {547, "Complete 20 Challenges: Fortress Unlock"},
    // {548, "Complete Challenges: Unused 31 Unlock"},
    {549, "Complete 1 Challenge: dataDyne Female Guard Unlock"},
    {550, "Complete 2 Challenges: Office Suit and Office Casual Unlock"},
    {551, "Complete 4 Challenges: Carrington Villa Outfits Unlock"},
    {552, "Complete 5 Challenges: Trent Unlock"},
    {553, "Complete 5 Challenges: NSA Lackey Unlock"},
    {554, "Complete 6 Challenges: G5 Building Outfits Unlock"},
    {555, "Complete 7 Challenges: Mr. Blonde Unlock"},
    {556, "Complete 9 Challenges: CIA Agent and FBI Agent Unlock"},
    {557, "Complete 10 Challenges: A51 Infiltration Outfits Unlock"},
    {558, "Complete 11 Challenges: Lab Technician Outfits Unlock"},
    {559, "Complete 12 Challenges: Biotechnician Unlock"},
    {560, "Complete 14 Challenges: Elvis and Maian Soldier Unlock"},
    {561, "Complete 17 Challenges: Alaskan Guard Unlock"},
    {562, "Complete 16 Challenges: Air Force One Outfits Unlock"},
    {563, "Complete 7 Challenges: 8 Bots and Dinner Jacket Outfits Unlock"},
    {564, "Complete 18 Challenges: Formal Outfits and President Unlock"},
    {565, "Complete 19 Challenges: President's Clone Unlock"},
    {566, "Complete 18 Challenges: Presidential Security Unlock"},
    {567, "Complete 19 Challenges: NSA Bodyguard Unlock"},
    {568, "Complete 24 Challenges: Pelagic II Outfits Unlock"},
    {569, "Complete 8 Challenges: Joanna Trench Unlock"},
    // {570, "Complete Challenges: Unused Jo Snow Unlock"},
    // {571, "Complete Challenges: Unused 48 Unlock"},
    // {572, "Complete Challenges: Unused 49 Unlock"},
    {573, "Complete 17 Challenges: Joanna Arctic Unlock"},
    // {574, "Complete Challenges: Unused 4B Unlock"},
    // {575, "Complete Challenges: Jonathan Unlock"},
    {576, "Complete 12 Challenges: Pop a Cap Unlock"},
    {577, "Complete 6 Challenges: Hacker Central Unlock"},
    // {578, "Complete Challenges: Laser Unlock"},
    {579, "Complete G5 Building (Agent): Bottom Exit"},
    {580, "Complete G5 Building (Agent): Upper Exit"},
    {581, "Complete G5 Building (Special Agent): Bottom Exit"},
    {582, "Complete G5 Building (Special Agent): Upper Exit"},
    {583, "Complete G5 Building (Perfect Agent): Bottom Exit"},
    {584, "Complete G5 Building (Perfect Agent): Upper Exit"},
    {585, "Complete A51 Escape (Agent): UFO Escape"},
    {586, "Complete A51 Escape (Agent): Alternate Escape"},
    {587, "Complete A51 Escape (Special Agent): UFO Escape"},
    {588, "Complete A51 Escape (Special Agent): Alternate Escape"},
    {589, "Complete A51 Escape (Perfect Agent): UFO Escape"},
    {590, "Complete A51 Escape (Perfect Agent): Alternate Escape"},
    {591, "Complete Air Base (Agent): Shuttle Exit"},
    {592, "Complete Air Base (Agent): Ladder Exit"},
    {593, "Complete Air Base (Special Agent): Shuttle Exit"},
    {594, "Complete Air Base (Special Agent): Ladder Exit"},
    {595, "Complete Air Base (Perfect Agent): Shuttle Exit"},
    {596, "Complete Air Base (Perfect Agent): Ladder Exit"},
    {2010, "dD Defection (Agent/Special): 3F Shield"},
    {2033, "dD Defection: 2F double Falcon 2 (silencer)"},
    {2466, "dD Defection: 2F Laptop Gun"},
    {2468, "dD Defection: 2F Falcon 2 (silencer) (on right)"},
    {2469, "dD Defection: 2F Falcon 2 (silencer) (on left)"},
    {2470, "dD Defection: 3F tiny ammo box (on corner desk)"},
    {2471, "dD Defection: 3F tiny ammo box (on table near couch)"},
    {2472, "dD Defection: 2F tiny ammo box (on desk across the stairs)"},
    {2473, "dD Defection: 2F tiny ammo box (on desk across the elevator)"},
    {2474, "dD Defection: 2F Falcon 2 (silencer) (on desk)"},
    {2475, "dD Defection: 2F tiny ammo box (under stairs)"},
    {2605, "dD Defection: 1F CMP150 (on right of front desk)"},
    {2606, "dD Defection: 1F CMP150 (on left of front desk)"},
    {2607, "dD Defection (Agent): 1F Shield"},
    {4625, "dD Investigation: ammo box (front of room above the K7 Avenger)"},
    {4626, "dD Investigation: ammo box (back of room above the K7 Avenger)"},
    {4627, "dD Investigation: ammo box (front of room with one scientist)"},
    {4628, "dD Investigation: ammo box (back of room with one scientist)"},
    {4629, "dD Investigation: ammo box (front of Night Vision room)"},
    {4630, "dD Investigation: ammo box (back of Night Vision room)"},
    {4631, "dD Investigation: ammo box (front of room near two scientists)"},
    {4632, "dD Investigation: ammo box (back of room near two scientists)"},
    {4633, "dD Investigation: CMP150 (on front of table)"},
    {4634, "dD Investigation: CMP150 (on back of table)"},
    {4635, "dD Investigation: CMP150 (left of secret weapons compartment)"},
    {4636, "dD Investigation: CMP150 (right of secret weapons compartment)"},
    {4637, "dD Investigation: Proximity Mine (in radioactive room)"},
    {4638, "dD Investigation (Agent): Shield (on crate)"},
    {4639, "dD Investigation (Agent/Special): Shield (behind the glass)"},
    {6005, "dD Extraction: 1F DY357 Magnum (from fifth guard)"},
    {6120, "dD Extraction (Agent): 2F Shield"},
    {6452, "dD Extraction: 4F Rocket Launcher"},
    {6466, "dD Extraction: 4F Grenade (on Cassandra's desk)"},
    {6467, "dD Extraction: 4F Dragon (in hidden room in Cassandra's office)"},
    {6516, "dD Extraction: Rocket ammo box (on left)"},
    {6519, "dD Extraction: Rocket ammo box (on right)"},
    {8000, "Carrington Villa: Devastator (in helipad crate)"},
    {8001, "Carrington Villa: 1st ammo box (in crate on observatory path)"},
    {8002, "Carrington Villa: 2nd ammo box (in crate on observatory path)"},
    {8003, "Carrington Villa: 3rd ammo box (in crate on observatory path)"},
    {8004, "Carrington Villa: 4th ammo box (in crate on observatory path)"},
    {8005, "Carrington Villa: 5th ammo box (in crate on observatory path)"},
    {8006, "Carrington Villa: 6th ammo box (in crate on observatory path)"},
    {8007, "Carrington Villa: 7th ammo box (in crate on observatory path)"},
    {8008, "Carrington Villa: 8th ammo box (in crate on observatory path)"},
    {8009, "Carrington Villa: 9th ammo box (in crate on observatory path)"},
    {8085, "Carrington Villa (Perfect Agent): Sniper Rifle (in the bathroom)"},
    {8410, "Carrington Villa: double CMP150 (from sniper near the helipad)"},
    {8568, "Carrington Villa (Agent): Shield (on helipad crate)"},
    {8569, "Carrington Villa (Agent): Shield (in the bathroom)"},
    {10000, "Chicago: BombSpy (in the dumpster)"},
    {10287, "Chicago: double Falcon 2 (scope) (in the Pond Punk)"},
    {10289, "Chicago (Agent): Shield (near the taxi)"},
    {10290, "Chicago (Agent/Special): Shield (under stairs near Pond Punk)"},
    {12000, "G5 Building: Crossbow (after knocking out the second guard)"},
    {12086, "G5 Building (Agent/Special): Shield (on stairs to the upper exit)"},
    {12149, "G5 Building: N-Bomb (near the upper exit)"},
    {12150, "G5 Building (Agent): Shield (in room before the laser grids)"},
    {14052, "A51 Infiltration: Rocket Launcher (in mine field)"},
    {14053, "A51 Infiltration: double MagSec 4 (after placing comms rider)"},
    {14150, "A51 Infiltration (Agent): Shield (near hoverbike)"},
    {15381, "A51 Infiltration (Agent/Special): Shield (in the crawl space)"},
    {16004, "A51 Rescue (Agent): Shield (guard past first elevator)"},
    {16905, "A51 Rescue: Phoenix (past locked hangar door)"},
    {16987, "A51 Rescue: double Falcon 2 (silencer) (hidden in barrel)"},
    {17140, "A51 Rescue (Agent/Special): Shield (on desk near computer)"},
    {18036, "A51 Escape: double Falcon 2 (scope) (behind you at the start)"},
    {18040, "A51 Escape (Agent): Shield (dropped by biotechnician)"},
    {18895, "A51 Escape (Agent/Special): Shield (behind locked medical containment doors)"},
    {19383, "A51 Escape: Remote Mine (in first room with guards)"},
    {20017, "Air Base (Agent): Shield (dropped by NSA Lackey)"},
    {20018, "Air Base: double DY357 Magnum (after knocking out all NSA Lackeys)"},
    {20181, "Air Base: Proximity Mine (past the cave)"},
    {20214, "Air Base (Agent/Special): Shield (in the safe)"},
    {22203, "Air Force One: Cyclone (in room right of stairs)"},
    {22204, "Air Force One: Cyclone (in room left of stairs)"},
    {22363, "Air Force One (Agent/Special): Shield (in piano room)"},
    {22364, "Air Force One (Agent): Shield (in small kitchen)"},
    {24001, "Crash Site: DY357-LX (from disarming Trent)"},
    {24144, "Crash Site (Agent/Special): Shield (behind President's clone)"},
    {24262, "Crash Site (Agent): Shield (near the crashed UFO)"},
    {24263, "Crash Site: Proximity Mine (from Elvis before doing any objective)"},
    {26052, "Pelagic II: double Falcon 2 (silencer) (without triggering the alarm)"},
    {26541, "Pelagic II (Agent): Shield (on the helipad)"},
    {26542, "Pelagic II (Agent/Special): Shield (on the sub hangar crate)"},
    {28008, "Deep Sea: Proximity Mine (from guard in 2nd room with cloaked guards)"},
    {28018, "Deep Sea (Agent/Special): Shield (on the left path)"},
    {28026, "Deep Sea (Agent): Shield (dropped from guard)"},
    {28063, "Deep Sea: Shotgun (near Shield on the left path)"},
    {30000, "CI Defense: Devastator (dropped after saving most of the hostages)"},
    {30146, "CI Defense (Agent/Special): Basement Shield"},
    {30648, "CI Defense (Agent): 2F Shield"},
    {32045, "Attack Ship: double Mauler (dropped from Skedar in final room)"},
    {32051, "Attack Ship (Perfect Agent): De Vries' Necklace"},
    {32466, "Attack Ship: Slayer (in the room past green chambers)"},
    {32499, "Attack Ship (Agent/Special): Shield (on table)"},
    {34050, "Skedar Ruins: double Phoenix (near the gap)"},
    {34186, "Skedar Ruins (Agent/Special): Shield (area past the gap to the right)"},
    {34337, "Skedar Ruins (Agent): Shield (behind the fallen pillar)"},
    {36010, "Mr. Blonde's Revenge (Agent/Special): 3F Shield"},
    {36015, "Mr. Blonde's Revenge: 1F double CMP150 (from guard near bottom elevator)"},
    {36033, "Mr. Blonde's Revenge (Perfect Agent): double Falcon 2 (from dataDyne Captain)"},
    {36466, "Mr. Blonde's Revenge: 2F Laptop Gun"},
    {36468, "Mr. Blonde's Revenge: 2F Falcon 2 (on right)"},
    {36469, "Mr. Blonde's Revenge: 2F Falcon 2 (on left)"},
    {36470, "Mr. Blonde's Revenge: 3F tiny ammo box (on corner desk)"},
    {36471, "Mr. Blonde's Revenge: 3F tiny ammo box (on table near couch)"},
    {36472, "Mr. Blonde's Revenge: 2F tiny ammo box (on desk across the stairs)"},
    {36473, "Mr. Blonde's Revenge: 2F tiny ammo box (on desk across the elevator)"},
    {36474, "Mr. Blonde's Revenge: 2F Falcon 2 (on desk)"},
    {36475, "Mr. Blonde's Revenge: 2F tiny ammo box (under stairs)"},
    {36605, "Mr. Blonde's Revenge: 1F CMP150 (on right of front desk)"},
    {36606, "Mr. Blonde's Revenge: 1F CMP150 (on left of front desk)"},
    {36607, "Mr. Blonde's Revenge (Agent): 1F Shield"},
    {38011, "Maian SOS: double DY357-LX (from dual-wielding guard)"},
    {38919, "Maian SOS: Psychosis Gun (on desk near the start)"},
    {40291, "dD Central: Top Glass Railing (stairs between roof and 4F)"},
    {40292, "dD Central: Bottom Glass Railing (stairs between roof and 4F)"},
    {40284, "dD Central: Top Window (stairs between roof and 4F)"},
    {40283, "dD Central: Middle Window (stairs between roof and 4F)"},
    {40257, "dD Central: Bottom Window (stairs between roof and 4F)"},
    {40256, "dD Central: 4F Window 1"},
    {40240, "dD Central: 4F Window 2"},
    {40235, "dD Central: 4F Window 3"},
    {40231, "dD Central: 4F Window 4"},
    {40232, "dD Central: 4F Window 5"},
    {40226, "dD Central: 4F Window 6"},
    {40225, "dD Central: 4F Window 7"},
    {40247, "dD Central: 4F Window 8"},
    {40255, "dD Central: 4F Window 9"},
    {40297, "dD Central: 4F Glass Railing 1"},
    {40295, "dD Central: 4F Glass Railing 2"},
    {40296, "dD Central: 4F Glass Railing 3"},
    {40298, "dD Central: 4F Glass Railing 4"},
    {40280, "dD Central: Cassandra's Office Window (left)"},
    {40281, "dD Central: Cassandra's Office Window (middle)"},
    {40279, "dD Central: Cassandra's Office Window (right)"},
    {40282, "dD Central: Cassandra's Office Window (top)"},
    {40293, "dD Central: Top Glass Railing (stairs between 4F and 2F)"},
    {40294, "dD Central: Bottom Glass Railing (stairs between 4F and 2F)"},
    {40260, "dD Central: Top Window (stairs between 4F and 2F)"},
    {40258, "dD Central: Middle Window (stairs between 4F and 2F)"},
    {40259, "dD Central: Bottom Window (stairs between 4F and 2F)"},
    {40274, "dD Central: 3F Glass 1 (near elevator)"},
    {40276, "dD Central: 3F Glass 2 (near elevator)"},
    {40275, "dD Central: 3F Glass 3 (near elevator)"},
    {40254, "dD Central: 3F Window 1"},
    {40248, "dD Central: 3F Window 2"},
    {40224, "dD Central: 3F Window 3"},
    {40227, "dD Central: 3F Window 4"},
    {40233, "dD Central: 3F Window 5"},
    {40230, "dD Central: 3F Window 6"},
    {40236, "dD Central: 3F Window 7"},
    {40239, "dD Central: 3F Window 8"},
    {40241, "dD Central: 3F Window 9"},
    {40245, "dD Central: 3F Window 10"},
    {40244, "dD Central: 3F Window 11"},
    {40269, "dD Central: 3F Window 12"},
    {40270, "dD Central: 3F Window 13"},
    {40267, "dD Central: 3F Window 14"},
    {40268, "dD Central: 3F Window 15"},
    {40262, "dD Central: 3F Window 16"},
    {40251, "dD Central: 3F Window 17"},
    {40252, "dD Central: 3F Window 18"},
    {40273, "dD Central: 2F Glass 1 (near elevator)"},
    {40271, "dD Central: 2F Glass 2 (near elevator)"},
    {40272, "dD Central: 2F Glass 3 (near elevator)"},
    {40249, "dD Central: 2F Window 1"},
    {40223, "dD Central: 2F Window 2"},
    {40228, "dD Central: 2F Window 3"},
    {40234, "dD Central: 2F Window 4"},
    {40229, "dD Central: 2F Window 5"},
    {40237, "dD Central: 2F Window 6"},
    {40238, "dD Central: 2F Window 7"},
    {40242, "dD Central: 2F Window 8"},
    {40246, "dD Central: 2F Window 9"},
    {40243, "dD Central: 2F Window 10"},
    {40261, "dD Central: 2F Window 11"},
    {40263, "dD Central: 2F Window 12"},
    {40264, "dD Central: 2F Window 13"},
    {40265, "dD Central: 2F Window 14"},
    {40266, "dD Central: 2F Window 15"},
    {40250, "dD Central: 2F Window 16"},
    {40253, "dD Central: 2F Window 17"},
    {40287, "dD Central: Left Elevator Glass 1"},
    {40288, "dD Central: Left Elevator Glass 2"},
    {40289, "dD Central: Right Elevator Glass 1"},
    {40290, "dD Central: Right Elevator Glass 2"},
    {40584, "dD Central: 1F Left Elevator Glass 1"},
    {40589, "dD Central: 1F Left Elevator Glass 2"},
    {40591, "dD Central: 1F Left Elevator Glass 3"},
    {40588, "dD Central: 1F Right Elevator Glass 1"},
    {40590, "dD Central: 1F Right Elevator Glass 2"},
    {40592, "dD Central: 1F Right Elevator Glass 3"},
    {40585, "dD Central: 1F Glass Railing 1"},
    {40586, "dD Central: 1F Glass Railing 2"},
    {40587, "dD Central: 1F Glass Railing 3"},
    {40593, "dD Central: 1F Glass Railing 4"},
    {40594, "dD Central: 1F Glass Railing 5"},
    {42440, "dD Investigation: Glass Railing (near cleaning bot)"},
    {42350, "dD Investigation: Glass on door (near cleaning bot)"},
    {42435, "dD Investigation: Glass 1 (near computer)"},
    {42436, "dD Investigation: Glass 2 (near computer)"},
    {42448, "dD Investigation: Glass 1 (room with one scientist)"},
    {42449, "dD Investigation: Glass 2 (room with one scientist)"},
    {42450, "dD Investigation: Glass 3 (room with one scientist)"},
    {42451, "dD Investigation: Glass 4 (room with one scientist)"},
    {42452, "dD Investigation: Glass 5 (room with one scientist)"},
    {42453, "dD Investigation: Glass 6 (room with one scientist)"},
    {42454, "dD Investigation: Glass 7 (room with one scientist)"},
    {42455, "dD Investigation: Glass 8 (room with one scientist)"},
    {42461, "dD Investigation: Glass 1 (room with night vision)"},
    {42462, "dD Investigation: Glass 2 (room with night vision)"},
    {42463, "dD Investigation: Glass 3 (room with night vision)"},
    {42464, "dD Investigation: Glass 4 (room with night vision)"},
    {42465, "dD Investigation: Glass 5 (room with night vision)"},
    {42466, "dD Investigation: Glass 6 (room with night vision)"},
    {42467, "dD Investigation: Glass 7 (room with night vision)"},
    {42468, "dD Investigation: Glass 8 (room with night vision)"},
    {42456, "dD Investigation: Glass 1 (room near two scientists)"},
    {42457, "dD Investigation: Glass 2 (room near two scientists)"},
    {42458, "dD Investigation: Glass 3 (room near two scientists)"},
    {42459, "dD Investigation: Glass 4 (room near two scientists)"},
    {42447, "dD Investigation: Glass 1 (room with glass enclosure)"},
    {42446, "dD Investigation: Glass 2 (room with glass enclosure)"},
    {42445, "dD Investigation: Glass 3 (room with glass enclosure)"},
    {42391, "dD Investigation: Glass on door 1 (sector 3 door)"},
    {42392, "dD Investigation: Glass on door 2 (sector 3 door)"},
    {42441, "dD Investigation: Glass 1 (big room near the end)"},
    {42442, "dD Investigation: Glass 2 (big room near the end)"},
    {42443, "dD Investigation: Glass 3 (big room near the end)"},
    {42444, "dD Investigation: Glass 4 (big room near the end)"},
    {42469, "dD Investigation: Glass 1 (right glass pillar of big room)"},
    {42470, "dD Investigation: Glass 2 (right glass pillar of big room)"},
    {42471, "dD Investigation: Glass 3 (right glass pillar of big room)"},
    {42472, "dD Investigation: Glass 4 (right glass pillar of big room)"},
    {42473, "dD Investigation: Glass 5 (right glass pillar of big room)"},
    {42474, "dD Investigation: Glass 6 (right glass pillar of big room)"},
    {42475, "dD Investigation: Glass 7 (right glass pillar of big room)"},
    {42476, "dD Investigation: Glass 8 (right glass pillar of big room)"},
    {42485, "dD Investigation: Glass 1 (front left glass pillar of big room)"},
    {42486, "dD Investigation: Glass 2 (front left glass pillar of big room)"},
    {42487, "dD Investigation: Glass 3 (front left glass pillar of big room)"},
    {42488, "dD Investigation: Glass 4 (front left glass pillar of big room)"},
    {42489, "dD Investigation: Glass 5 (front left glass pillar of big room)"},
    {42490, "dD Investigation: Glass 6 (front left glass pillar of big room)"},
    {42491, "dD Investigation: Glass 7 (front left glass pillar of big room)"},
    {42492, "dD Investigation: Glass 8 (front left glass pillar of big room)"},
    {42477, "dD Investigation: Glass 1 (back left glass pillar of big room)"},
    {42478, "dD Investigation: Glass 2 (back left glass pillar of big room)"},
    {42479, "dD Investigation: Glass 3 (back left glass pillar of big room)"},
    {42480, "dD Investigation: Glass 4 (back left glass pillar of big room)"},
    {42481, "dD Investigation: Glass 5 (back left glass pillar of big room)"},
    {42482, "dD Investigation: Glass 6 (back left glass pillar of big room)"},
    {42483, "dD Investigation: Glass 7 (back left glass pillar of big room)"},
    {42484, "dD Investigation: Glass 8 (back left glass pillar of big room)"},
    {44240, "Carrington Villa: Glass Bottle 1"},
    {44239, "Carrington Villa: Glass Bottle 2"},
    {44238, "Carrington Villa: Glass Bottle 3"},
    {44233, "Carrington Villa: Glass Bottle 4"},
    {44234, "Carrington Villa: Glass Bottle 5"},
    {44232, "Carrington Villa: Glass Bottle 6"},
    {44230, "Carrington Villa: Glass Bottle 7"},
    {44235, "Carrington Villa: Glass Bottle 8"},
    {44229, "Carrington Villa: Glass Bottle 9"},
    {44231, "Carrington Villa: Glass Bottle 10"},
    {44236, "Carrington Villa: Glass Bottle 11"},
    {44237, "Carrington Villa: Glass Bottle 12"},
    {44244, "Carrington Villa: Glass Bottle 13"},
    {44241, "Carrington Villa: Glass Bottle 14"},
    {44242, "Carrington Villa: Glass Bottle 15"},
    {44243, "Carrington Villa: Glass Bottle 16"},
    {44245, "Carrington Villa: Glass Bottle 17"},
    {44246, "Carrington Villa: Glass Bottle 18"},
    {44247, "Carrington Villa: Glass Bottle 19"},
    {44248, "Carrington Villa: Glass Bottle 20"},
    {44250, "Carrington Villa: Glass Bottle 21"},
    {44249, "Carrington Villa: Glass Bottle 22"},
    {44251, "Carrington Villa: Glass Bottle 23"},
    {44252, "Carrington Villa: Glass Bottle 24"},
    {44253, "Carrington Villa: Glass Bottle 25"},
    {44254, "Carrington Villa: Glass Bottle 26"},
    {44255, "Carrington Villa: Glass Bottle 27"},
    {44256, "Carrington Villa: Glass Bottle 28"},
    {44257, "Carrington Villa: Glass Bottle 29"},
    {44258, "Carrington Villa: Glass Bottle 30"},
    {44259, "Carrington Villa: Glass Bottle 31"},
    {44260, "Carrington Villa: Glass Bottle 32"},
    {44261, "Carrington Villa: Glass Bottle 33"},
    {44262, "Carrington Villa: Glass Bottle 34"},
    {44263, "Carrington Villa: Glass Bottle 35"},
    {44264, "Carrington Villa: Glass Bottle 36"},
    {44276, "Carrington Villa: Glass Bottle 37"},
    {44275, "Carrington Villa: Glass Bottle 38"},
    {44274, "Carrington Villa: Glass Bottle 39"},
    {44269, "Carrington Villa: Glass Bottle 40"},
    {44270, "Carrington Villa: Glass Bottle 41"},
    {44268, "Carrington Villa: Glass Bottle 42"},
    {44266, "Carrington Villa: Glass Bottle 43"},
    {44271, "Carrington Villa: Glass Bottle 44"},
    {44265, "Carrington Villa: Glass Bottle 45"},
    {44267, "Carrington Villa: Glass Bottle 46"},
    {44272, "Carrington Villa: Glass Bottle 47"},
    {44273, "Carrington Villa: Glass Bottle 48"},
    {44280, "Carrington Villa: Glass Bottle 49"},
    {44277, "Carrington Villa: Glass Bottle 50"},
    {44278, "Carrington Villa: Glass Bottle 51"},
    {44279, "Carrington Villa: Glass Bottle 52"},
    {44281, "Carrington Villa: Glass Bottle 53"},
    {44282, "Carrington Villa: Glass Bottle 54"},
    {44297, "Carrington Villa: Glass Bottle 55"},
    {44291, "Carrington Villa: Glass Bottle 56"},
    {44296, "Carrington Villa: Glass Bottle 57"},
    {44289, "Carrington Villa: Glass Bottle 58"},
    {44290, "Carrington Villa: Glass Bottle 59"},
    {44295, "Carrington Villa: Glass Bottle 60"},
    {44292, "Carrington Villa: Glass Bottle 61"},
    {44294, "Carrington Villa: Glass Bottle 62"},
    {44293, "Carrington Villa: Glass Bottle 63"},
    {44298, "Carrington Villa: Glass Bottle 64"},
    {44299, "Carrington Villa: Glass Bottle 65"},
    {44300, "Carrington Villa: Glass Bottle 66"},
    {44288, "Carrington Villa: Glass Bottle 67"},
    {44287, "Carrington Villa: Glass Bottle 68"},
    {44285, "Carrington Villa: Glass Bottle 69"},
    {44284, "Carrington Villa: Glass Bottle 70"},
    {44283, "Carrington Villa: Glass Bottle 71"},
    {44286, "Carrington Villa: Glass Bottle 72"},
    {44325, "Carrington Villa: Glass Bottle 73"},
    {44326, "Carrington Villa: Glass Bottle 74"},
    {44327, "Carrington Villa: Glass Bottle 75"},
    {44328, "Carrington Villa: Glass Bottle 76"},
    {44329, "Carrington Villa: Glass Bottle 77"},
    {44330, "Carrington Villa: Glass Bottle 78"},
    {44331, "Carrington Villa: Glass Bottle 79"},
    {44332, "Carrington Villa: Glass Bottle 80"},
    {44333, "Carrington Villa: Glass Bottle 81"},
    {44334, "Carrington Villa: Glass Bottle 82"},
    {44335, "Carrington Villa: Glass Bottle 83"},
    {44319, "Carrington Villa: Glass Bottle 84"},
    {44320, "Carrington Villa: Glass Bottle 85"},
    {44321, "Carrington Villa: Glass Bottle 86"},
    {44322, "Carrington Villa: Glass Bottle 87"},
    {44323, "Carrington Villa: Glass Bottle 88"},
    {44324, "Carrington Villa: Glass Bottle 89"},
    {44318, "Carrington Villa: Glass Bottle 90"},
    {44317, "Carrington Villa: Glass Bottle 91"},
    {44316, "Carrington Villa: Glass Bottle 92"},
    {44311, "Carrington Villa: Glass Bottle 93"},
    {44312, "Carrington Villa: Glass Bottle 94"},
    {44310, "Carrington Villa: Glass Bottle 95"},
    {44313, "Carrington Villa: Glass Bottle 96"},
    {44308, "Carrington Villa: Glass Bottle 97"},
    {44307, "Carrington Villa: Glass Bottle 98"},
    {44314, "Carrington Villa: Glass Bottle 99"},
    {44309, "Carrington Villa: Glass Bottle 100"},
    {44315, "Carrington Villa: Glass Bottle 101"},
    {44304, "Carrington Villa: Glass Bottle 102"},
    {44301, "Carrington Villa: Glass Bottle 103"},
    {44302, "Carrington Villa: Glass Bottle 104"},
    {44303, "Carrington Villa: Glass Bottle 105"},
    {44305, "Carrington Villa: Glass Bottle 106"},
    {44306, "Carrington Villa: Glass Bottle 107"},
    {46291, "Chicago: Glass 1 (above stacked barrels)"},
    {46292, "Chicago: Glass 2 (above stacked barrels)"},
    {46293, "Chicago: Glass 3 (above stacked barrels)"},
    {48190, "G5 Building: Glass (first room)"},
    {48192, "G5 Building: Glass 1 (2nd cloak guards room)"},
    {48193, "G5 Building: Glass 2 (2nd cloak guards room)"},
    {48156, "G5 Building: Door Glass 1 (1st door with glass)"},
    {48157, "G5 Building: Door Glass 2 (1st door with glass)"},
    {48164, "G5 Building: Door Glass 1 (2nd door with glass)"},
    {48165, "G5 Building: Door Glass 2 (2nd door with glass)"},
    {48162, "G5 Building: Door Glass 1 (3rd door with glass)"},
    {48163, "G5 Building: Door Glass 2 (3rd door with glass)"},
    {48166, "G5 Building: Door Glass 1 (4th door with glass)"},
    {48167, "G5 Building: Door Glass 2 (4th door with glass)"},
    {48170, "G5 Building: Door Glass 1 (5th door with glass)"},
    {48171, "G5 Building: Door Glass 2 (5th door with glass)"},
    {48172, "G5 Building: Door Glass 1 (6th door with glass)"},
    {48173, "G5 Building: Door Glass 2 (6th door with glass)"},
    {48168, "G5 Building: Door Glass 1 (7th door with glass)"},
    {48169, "G5 Building: Door Glass 2 (7th door with glass)"},
    {48179, "G5 Building: Door Glass 1 (8th door with glass)"},
    {48180, "G5 Building: Door Glass 2 (8th door with glass)"},
    {50646, "Rescue/Escape/Maian SOS: Glass on door 1"},
    {50649, "Rescue/Escape/Maian SOS: Glass on door 2"},
    {50680, "Rescue/Escape/Maian SOS: Glass on medlab door"},
    {51078, "Rescue/Maian SOS: Glass 1 (in medlab)"},
    {51079, "Rescue/Maian SOS: Glass 2 (in medlab)"},
    {51080, "Rescue/Maian SOS: Glass 3 (in medlab)"},
    {51081, "Maian SOS: Glass 1 (first room)"},
    {51082, "Maian SOS: Glass 2 (first room)"},
    {51083, "Maian SOS: Glass 3 (first room)"},
    {51084, "A51 Escape: Glass (near locked medical containment door)"},
    {50612, "A51 Escape: Glass on door (locked medical containment door)"},
    {52491, "Air Base: Window (suitcase room)"},
    {52494, "Air Base: Window (near security monitor)"},
    {52500, "Air Base: Window (near escalator)"},
    {52495, "Air Base: Window 1 (next to flight plans room)"},
    {52498, "Air Base: Window 2 (next to flight plans room)"},
    {52501, "Air Base: Window (in front of plane)"},
    {52496, "Air Base: Window 1 (near flight plans)"},
    {52497, "Air Base: Window 2 (near flight plans)"},
    {54244, "Pelagic II: Glass on Door (1st door)"},
    {54271, "Pelagic II: Glass on Door (2nd door)"},
    {54243, "Pelagic II: Glass on Door (3rd door)"},
    {54272, "Pelagic II: Glass on Door (4th door)"},
    {54273, "Pelagic II: Glass on Door (5th door)"},
    {54270, "Pelagic II: Glass on Door (6th door)"},
    {54268, "Pelagic II: Glass on Door (7th door)"},
    {54267, "Pelagic II: Glass on Door (8th door)"},
    {54269, "Pelagic II: Glass on Door (9th door)"},
    {54248, "Pelagic II: Glass on Door (10th door)"},
    {54276, "Pelagic II: Glass on Door (15th door)"},
    {54275, "Pelagic II: Glass on Door (16th door)"},
    {54277, "Pelagic II: Glass on Door (17th door)"},
    {54280, "Pelagic II: Glass on Door (18th door)"},
    {54281, "Pelagic II: Glass on Door (19th door)"},
    {54284, "Pelagic II: Glass on Door (20th door)"},
    {54283, "Pelagic II: Glass on Door (21th door)"},
    {54282, "Pelagic II: Glass on Door (22nd door)"},
    {54279, "Pelagic II: Glass on Door (23rd door)"},
    {54247, "Pelagic II: Glass on Door (24th door)"},
    {54278, "Pelagic II: Glass on Door (25th door)"},
    {54255, "Pelagic II: Glass on Door (near the end)"},
    {54253, "Pelagic II: Glass on Door (11th door)"},
    {54260, "Pelagic II: Glass on Door (12th door)"},
    {54261, "Pelagic II: Glass on Door (13th door)"},
    {54254, "Pelagic II: Glass on Door (14th door)"},
    {54242, "Pelagic II: Glass on Door 1 (lower floors)"},
    {54265, "Pelagic II: Glass on Door 2 (lower floors)"},
    {54264, "Pelagic II: Glass on Door 3 (lower floors)"},
    {54262, "Pelagic II: Glass on Door 4 (lower floors)"},
    {54263, "Pelagic II: Glass on Door 5 (lower floors)"},
    {54241, "Pelagic II: Glass on Door 6 (lower floors)"},
    {54240, "Pelagic II: Glass on Door 7 (lower floors)"},
    {54249, "Pelagic II: Glass on Door 1 (near research tapes)"},
    {54250, "Pelagic II: Glass on Door 2 (near research tapes)"},
    {56515, "Deep Sea: Glass 1 (1st power node)"},
    {56516, "Deep Sea: Glass 2 (1st power node)"},
    {56517, "Deep Sea: Glass 3 (1st power node)"},
    {56518, "Deep Sea: Glass 1 (2nd power node)"},
    {56519, "Deep Sea: Glass 2 (2nd power node)"},
    {56520, "Deep Sea: Glass 3 (2nd power node)"},
    {56521, "Deep Sea: Glass 1 (3rd power node)"},
    {56522, "Deep Sea: Glass 2 (3rd power node)"},
    {56523, "Deep Sea: Glass 3 (3rd power node)"},
    {56524, "Deep Sea: Glass 1 (4th power node)"},
    {56525, "Deep Sea: Glass 2 (4th power node)"},
    {56526, "Deep Sea: Glass 3 (4th power node)"},
    {56527, "Deep Sea: Glass 1 (5th power node)"},
    {56528, "Deep Sea: Glass 2 (5th power node)"},
    {56529, "Deep Sea: Glass 3 (5th power node)"},
    {56530, "Deep Sea: Glass 1 (6th power node)"},
    {56531, "Deep Sea: Glass 2 (6th power node)"},
    {56532, "Deep Sea: Glass 3 (6th power node)"},
    {56533, "Deep Sea: Glass 4 (6th power node)"},
    {56534, "Deep Sea: Glass 5 (6th power node)"},
    {56535, "Deep Sea: Glass 6 (6th power node)"},
    {56536, "Deep Sea: Glass 7 (6th power node)"},
    {56537, "Deep Sea: Glass 8 (6th power node)"},
    {56538, "Deep Sea: Glass 9 (6th power node)"},
    {56539, "Deep Sea: Glass 10 (6th power node)"},
    {56540, "Deep Sea: Glass 11 (6th power node)"},
    {56541, "Deep Sea: Glass 12 (6th power node)"},
    {56542, "Deep Sea: Glass 1 (7th power node)"},
    {56543, "Deep Sea: Glass 2 (7th power node)"},
    {56544, "Deep Sea: Glass 3 (7th power node)"},
    {56545, "Deep Sea: Glass 4 (7th power node)"},
    {56546, "Deep Sea: Glass 5 (7th power node)"},
    {56547, "Deep Sea: Glass 6 (7th power node)"},
    {56548, "Deep Sea: Glass 7 (7th power node)"},
    {56549, "Deep Sea: Glass 8 (7th power node)"},
    {56550, "Deep Sea: Glass 9 (7th power node)"},
    {56551, "Deep Sea: Glass 10 (7th power node)"},
    {56552, "Deep Sea: Glass 11 (7th power node)"},
    {56553, "Deep Sea: Glass 12 (7th power node)"},
    {56554, "Deep Sea: Glass 1 (8th power node)"},
    {56555, "Deep Sea: Glass 2 (8th power node)"},
    {56556, "Deep Sea: Glass 3 (8th power node)"},
    {56557, "Deep Sea: Glass 4 (8th power node)"},
    {56558, "Deep Sea: Glass 5 (8th power node)"},
    {56559, "Deep Sea: Glass 6 (8th power node)"},
    {56560, "Deep Sea: Glass 7 (8th power node)"},
    {56561, "Deep Sea: Glass 8 (8th power node)"},
    {56562, "Deep Sea: Glass 9 (8th power node)"},
    {56563, "Deep Sea: Glass 10 (8th power node)"},
    {56564, "Deep Sea: Glass 11 (8th power node)"},
    {56565, "Deep Sea: Glass 12 (8th power node)"},
    {56566, "Deep Sea: Glass 1 (9th power node)"},
    {56567, "Deep Sea: Glass 2 (9th power node)"},
    {56568, "Deep Sea: Glass 3 (9th power node)"},
    {56569, "Deep Sea: Glass 4 (9th power node)"},
    {56570, "Deep Sea: Glass 5 (9th power node)"},
    {56571, "Deep Sea: Glass 6 (9th power node)"},
    {56572, "Deep Sea: Glass 7 (9th power node)"},
    {56573, "Deep Sea: Glass 8 (9th power node)"},
    {56574, "Deep Sea: Glass 9 (9th power node)"},
    {56575, "Deep Sea: Glass 10 (9th power node)"},
    {56576, "Deep Sea: Glass 11 (9th power node)"},
    {56577, "Deep Sea: Glass 12 (9th power node)"},
    {56578, "Deep Sea: Glass 1 (10th power node)"},
    {56579, "Deep Sea: Glass 2 (10th power node)"},
    {56580, "Deep Sea: Glass 3 (10th power node)"},
    {56581, "Deep Sea: Glass 4 (10th power node)"},
    {56582, "Deep Sea: Glass 5 (10th power node)"},
    {56583, "Deep Sea: Glass 6 (10th power node)"},
    {56584, "Deep Sea: Glass 7 (10th power node)"},
    {56585, "Deep Sea: Glass 8 (10th power node)"},
    {56586, "Deep Sea: Glass 9 (10th power node)"},
    {56587, "Deep Sea: Glass 10 (10th power node)"},
    {56588, "Deep Sea: Glass 11 (10th power node)"},
    {56589, "Deep Sea: Glass 12 (10th power node)"},
    {56590, "Deep Sea: Glass 1 (11th power node)"},
    {56591, "Deep Sea: Glass 2 (11th power node)"},
    {56592, "Deep Sea: Glass 3 (11th power node)"},
    {56593, "Deep Sea: Glass 4 (11th power node)"},
    {56594, "Deep Sea: Glass 5 (11th power node)"},
    {56595, "Deep Sea: Glass 6 (11th power node)"},
    {56596, "Deep Sea: Glass 7 (11th power node)"},
    {56597, "Deep Sea: Glass 8 (11th power node)"},
    {56598, "Deep Sea: Glass 9 (11th power node)"},
    {56599, "Deep Sea: Glass 10 (11th power node)"},
    {56600, "Deep Sea: Glass 11 (11th power node)"},
    {56601, "Deep Sea: Glass 12 (11th power node)"},
    {56602, "Deep Sea: Glass 1 (12th power node)"},
    {56603, "Deep Sea: Glass 2 (12th power node)"},
    {56604, "Deep Sea: Glass 3 (12th power node)"},
    {56605, "Deep Sea: Glass 4 (12th power node)"},
    {56606, "Deep Sea: Glass 5 (12th power node)"},
    {56607, "Deep Sea: Glass 6 (12th power node)"},
    {56608, "Deep Sea: Glass 7 (12th power node)"},
    {56609, "Deep Sea: Glass 8 (12th power node)"},
    {56610, "Deep Sea: Glass 9 (12th power node)"},
    {56611, "Deep Sea: Glass 10 (12th power node)"},
    {56612, "Deep Sea: Glass 11 (12th power node)"},
    {56613, "Deep Sea: Glass 12 (12th power node)"},
    {58465, "CI Defense: 1F Glass Railing"},
    {58387, "CI Defense: Basement Glass on Door 1"},
    {58388, "CI Defense: Basement Glass on Door 2"},
    {58451, "CI Defense: Basement Glass Railing 1"},
    {58439, "CI Defense: Basement Glass Railing 2"},
    {58441, "CI Defense: Basement Glass Railing 3"},
    {58440, "CI Defense: Basement Glass Railing 4"},
    {58442, "CI Defense: Basement Glass Railing 5"},
    {58443, "CI Defense: Basement Glass Railing 6"},
    {58444, "CI Defense: Basement Glass Railing 7"},
    {58447, "CI Defense: Basement Glass Railing 8"},
    {58445, "CI Defense: Basement Glass Railing 9"},
    {58446, "CI Defense: Basement Glass Railing 10"},
    {58360, "CI Defense: Basement Glass on Door 1 (2nd door)"},
    {58361, "CI Defense: Basement Glass on Door 2 (2nd door)"},
    {58362, "CI Defense: Basement Glass on Door 1 (3rd door)"},
    {58363, "CI Defense: Basement Glass on Door 2 (3rd door)"},
    {58364, "CI Defense: Basement Glass on Door 1 (4th door)"},
    {58365, "CI Defense: Basement Glass on Door 2 (4th door)"},
    {58366, "CI Defense: Basement Glass on Door 1 (5th door)"},
    {58367, "CI Defense: Basement Glass on Door 2 (5th door)"},
    {58368, "CI Defense: Basement Glass on Door 1 (6th door)"},
    {58369, "CI Defense: Basement Glass on Door 2 (6th door)"},
    {58370, "CI Defense: Basement Glass on Door 1 (7th door)"},
    {58371, "CI Defense: Basement Glass on Door 2 (7th door)"},
    {58372, "CI Defense: Basement Glass on Door 1 (8th door)"},
    {58373, "CI Defense: Basement Glass on Door 2 (8th door)"},
    {58381, "CI Defense: Basement Glass on Door 1 (9th door)"},
    {58382, "CI Defense: Basement Glass on Door 2 (9th door)"},
    {58383, "CI Defense: Basement Glass on Door 1 (10th door)"},
    {58384, "CI Defense: Basement Glass on Door 2 (10th door)"},
    {58376, "CI Defense: Basement Glass on Door 1 (11th door)"},
    {58377, "CI Defense: Basement Glass on Door 2 (11th door)"},
    {58374, "CI Defense: Basement Glass on Door 1 (12th door)"},
    {58375, "CI Defense: Basement Glass on Door 2 (12th door)"},
    {58379, "CI Defense: Basement Glass on Door 1 (13th door)"},
    {58380, "CI Defense: Basement Glass on Door 2 (13th door)"},
    {58464, "CI Defense: Firing Range Glass 1"},
    {58463, "CI Defense: Firing Range Glass 2"},
    {58458, "CI Defense: Firing Range Glass 3"},
    {58457, "CI Defense: Firing Range Glass 4"},
    {58456, "CI Defense: Firing Range Glass 5"},
    {58460, "CI Defense: Firing Range Glass 6"},
    {58461, "CI Defense: Firing Range Glass 7"},
    {58459, "CI Defense: Firing Range Glass 8"},
    {58462, "CI Defense: Firing Range RC-P120 Glass"},
    {58420, "CI Defense: Firing Range Ceiling Glass 1"},
    {58421, "CI Defense: Firing Range Ceiling Glass 2"},
    {58423, "CI Defense: Firing Range Ceiling Glass 3"},
    {58422, "CI Defense: Firing Range Ceiling Glass 4"},
    {58418, "CI Defense: Device Lab Glass 1"},
    {58419, "CI Defense: Device Lab Glass 2"},
    {58416, "CI Defense: Info Room Glass 1"},
    {58417, "CI Defense: Info Room Glass 2"},
    {58412, "CI Defense: Joanna's Office Glass 1"},
    {58413, "CI Defense: Joanna's Office Glass 2"},
    {58414, "CI Defense: Carrington's Office Glass 1"},
    {58415, "CI Defense: Carrington's Office Glass 2"},
    {60413, "Attack Ship: Engine System Glass 1"},
    {60414, "Attack Ship: Engine System Glass 2"},
    {60415, "Attack Ship: Engine System Glass 3"},
    {60416, "Attack Ship: Engine System Glass 4"},
    {60417, "Attack Ship: Engine System Glass 5"},
    {60418, "Attack Ship: Engine System Glass 6"},
    {62000, "Grid: Floor Glass 1"},
    {62001, "Grid: Floor Glass 2"},
    {62002, "Grid: Floor Glass 3"},
    {62003, "Grid: Floor Glass 4"},
    {62004, "Grid: Floor Glass 5"},
    {62005, "Grid: Floor Glass 6"},
    {62006, "Grid: Floor Glass 7"},
    {62007, "Grid: Floor Glass 8"},
    {62008, "Grid: Floor Glass 9"},
    {62208, "Grid: Glass 1"},
    {62209, "Grid: Glass 2"},
    {62210, "Grid: Glass 3"},
    {62211, "Grid: Glass 4"},
    {62212, "Grid: Glass 5"},
    {62213, "Grid: Glass 6"},
    {62214, "Grid: Glass 7"},
    {62215, "Grid: Glass 8"},
    {62216, "Grid: Glass 9"},
    {62217, "Grid: Glass 10"},
    {62070, "Area 52: Glass 1"},
    {62071, "Area 52: Glass 2"},
    {62072, "Area 52: Glass 3"},
    {62073, "Area 52: Glass 4"},
    {62074, "Area 52: Glass 5"},
    {62075, "Area 52: Glass 6"},
    {62076, "Area 52: Glass 7"},
    {62077, "Area 52: Glass 8"},
    {64002, "Challenge 1: Falcon 2"},
    {64010, "Challenge 1: CMP150"},
    {64021, "Challenge 1: Sniper Rifle"},
    {64008, "Challenge 1: DY357 Magnum"},
    {64015, "Challenge 1: Dragon"},
    {64126, "Challenge 2: Combat Knife"},
    {64102, "Challenge 2: Falcon 2"},
    {64111, "Challenge 2: Cyclone"},
    {64115, "Challenge 2: Dragon"},
    {64124, "Challenge 2: Rocket Launcher"},
    {64205, "Challenge 3: MagSec 4"},
    {64210, "Challenge 3: CMP150"},
    {64232, "Challenge 3: Timed Mine"},
    {64215, "Challenge 3: Dragon"},
    {64217, "Challenge 3: AR34"},
    {64305, "Challenge 4: MagSec 4"},
    {64310, "Challenge 4: CMP150"},
    {64315, "Challenge 4: Dragon"},
    {64316, "Challenge 4: K7 Avenger"},
    {64391, "Challenge 4: Shield"},
    {64411, "Challenge 5: Cyclone"},
    {64430, "Challenge 5: Grenade"},
    {64417, "Challenge 5: AR34"},
    {64422, "Challenge 5: FarSight XR-20"},
    {64491, "Challenge 5: Shield"},
    {64510, "Challenge 6: CMP150"},
    {64508, "Challenge 6: DY357 Magnum"},
    {64519, "Challenge 6: Shotgun"},
    {64516, "Challenge 6: K7 Avenger"},
    {64591, "Challenge 6: Shield"},
    {64587, "Challenge 6: Briefcase"},
    {64603, "Challenge 7: Falcon 2 (Silencer)"},
    {64605, "Challenge 7: MagSec 4"},
    {64611, "Challenge 7: Cyclone"},
    {64630, "Challenge 7: Grenade"},
    {64691, "Challenge 7: Shield"},
    {64705, "Challenge 8: MagSec 4"},
    {64716, "Challenge 8: K7 Avenger"},
    {64719, "Challenge 8: Shotgun"},
    {64718, "Challenge 8: SuperDragon"},
    {64791, "Challenge 8: Shield"},
    {64787, "Challenge 8: Briefcase"},
    {64802, "Challenge 9: Falcon 2"},
    {64808, "Challenge 9: DY357 Magnum"},
    {64832, "Challenge 9: Timed Mine"},
    {64814, "Challenge 9: Laptop Gun"},
    {64822, "Challenge 9: FarSight XR-20"},
    {64910, "Challenge 10: CMP150"},
    {64911, "Challenge 10: Cyclone"},
    {64934, "Challenge 10: Remote Mine"},
    {64917, "Challenge 10: AR34"},
    {64991, "Challenge 10: Shield"},
    {64954, "Challenge 10: Data Uplink"},
    {65005, "Challenge 11: MagSec 4"},
    {65028, "Challenge 11: Tranquilizer"},
    {65019, "Challenge 11: Shotgun"},
    {65016, "Challenge 11: K7 Avenger"},
    {65091, "Challenge 11: Shield"},
    {65104, "Challenge 12: Falcon 2 (Scope)"},
    {65121, "Challenge 12: Sniper Rifle"},
    {65119, "Challenge 12: Shotgun"},
    {65118, "Challenge 12: SuperDragon"},
    {65191, "Challenge 12: Shield"},
    {65203, "Challenge 13: Falcon 2 (Silencer)"},
    {65228, "Challenge 13: Tranquilizer"},
    {65214, "Challenge 13: Laptop Gun"},
    {65230, "Challenge 13: Grenade"},
    {65220, "Challenge 13: Reaper"},
    {65311, "Challenge 14: Cyclone"},
    {65318, "Challenge 14: SuperDragon"},
    {65316, "Challenge 14: K7 Avenger"},
    {65322, "Challenge 14: FarSight XR-20"},
    {65349, "Challenge 14: Cloaking Device"},
    {65387, "Challenge 14: Briefcase"},
    {65405, "Challenge 15: MagSec 4"},
    {65415, "Challenge 15: Dragon"},
    {65419, "Challenge 15: Shotgun"},
    {65423, "Challenge 15: Devastator"},
    {65491, "Challenge 15: Shield"},
    {65487, "Challenge 15: Briefcase"},
    {65502, "Challenge 16: Falcon 2"},
    {65516, "Challenge 16: K7 Avenger"},
    {65518, "Challenge 16: SuperDragon"},
    {65533, "Challenge 16: Proximity Mine"},
    {65591, "Challenge 16: Shield"},
    {65608, "Challenge 17: DY357 Magnum"},
    {65617, "Challenge 17: AR34"},
    {65620, "Challenge 17: Reaper"},
    {65625, "Challenge 17: Slayer"},
    {65691, "Challenge 17: Shield"},
    {65702, "Challenge 18: Falcon 2"},
    {65707, "Challenge 18: Phoenix"},
    {65728, "Challenge 18: Tranquilizer"},
    {65714, "Challenge 18: Laptop Gun"},
    {65791, "Challenge 18: Shield"},
    {65749, "Challenge 18: Cloaking Device"},
    {65810, "Challenge 19: CMP150"},
    {65819, "Challenge 19: Shotgun"},
    {65824, "Challenge 19: Rocket Launcher"},
    {65822, "Challenge 19: FarSight XR-20"},
    {65891, "Challenge 19: Shield"},
    {65835, "Challenge 19: Combat Boost"},
    {65906, "Challenge 20: Mauler"},
    {65902, "Challenge 20: Falcon 2"},
    {65905, "Challenge 20: MagSec 4"},
    {65908, "Challenge 20: DY357 Magnum"},
    {65991, "Challenge 20: Shield"},
    {66006, "Challenge 21: Mauler"},
    {66020, "Challenge 21: Reaper"},
    {66019, "Challenge 21: Shotgun"},
    {66012, "Challenge 21: Callisto NTG"},
    {66049, "Challenge 21: Cloaking Device"},
    {66054, "Challenge 21: Data Uplink"},
    {66102, "Challenge 22: Falcon 2"},
    {66121, "Challenge 22: Sniper Rifle"},
    {66127, "Challenge 22: Crossbow"},
    {66116, "Challenge 22: K7 Avenger"},
    {66191, "Challenge 22: Shield"},
    {66187, "Challenge 22: Briefcase"},
    {66205, "Challenge 23: MagSec 4"},
    {66230, "Challenge 23: Grenade"},
    {66214, "Challenge 23: Laptop Gun"},
    {66213, "Challenge 23: RC-P120"},
    {66291, "Challenge 23: Shield"},
    {66235, "Challenge 23: Combat Boost"},
    {66310, "Challenge 24: CMP150"},
    {66328, "Challenge 24: Tranquilizer"},
    {66323, "Challenge 24: Devastator"},
    {66318, "Challenge 24: SuperDragon"},
    {66309, "Challenge 24: DY357-LX"},
    {66387, "Challenge 24: Briefcase"},
    {66406, "Challenge 25: Mauler"},
    {66431, "Challenge 25: N-Bomb"},
    {66416, "Challenge 25: K7 Avenger"},
    {66422, "Challenge 25: FarSight XR-20"},
    {66449, "Challenge 25: Cloaking Device"},
    {66502, "Challenge 26: Falcon 2"},
    {66506, "Challenge 26: Mauler"},
    {66511, "Challenge 26: Cyclone"},
    {66514, "Challenge 26: Laptop Gun"},
    {66520, "Challenge 26: Reaper"},
    {66602, "Challenge 27: Falcon 2"},
    {66605, "Challenge 27: MagSec 4"},
    {66610, "Challenge 27: CMP150"},
    {66624, "Challenge 27: Rocket Launcher"},
    {66691, "Challenge 27: Shield"},
    {66654, "Challenge 27: Data Uplink"},
    {66702, "Challenge 28: Falcon 2"},
    {66703, "Challenge 28: Falcon 2 (Silencer)"},
    {66708, "Challenge 28: DY357 Magnum"},
    {66717, "Challenge 28: AR34"},
    {66719, "Challenge 28: Shotgun"},
    {66787, "Challenge 28: Briefcase"},
    {66802, "Challenge 29: Falcon 2"},
    {66811, "Challenge 29: Cyclone"},
    {66808, "Challenge 29: DY357 Magnum"},
    {66810, "Challenge 29: CMP150"},
    {66815, "Challenge 29: Dragon"},
    {66902, "Challenge 30: Falcon 2"},
    {66904, "Challenge 30: Falcon 2 (Scope)"},
    {66905, "Challenge 30: MagSec 4"},
    {66906, "Challenge 30: Mauler"},
    {66908, "Challenge 30: DY357 Magnum"},
};

// Console for debugging purposes
void APInitConsole()
{
    if (showConsole) {
        AllocConsole();
        SetConsoleTitleA("Perfect Dark - Archipelago Console");

        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
        freopen("CONIN$", "r", stdin);

        std::cin.clear();
        std::cout.clear();
        std::cerr.clear();

        system("cls");

        printf("Version: %s\n", clientVersion);
        printf("If you are using an incompatible version of the APWorld, then it will not work correctly.\n");
        PrintCommands();

    }
}

void APCloseConsole() {
    if (inputThread) {
        CloseHandle(inputThread);
        inputThread = NULL;
    }
    
    FreeConsole();
    fclose(stdout);
    fclose(stderr);
    fclose(stdin);
}

void apSendCommand(char *line)
{
    std::string commandText = std::string(line);

    if (strcmp(line, "/help") == 0) {
        PrintCommands();
    }
    else if (commandText.find("/connect ") == 0) {
        std::string param = commandText.substr(9);
        int spaceIndex = param.find(" ");

        if (spaceIndex == -1) {
            printf("Couldn't connect to room. Missing parameters.\n");
        } else {
            URI = param.substr(0, spaceIndex);
            if (spaceIndex == 0) {
                printf("Couldn't connect to room. Missing parameters.\n");
            }

            int passwordIndex = param.find("password:");
            std::string password = "";
            if (passwordIndex != -1) {
                password = param.substr(passwordIndex + 9);
            }

            slotName = param.substr(spaceIndex + 1, passwordIndex - spaceIndex - 2);

            printf("Attempting to connect to room...\n");

            Initialize();
        }
    }
    else if (strcmp(line, "/connect") == 0) {
        printf("Couldn't connect to room. Missing parameters.\n");
    }
    else if (strcmp(line, "/reconnect") == 0) {
        ConnectAP();
    }
    else if (strcmp(line, "/disconnect") == 0) {
        DisconnectAP(false);
    }
    else if (strcmp(line, "/version") == 0) {
        printf("Version: %s\n", clientVersion);
	}
    else {
        if (!ap) {
            printf("Invalid command. Type /help to see commands.\n");
            return;
        }

        Message(commandText);
    }
}

bool Initialize() {
    // Generate a uuid
    std::string uuid = ap_get_uuid(UUID_FILE);

    if (ap != nullptr) {
        ap->reset();
    }

    ap = new APClient(uuid, "Perfect Dark", URI);

    ap->set_receive_own_locations(true);

    // load DataPackage cache
    FILE* f = fopen(DATAPACKAGE_CACHE, "rb");
    if (f) {
        char* buf = nullptr;
        size_t len = (size_t)0;
        if ((0 == fseek(f, 0, SEEK_END)) 
                && ((len = ftell(f)) > 0) 
                && ((buf = (char*)malloc(len+1))) 
                && (0 == fseek(f, 0, SEEK_SET)) 
                && (len == fread(buf, 1, len, f))) {
            buf[len] = 0;
        }
        free(buf);
        fclose(f);
    }

    ap_sync_queued = false;

    // Set event callbacks
    // Called when the socket gets connected
    ap->set_socket_connected_handler([&connected]() {
        // printf("socket connected\n");
        connected = true;
        sprintf(status, "Connected\n");
        failedToConnectTotal = 0;
    });

    sprintf(buffer, "Connecting to %s\n", GetServerAddress());
    setAPConnectionText(buffer);

    // Called when connect or a ping failed - no action required, reconnect is automatic
    ap->set_socket_error_handler([&error](const std::string& msg) {
        printf("socket error: %s\n", msg.c_str());
        error = true;
        sprintf(status, "Not connected\n");
        sprintf(buffer, "Socket Error. Reconnecting...\n");
        setAPConnectionText(buffer);
        failedToConnectTotal++;
    });
	
    // Called when the socket gets disconnected - no action required, reconnect is automatic
    ap->set_socket_disconnected_handler([]() {
        printf("socket disconnected\n");
        sprintf(status, "Not connected\n");
        failedToConnectTotal++;
        sprintf(buffer, "Disconnected from server. Reconnecting...\n");
        setAPConnectionText(buffer);
        resetAP(false);
    });

    // Called as reply to ConnectSlot when successful. argument is slot data.
	ap->set_slot_connected_handler([](const json& data) {
        ap->StatusUpdate(APClient::ClientStatus::PLAYING);
        char text[256];
        snprintf(text, sizeof(text), "Connected and ready to go as %s\n", ap->get_player_alias(ap->get_player_number()).c_str());

        sprintf(buffer, "Joined %s as %s\n", GetServerAddress(), GetSlotName());
        setAPConnectionText(buffer);

        SaveLoginInfo();

        // Get slot data
        if (data.contains("goal")) {
            completionGoal = data.at("goal");
        }

        if (data.contains("skedar_ruins_requirements")) {
            skedarRequirements = data.at("skedar_ruins_requirements");
        }

        if (data.contains("required_cheese")) {
            cheeseCount = 0;
            requiredCheese = data.at("required_cheese");
        }

        if (data.contains("mission_logic")) {
            missionLogic = data.at("mission_logic");
        }

        hasAgent = 0;
        hasSpecialAgent = 0;
        hasPerfectAgent = 0;

        if (data.contains("difficulties")) {
            for (const auto& difficulty : data.at("difficulties")) {
                std::string name = difficulty.get<std::string>();
                if (name == "Agent") {
                    hasAgent = 1;
                }
                else if (name == "Special Agent") {
                    hasSpecialAgent = 1;
                }
                else if (name == "Perfect Agent") {
                    hasPerfectAgent = 1;
                }
            }
        }

        missionStars = 0;
        requiredMissionStars = 0;
        
        if (data.contains("required_mission_stars")) {
            if (completionGoal == 0 && (skedarRequirements == 1 || skedarRequirements == 3)) {
                requiredMissionStars = data.at("required_mission_stars");
            }
        }

        if (data.contains("mission_unlock_item")) {
            missionsInItemPool = data.at("mission_unlock_item");
        }

        if (data.contains("weapon_progression")) {
            progressiveWeapon = 0;
            progressivePistol = 0;
            progressiveSMG = 0;
            progressiveRifle = 0;
            progressiveExplosive = 0;
            progressiveOtherWeapon = 0;
            weaponProgressionType = data.at("weapon_progression");
        }

        if (data.contains("prog_weapons_in_challenges")) {
            allowProgWeaponInChallenges = data.at("prog_weapons_in_challenges");
        }

        if (data.contains("master_key")) {
            hasMasterKey = data.at("master_key");
        }

        if (data.contains("challenges")) {
            hasChallenges = data.at("challenges");
        }

        challengeStars = 0;
        requiredChallengeStars = 0;

        if (data.contains("required_challenge_stars")) {
            if (completionGoal == 0 && (skedarRequirements == 2 || skedarRequirements == 3)) {
                requiredChallengeStars = data.at("required_challenge_stars");
            }
        }

        if (data.contains("challenge_logic")) {
            challengeLogic = data.at("challenge_logic");
        }

        if (data.contains("challenge_unlock_item")) {
            challengesInItemPool = data.at("challenge_unlock_item");
        }

        if (data.contains("shorter_challenges")) {
            shorterChallenges = data.at("shorter_challenges");
        }

        if (data.contains("weapon_training")) {
            hasWeaponTraining = data.at("weapon_training");
        }

        if (data.contains("device_training")) {
            hasDeviceTraining = data.at("device_training");
        }

        if (data.contains("holotraining")) {
            hasHolotraining = data.at("holotraining");
        }

        if (data.contains("completion_cheats")) {
            hasCompletionCheats = data.at("completion_cheats");
        }

        if (data.contains("timed_cheats")) {
            hasTimedCheats = data.at("timed_cheats");
        }

        if (data.contains("weapon_cheats")) {
            hasWeaponCheats = data.at("weapon_cheats");
        }

        if (data.contains("include_cheats_in_pool")) {
            areCheatsInItemPool = data.at("include_cheats_in_pool");
        }

        if (data.contains("npcs")) {
            hasNPCs = data.at("npcs");

            if (hasNPCs == 0) {
                for (int i = 0; i < 6; i++) {
                    unlockedCharacters[i] = 1;
                }
            }
        }

        if (data.contains("alternate_exits")) {
            hasAlternateExits = data.at("alternate_exits");
        }

        if (data.contains("pickupsanity")) {
            hasPickupsanity = data.at("pickupsanity");
        }

        if (data.contains("glassanity")) {
            hasGlassanity = data.at("glassanity");
        }

        if (data.contains("invincible_mission_objects")) {
            hasInvincibleMissionObjs = data.at("invincible_mission_objects");
        }

        if (data.contains("random_music")) {
            randomMusic = data.at("random_music");
        }

        if (data.contains("random_heads")) {
            randomEnemyHeads = data.at("random_heads");
        }

        if (data.contains("random_bodies")) {
            randomEnemyBodies = data.at("random_bodies");
        }

        if (data.contains("random_enemy_weapons")) {
            randomEnemyWeapons = data.at("random_enemy_weapons");
        }

        if (data.contains("random_buddy_weapons")) {
            randomBuddyWeapons = data.at("random_buddy_weapons");
        }

        if (data.contains("random_challenge_stages")) {
            randomChallengeStages = data.at("random_challenge_stages");
        }

        if (data.contains("disable_blur")) {
            disableBlur = data.at("disable_blur");
        }

        if (data.contains("deathlink")) {
            deathLink = data.at("deathlink");
        }

        // Reset the completed locations
        for (const auto& location : locationNames) {
            completedLocations[location.first] = 0;
        }

        // Set completed locations
        std::set<int64_t> locations = ap->get_checked_locations();
        for (const auto& location : locations) {
            if (location >= 247 && location < 310) {
                int missionIndex = (location - 247) / 3;
                int difficulty = (location - 247) % 3;

                completedMissions[missionIndex][difficulty] = 1;
                updateMissionStars();
            }
            else if (location >= 310 && location < 340) {
                completedChallenges[location - 310] = 1;
                updateChallengeStars();
            }
            else if (location >= 340 && location < 439) {
                int weaponIndex = (location - 340) / 3;
                int difficulty = (location - 340) % 3;

                completedTrainingMedals[weaponIndex][difficulty] = 1;
            }

            completedLocations[location] = 1;
        }

        if (deathLink == 1) {
            ap->ConnectUpdate(false, 0b111, true, {"AP", "DeathLink"});
        }

        initializeStartingItems();
        setSeedHeadsAndBodies();
	});
	
    // Called as reply to ConnectSlot failed. argument is reason.
    ap->set_slot_refused_handler([](const std::list<std::string>& errors){
        printf("AP: Connection refused:");
        for (const auto& error: errors) {
            printf(" %s", error.c_str());
        }
        printf("\n");
        sprintf(status, "Not connected\n");
        sprintf(buffer, "Slot refused\n");
        setAPConnectionText(buffer);
	});
    
    ap->set_slot_disconnected_handler([]() {
		printf("Slot disconnected\n");
        sprintf(status, "Not connected\n");
	});

    // Called when the server sent room info. send ConnectSlot from this callback
    ap->set_room_info_handler([&roomInfo]() {
        // printf("Server sent room info\n");
        std::list<std::string> tags;
        tags.push_back("AP");
        if (deathLink == 1) {
            tags.push_back("DeathLink");
        }
        ap->ConnectSlot(slotName, password, 0b111, tags, VERSION_TUPLE);
        roomInfo = true;
    });

    // Sent when there is a need to update information about the present game session
    ap->set_room_update_handler([&roomUpdate]() {
        roomUpdate = true;
    });

    // Called when receiving items - previously received after connect and new over time
	ap->set_items_received_handler([](const std::list<APClient::NetworkItem>& items) {
        int myPlayerNumber = ap->get_player_number();

        // Checks if data package seems to be valid for the server/room.
        if (!ap->is_data_package_valid()) {
            if (!ap_sync_queued) {
                ap->Sync();
            }
            ap_sync_queued = true;
            return;
        }

        // Reset last item received count
        if (GetItemIndex() > items.size() - 1) {
            SetItemIndex(-1);
        }

        for (const auto& item : items) {
            QueueItem(item);
        }
    });

    // Called as reply to LocationScouts
    ap->set_location_info_handler([](const std::list<APClient::NetworkItem>& items) {
        int playerNum = ap->get_player_number();
        for (auto item: items) {
            if (item.player != playerNum) {
                std::string itemname = ap->get_item_name(item.item, ap->get_player_game(item.player));
                std::string recipient = ap->get_player_alias(item.player);
                std::string location = locationNames[item.location];

                if (completedLocations[item.location] == 0) {
                    printSentItemMessage(itemname.c_str(), recipient.c_str(), location.c_str());
                    completedLocations[item.location] = 1;
                }
            }
        }
    });

    // Called when data package (texts) were updated from the server
    ap->set_data_package_changed_handler([](const json& data) {
        FILE* f = fopen(DATAPACKAGE_CACHE, "wb");
        if (f) {
            std::string s = data.dump();
            fwrite(s.c_str(), 1, s.length(), f);
            fclose(f);
        }
    });

    // legacy chat message
	ap->set_print_handler([](const std::string& msg) {
        printf("%s\n", msg.c_str());
    });

    // colorful chat and server messages. pass arg.data to render_json for text output
	ap->set_print_json_handler([](const std::list<APClient::TextNode>& msg) {
        printf("%s\n", ap->render_json(msg, APClient::RenderFormat::TEXT).c_str());
    });

    // broadcasted when a client sends a Bounce
	ap->set_bounced_handler([](const json& cmd) {
        if (deathLink == 1) {
            auto tagsIt = cmd.find("tags");
			auto dataIt = cmd.find("data");

            if (tagsIt != cmd.end() && tagsIt->is_array()
				&& std::find(tagsIt->begin(), tagsIt->end(), "DeathLink") != tagsIt->end())
			{
				if (dataIt != cmd.end() && dataIt->is_object()) {
					json data = *dataIt;
					if (data["source"].get<std::string>() != slotName) {
						std::string source = data["source"].is_string() ? data["source"].get<std::string>().c_str() : "???";
						std::string cause = data["cause"].is_string() ? data["cause"].get<std::string>().c_str() : "???";
						std::cout << source << " died. Cause: " << cause << ".\n";
                        
                        pendingDeathLink = true;

                        sprintf(deathLinkMessage, "%s died. Cause: %s.\n", source.c_str(), cause.c_str());
					}
				}
				else {
					printf("Bad deathlink packet!\n");
				}
			}
        }
    });

    // Called when a local location was remotely checked or was already checked when connecting
    ap->set_location_checked_handler([](const std::list<int64_t>& locations) {
        
    });

    // called as reply to Get
    ap->set_retrieved_handler([](const json& cmd) {
        
    });

    // called as reply to Set and when value for SetNotify changed
    ap->set_set_reply_handler([](const json& cmd) {
        
    });

    // if (!connected) {
    //     fprintf(stderr, "FAIL: Could not connect socket\n");
    //     return false;
    // }
    // if (!roomInfo) {
    //     fprintf(stderr, "FAIL: Did not receive room info\n");
    //     return false;
    // }
    // if (!roomUpdate) {
    //     fprintf(stderr, "FAIL: Did not receive room update\n");
    //     return false;
    // }
    // if (error) {
    //     fprintf(stderr, "FAIL: Error\n");
    //     return false;
    // }

    return true;
}

void Message(std::string message) {
	if (ap && ap->get_state() == APClient::State::SLOT_CONNECTED) {
		ap->Say(message);
	}
}

int IsConnected() {
    if (!ap) {
        return false;
    }

	return ap && ap->get_state() == APClient::State::SLOT_CONNECTED;
}

int IsDisconnected() {
    if (!ap) {
        return true;
    }

	return ap && ap->get_state() == APClient::State::DISCONNECTED;
}

int IsConnecting() {
    if (!ap) {
        return false;
    }

    if (ap->get_state() < APClient::State::SOCKET_CONNECTED) {
        return true;
    }

    return false;
}

void PollServer() {
    if (ap) {
        ap->poll();
    }
}

void ReachedGoal() {
	if (ap) {
        ap->StatusUpdate(APClient::ClientStatus::GOAL);
    }
}

void InternalCollectAPItem(uint64_t location)
{
    if (!ap) {
        return;
    }

    std::set<int64_t> checkedLocations = ap->get_checked_locations();
    std::set<int64_t> missingLocations = ap->get_missing_locations();
    if (checkedLocations.contains(location) 
            || missingLocations.contains(location)) {
        std::list<int64_t> check;
        check.push_back(location);
        ap->LocationScouts(check);
        ap->LocationChecks(check);
    }
}

void QueueItem(APClient::NetworkItem item) {
    std::string itemname = ap->get_item_name(item.item, ap->get_player_game(item.player));
    if (ap->get_player_game(item.player) != "Perfect Dark") {
        itemname = itemNames[item.item];
    }

	std::string sender = ap->get_player_alias(item.player);
	std::string location = ap->get_location_name(item.location, ap->get_player_game(item.player));
    if (ap->get_player_game(item.player) == "Perfect Dark") {
        location = locationNames[item.location];
    }

    if (sender == slotName) {
        sender = "You";
        if (completedLocations[item.location] == 0) {
            completedLocations[item.location] = 1;
        }
    }
    handleItem(item.item, itemname.c_str(), sender.c_str(), location.c_str(), item.index);
}

char SendDeathLink()
{
    if (!ap || deathLink == 0) {
        return 0;
    }

    double deathTime = ap->get_server_time();

    json data{
        {"time", deathTime},
        {"cause", "Killed in action"},
        {"source", ap->get_slot()}
    };

    ap->Bounce(data, {}, {}, {"DeathLink"});
    return 1;
}

char *GetDeathLink()
{
    return deathLinkMessage;
}

void SetServerAddress(char *address)
{
    URI = address;
}

void SetSlotName(char *name)
{
    slotName = name;
}

void SetPassword(char *newPassword)
{
    password = newPassword;
}

char *GetServerAddress()
{
    return URI.data();
}

char *GetSlotName()
{
    return slotName.data();
}

char *GetPassword()
{
    return password.data();
}

char *GetStatus()
{
    return status;
}

void SetStatus(char *value)
{
    sprintf(status, "%s", value);
}

char *apGetVersion()
{
    return clientVersion;
}

void PrintCommands()
{
    printf("-----------------------------------\n");
    printf("Commands:\n");
    printf("/help - show available commands\n");
    if (ap) {
        printf("!help - show the Archipelago help message\n");
    }
	printf("/connect addr:port name password - to join room\n");
    printf("/reconnect - to re-join last room\n");
    printf("/disconnect - to leave room\n");
    printf("/version - to show client version\n");
    printf("-----------------------------------\n");
}

void ConnectAP()
{
    if (URI[0] != '\0' && slotName[0] != '\0') {
        Initialize();
    }
    else {
        // Connect using last connected room
        if (GetSavedAddress()[0] != '\0' 
                && GetSavedSlotName()[0] != '\0') {
            URI = GetSavedAddress();
            slotName = GetSavedSlotName();
            password = GetSavedPassword();
            Initialize();
        }
    }
}

void DisconnectAP(bool joining)
{
    if (ap) {
        delete ap;
        ap = nullptr;

        sprintf(status, "Not connected\n");
        resetAP(false);
        failedToConnectTotal = 0;

        if (joining) {
            printf("Failed to connect to %s\n", GetServerAddress());
            sprintf(buffer, "Failed to connect to %s\n", GetServerAddress());
            setAPConnectionText(buffer);
        }
        else {
            printf("Disconnected from server\n");
            sprintf(buffer, "Disconnected from server\n");
            setAPConnectionText(buffer);
        }
    }
}

void ClearConnectionInfo()
{
    URI.clear();
    slotName.clear();
    password.clear();
}

int LocationExists(int location)
{
    if (ap) {
        std::set<int64_t> checkedLocations = ap->get_checked_locations();
        std::set<int64_t> missingLocations = ap->get_missing_locations();

        if (checkedLocations.contains(location) 
                || missingLocations.contains(location)) {
            return true;
        }
    }

    return false;
}

int IsLocationCompleted(int location)
{
    if (ap) {
        if (completedLocations[location] == 1) {
            return true;
        }
    }

    return false;
}

int GetSeed()
{
    if (ap) {
        const char* seed = ap->get_seed().c_str();
        int value = atoi(seed);
        return value;
    }

    return 0;
}