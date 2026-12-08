#include <windows.h>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>

typedef unsigned long long u64;
typedef unsigned int u32;

extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(unsigned long time);
extern "C" __declspec(dllimport) void nativeInit(u64 hash);
extern "C" __declspec(dllimport) void nativePush64(u64 val);
extern "C" __declspec(dllimport) u64* nativeCall();

struct Vector3 {
    float x;
    int _pad0;
    float y;
    int _pad1;
    float z;
    int _pad2;
};

template <typename T>
void pushArg(T val) {
    u64 v = 0;
    std::memcpy(&v, &val, sizeof(T));
    nativePush64(v);
}

u32 getHashKey(const char* str) {
    nativeInit(0xD24D37CC275948CCULL);
    pushArg(str);
    return *(u32*)nativeCall();
}
void notify(const char* text) {
    nativeInit(0x202709F4C58A0424ULL);
    pushArg("STRING");
    nativeCall();

    nativeInit(0x6C188BE134E074AAULL);
    pushArg(text);
    nativeCall();

    nativeInit(0x2ED7843F8F801023ULL);
    pushArg(0); pushArg(1);
    nativeCall();
}

void drawText(const char* text, float x, float y, float scale, int r = 255, int g = 255, int b = 255) {
    nativeInit(0x66E0276CC5F6B9DAULL);
    pushArg(4);
    nativeCall();

    nativeInit(0x07C837F9A01C34C9ULL);
    pushArg(scale); pushArg(scale);
    nativeCall();

    nativeInit(0xBE6B23FFA53FB442ULL);
    pushArg(r); pushArg(g); pushArg(b); pushArg(255);
    nativeCall();

    nativeInit(0x2513DFB0FB8400FEULL);
    nativeCall();

    nativeInit(0x25FBB336DF1804CBULL);
    pushArg("STRING");
    nativeCall();

    nativeInit(0x6C188BE134E074AAULL);
    pushArg(text);
    nativeCall();

    nativeInit(0xCD015E5BB0D96A57ULL);
    pushArg(x); pushArg(y);
    nativeCall();
}

void drawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
    nativeInit(0x3A618A217E5154F0ULL);
    pushArg(x); pushArg(y);
    pushArg(w); pushArg(h);
    pushArg(r); pushArg(g); pushArg(b); pushArg(a);
    nativeCall();
}

float fixZ(float x, float y, float z) {
    float groundZ = z;
    nativeInit(0xC906A7DAB05C8D2BULL);
    pushArg(x); pushArg(y); pushArg(z + 5.0f);
    pushArg(&groundZ); pushArg(0); pushArg(0);
    if ((*(int*)nativeCall()) != 0) return groundZ + 0.12f;
    return z;
}

void drawColorMarker(float x, float y, float z, int r, int g, int b, float size = 2.6f) {
    nativeInit(0x28477EC23D892089ULL);
    pushArg(1);
    pushArg(x); pushArg(y); pushArg(z - 1.0f);
    pushArg(0.0f); pushArg(0.0f); pushArg(0.0f);
    pushArg(0.0f); pushArg(0.0f); pushArg(0.0f);
    pushArg(size); pushArg(size); pushArg(1.0f);
    pushArg(r); pushArg(g); pushArg(b); pushArg(175);
    pushArg(0); pushArg(0); pushArg(2); pushArg(0);
    pushArg((u64)0); pushArg((u64)0); pushArg(0);
    nativeCall();
}

int createCustomBlip(float x, float y, float z, int sprite, int color, const char* name) {
    nativeInit(0x5A039BB0BCA604B6ULL);
    pushArg(x); pushArg(y); pushArg(z);
    int blip = *(int*)nativeCall();

    nativeInit(0xDF735600A4696DAFULL);
    pushArg(blip); pushArg(sprite);
    nativeCall();

    nativeInit(0x03D7FB09E75D6B7EULL);
    pushArg(blip); pushArg(color);
    nativeCall();

    nativeInit(0xD38744167B2FA257ULL);
    pushArg(blip); pushArg(1.1f);
    nativeCall();

    nativeInit(0xBE8BE4FE60E27B72ULL);
    pushArg(blip); pushArg(0);
    nativeCall();

    nativeInit(0xF9113A30DE5C6670ULL);
    pushArg("STRING");
    nativeCall();

    nativeInit(0x6C188BE134E074AAULL);
    pushArg(name);
    nativeCall();

    nativeInit(0xBC38B49BCB83BC9BULL);
    pushArg(blip);
    nativeCall();

    return blip;
}
struct OwnedCar {
    std::string model;
    std::string displayName;
    int buyPrice;
    int minPrice;
    int maxPrice;
    int colorIndex;
    bool upgraded;
};

struct ShopCar {
    const char* model;
    const char* name;
    int price;
};

std::vector<OwnedCar> myOwnedCars;
int selectedOwnedCarIdx = 0;
int playerMoney = 250000;

ShopCar dealershipCars[8] = {
    { "adder",     "Truffade Adder (Super)",    120000 },
    { "zentorno",  "Pegassi Zentorno (Super)",  105000 },
    { "t20",       "Progen T20 (Hypercar)",     140000 },
    { "kuruma",    "Karin Kuruma (Sport)",       45000 },
    { "elegy2",    "Annis Elegy RH8 (Sport)",    38000 },
    { "sultanrs",  "Karin Sultan RS (Tuner)",    55000 },
    { "dominator", "Vapid Dominator (Muscle)",   32000 },
    { "dubsta2",   "Benefactor Dubsta (SUV)",    48000 }
};

const char* policeCars[11] = {
    "police", "police2", "police3", "police4", "policeb",
    "policet", "riot", "fbi", "fbi2", "sheriff", "sheriff2"
};
const char* policeCarNames[11] = {
    "Police Cruiser", "Police Buffalo", "Police Interceptor",
    "Unmarked Cruiser", "Police Bike", "Police Transporter",
    "SWAT Riot Truck", "FIB Buffalo", "FIB Granger SUV",
    "Sheriff Cruiser", "Sheriff SUV"
};

const char* gangCars[3] = { "sultan", "baller", "peyote" };
const char* gangCarNames[3] = {
    "Gang Sultan",
    "Cartel Baller SUV",
    "Gang Classic Peyote"
};

float vehFuel[65536];
bool vehFuelInit[65536];
int previewVeh = 0;
u32 lastPreviewHash = 0;

float getDist(Vector3 a, float bx, float by, float bz) {
    float dx = a.x - bx;
    float dy = a.y - by;
    float dz = a.z - bz;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}
bool loadModelSafe(u32 model) {
    nativeInit(0xC0296A2EDF545E92ULL);
    pushArg(model);
    if ((*(int*)nativeCall()) == 0) return false;

    nativeInit(0x963D27A58DF860ACULL);
    pushArg(model);
    nativeCall();

    for (int i = 0; i < 500; i++) {
        nativeInit(0x98A4EB5D89A0C952ULL);
        pushArg(model);
        if ((*(int*)nativeCall()) != 0) return true;
        scriptWait(10);
    }
    return false;
}

void clearPreviewVehicle() {
    if (previewVeh != 0) {
        nativeInit(0x7239B21A38F536BAULL);
        pushArg(previewVeh);
        if ((*(int*)nativeCall()) != 0) {
            nativeInit(0xEA386986E786A54FULL);
            pushArg(&previewVeh);
            nativeCall();
        }
        previewVeh = 0;
        lastPreviewHash = 0;
    }
}

void updatePreviewVehicle(const char* vehName, float x, float y, float z, float heading) {
    u32 model = getHashKey(vehName);
    if (model == lastPreviewHash && previewVeh != 0) {
        nativeInit(0x8E2530AA8ADA980EULL);
        pushArg(previewVeh);
        pushArg(heading);
        nativeCall();
        return;
    }

    clearPreviewVehicle();
    if (!loadModelSafe(model)) return;

    nativeInit(0xAF35D0D2583051B0ULL);
    pushArg(model);
    pushArg(x); pushArg(y); pushArg(z);
    pushArg(heading);
    pushArg(0); pushArg(0); pushArg(0);
    previewVeh = *(int*)nativeCall();
    lastPreviewHash = model;

    if (previewVeh != 0) {
        nativeInit(0x428CA6DBD1094446ULL);
        pushArg(previewVeh); pushArg(1);
        nativeCall();

        nativeInit(0x1A9205C1B9EE827FULL);
        pushArg(previewVeh); pushArg(0); pushArg(0);
        nativeCall();

        nativeInit(0x3882114BDE571AD4ULL);
        pushArg(previewVeh); pushArg(1);
        nativeCall();
    }

    nativeInit(0xE532F5D78798DAABULL);
    pushArg(model);
    nativeCall();
}

void changeModel(const char* modelName) {
    u32 model = getHashKey(modelName);
    if (!loadModelSafe(model)) {
        notify("~r~Failed to load character model!");
        return;
    }

    nativeInit(0x4F8644AF03D0E0D6ULL);
    int player = *(int*)nativeCall();

    nativeInit(0x00A1CADD00108836ULL);
    pushArg(player); pushArg(model);
    nativeCall();

    nativeInit(0xD80958FC74E988A6ULL);
    int newPed = *(int*)nativeCall();

    nativeInit(0x45EEE61580806D63ULL);
    pushArg(newPed);
    nativeCall();

    nativeInit(0xE532F5D78798DAABULL);
    pushArg(model);
    nativeCall();
}

int lastSpawnedVeh = 0;

int spawnCustomVehicle(const char* vehName, int colorIdx, bool upgraded, const char* msg) {
    clearPreviewVehicle();
    u32 model = getHashKey(vehName);

    nativeInit(0x19AAC8F07BFEC53EULL);
    pushArg(model);
    if ((*(int*)nativeCall()) == 0) {
        notify("~r~Invalid vehicle model!");
        return 0;
    }

    if (!loadModelSafe(model)) {
        notify("~r~Vehicle model not found in game!");
        return 0;
    }

    if (lastSpawnedVeh != 0) {
        nativeInit(0x7239B21A38F536BAULL);
        pushArg(lastSpawnedVeh);
        if ((*(int*)nativeCall()) != 0) {
            nativeInit(0xEA386986E786A54FULL);
            pushArg(&lastSpawnedVeh);
            nativeCall();
        }
        lastSpawnedVeh = 0;
    }

    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(ped); pushArg(1);
    Vector3 pPos = *(Vector3*)nativeCall();

    nativeInit(0xE83D4F9BA2A38914ULL);
    pushArg(ped);
    float heading = *(float*)nativeCall();

    float rad = heading * 0.0174532925f;
    float spawnX = pPos.x - sinf(rad) * 3.5f;
    float spawnY = pPos.y + cosf(rad) * 3.5f;
    float spawnZ = pPos.z + 0.5f;

    nativeInit(0x07503F7948F491A7ULL);
    pushArg(spawnX); pushArg(spawnY); pushArg(spawnZ);
    nativeCall();

    nativeInit(0xAF35D0D2583051B0ULL);
    pushArg(model);
    pushArg(spawnX); pushArg(spawnY); pushArg(spawnZ);
    pushArg(heading);
    pushArg(0); pushArg(0); pushArg(0);
    int veh = *(int*)nativeCall();

    if (veh != 0) {
        lastSpawnedVeh = veh;
        int idx = veh & 0xFFFF;
        vehFuel[idx] = 100.0f;
        vehFuelInit[idx] = true;

        if (colorIdx >= 0) {
            nativeInit(0x4F1D4BE3A7F24601ULL);
            pushArg(veh); pushArg(colorIdx); pushArg(colorIdx);
            nativeCall();
        }

        if (upgraded) {
            nativeInit(0x1F2AA07F00B3217AULL);
            pushArg(veh); pushArg(0);
            nativeCall();

            nativeInit(0x6AF0636DDEDCB6DDULL);
            pushArg(veh); pushArg(11); pushArg(3); pushArg(0);
            nativeCall();

            nativeInit(0x2A1F4F37F95BAD08ULL);
            pushArg(veh); pushArg(18); pushArg(1);
            nativeCall();
        }

        nativeInit(0x49733E92263139D1ULL);
        pushArg(veh);
        nativeCall();

        nativeInit(0xF75B0D629E1C063DULL);
        pushArg(ped); pushArg(veh); pushArg(-1);
        nativeCall();

        notify(msg);
    } else {
        notify("~r~Failed to spawn vehicle!");
    }

    nativeInit(0xE532F5D78798DAABULL);
    pushArg(model);
    nativeCall();
    return veh;
}
void teleportPed(float x, float y, float z, float heading) {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0x07503F7948F491A7ULL);
    pushArg(x); pushArg(y); pushArg(z);
    nativeCall();

    nativeInit(0x06843DA7060A026BULL);
    pushArg(ped);
    pushArg(x); pushArg(y); pushArg(z);
    pushArg(0); pushArg(0); pushArg(0); pushArg(1);
    nativeCall();

    nativeInit(0x8E2530AA8ADA980EULL);
    pushArg(ped); pushArg(heading);
    nativeCall();
}

void giveWeaponHash(u32 weaponHash, int ammo) {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0xBF0FD6E56C964FCBULL);
    pushArg(ped); pushArg(weaponHash); pushArg(ammo);
    pushArg(0); pushArg(1);
    nativeCall();
}

void removeAllWeapons() {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0xF25DF915FA38C5F3ULL);
    pushArg(ped); pushArg(1);
    nativeCall();
}

int activeRole = 2;
int activeOutfit = 0;
u64 weaponBanEndTime = 0;

void giveRoleLoadout(int role) {
    removeAllWeapons();
    if (GetTickCount64() < weaponBanEndTime) return;

    if (role == 0) {
        giveWeaponHash(0x678B81B1, 1);
        giveWeaponHash(0x3656C8C1, 1);
        giveWeaponHash(0x5EF9FEC4, 250);
        giveWeaponHash(0x83BF0278, 500);
    } else if (role == 1) {
        giveWeaponHash(0x99B507EA, 1);
        giveWeaponHash(0x1B06D571, 200);
        giveWeaponHash(0x13532244, 400);
        giveWeaponHash(0xBFEFFF6D, 600);
    }
}

void applySelection(int role, int outfit) {
    activeRole = role;
    activeOutfit = outfit;
    nativeInit(0x4F8644AF03D0E0D6ULL);
    int player = *(int*)nativeCall();

    if (role == 0) {
        if (outfit == 0) {
            changeModel("s_m_y_cop_01");
            notify("~b~Police 1: LSPD City Cop");
        } else if (outfit == 1) {
            changeModel("s_m_y_swat_01");
            notify("~b~Police 2: SWAT Tactical Unit");
        } else {
            changeModel("s_m_y_sheriff_01");
            notify("~b~Police 3: County Sheriff");
        }

        scriptWait(250);
        giveRoleLoadout(0);

        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player); pushArg(1);
        nativeCall();
    }
    else if (role == 1) {
        if (outfit == 0) {
            changeModel("g_m_y_famca_01");
            notify("~g~Gang 1: Families Member");
        } else if (outfit == 1) {
            changeModel("g_m_y_ballaorig_01");
            notify("~p~Gang 2: Ballas Member");
        } else {
            changeModel("g_m_y_mexgoon_01");
            notify("~r~Gang 3: Cartel / Vagos");
        }

        scriptWait(250);
        giveRoleLoadout(1);

        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player); pushArg(0);
        nativeCall();
    }
    else {
        changeModel("a_m_y_hipster_01");
        scriptWait(250);
        removeAllWeapons();

        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player); pushArg(0);
        nativeCall();

        notify("~w~Civilian Role Selected (No Weapons)");
    }
}
bool isSitting = false;

void handleChairSitting() {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    if (isSitting) {
        nativeInit(0x57AB4A3080F85143ULL);
        pushArg(ped);
        if ((*(int*)nativeCall()) == 0) {
            isSitting = false;
            return;
        }

        nativeInit(0x580417101DDB492FULL);
        pushArg(0); pushArg(22);
        int jump1 = *(int*)nativeCall();

        nativeInit(0xF3A21BCD95725A4AULL);
        pushArg(0); pushArg(22);
        int jump2 = *(int*)nativeCall();

        if (jump1 != 0 || jump2 != 0) {
            nativeInit(0xE1EF3C1216AFF2CDULL);
            pushArg(ped);
            nativeCall();
            isSitting = false;
            notify("~w~Stood up from chair.");
            scriptWait(300);
        }
        return;
    }

    nativeInit(0x580417101DDB492FULL);
    pushArg(0); pushArg(44);
    int cover1 = *(int*)nativeCall();

    nativeInit(0xF3A21BCD95725A4AULL);
    pushArg(0); pushArg(44);
    int cover2 = *(int*)nativeCall();

    if (cover1 != 0 || cover2 != 0) {
        nativeInit(0x3FEF770D40960D5AULL);
        pushArg(ped); pushArg(1);
        Vector3 pos = *(Vector3*)nativeCall();

        const char* chairModels[14] = {
            "prop_chair_01a", "prop_chair_01b", "prop_chair_02", "prop_chair_03",
            "prop_chair_04a", "prop_chair_05", "prop_chair_06", "prop_chair_08",
            "prop_off_chair_01", "prop_off_chair_03", "prop_off_chair_04",
            "prop_off_chair_05", "v_club_officechair", "prop_bench_01a"
        };

        int foundChair = 0;
        for (int i = 0; i < 14; i++) {
            u32 hash = getHashKey(chairModels[i]);
            nativeInit(0xE143FA2249364369ULL);
            pushArg(pos.x); pushArg(pos.y); pushArg(pos.z);
            pushArg(2.0f);
            pushArg(hash);
            pushArg(0); pushArg(0); pushArg(1);
            int obj = *(int*)nativeCall();

            if (obj != 0) {
                foundChair = obj;
                break;
            }
        }

        if (foundChair != 0) {
            nativeInit(0x3FEF770D40960D5AULL);
            pushArg(foundChair); pushArg(1);
            Vector3 cPos = *(Vector3*)nativeCall();

            nativeInit(0xE83D4F9BA2A38914ULL);
            pushArg(foundChair);
            float cHeading = *(float*)nativeCall();

            nativeInit(0xAAA34F8A7CB32098ULL);
            pushArg(ped);
            nativeCall();

            nativeInit(0xFA4E9B2608D4983DULL);
            pushArg(ped);
            pushArg("PROP_HUMAN_SEAT_CHAIR_MP_PLAYER");
            pushArg(cPos.x); pushArg(cPos.y); pushArg(cPos.z + 0.5f);
            pushArg(cHeading + 180.0f);
            pushArg(-1);
            pushArg(0);
            pushArg(1);
            nativeCall();

            isSitting = true;
            notify("~g~Sitting on chair (Press Jump to stand up)");
            scriptWait(400);
        }
    }
}

bool wasBanned = false;

void enforceWeaponCooldown() {
    u64 now = GetTickCount64();

    if (now < weaponBanEndTime) {
        wasBanned = true;

        nativeInit(0xD80958FC74E988A6ULL);
        int ped = *(int*)nativeCall();

        removeAllWeapons();

        nativeInit(0xADF692B254977C0CULL);
        pushArg(ped); pushArg((u32)0xA2719263); pushArg(1);
        nativeCall();

        nativeInit(0xFE99B66D079CF6BCULL);
        pushArg(0); pushArg(37); pushArg(1); nativeCall();
        nativeInit(0xFE99B66D079CF6BCULL);
        pushArg(0); pushArg(24); pushArg(1); nativeCall();
        nativeInit(0xFE99B66D079CF6BCULL);
        pushArg(0); pushArg(25); pushArg(1); nativeCall();
        nativeInit(0xFE99B66D079CF6BCULL);
        pushArg(0); pushArg(140); pushArg(1); nativeCall();

        u64 remSec = (weaponBanEndTime - now) / 1000;
        int mins = (int)(remSec / 60);
        int secs = (int)(remSec % 60);

        drawRect(0.50f, 0.05f, 0.34f, 0.045f, 120, 0, 0, 190);
        char timerText[64];
        std::snprintf(timerText, sizeof(timerText), "~r~No Weapons (Death Penalty): %02d:%02d", mins, secs);
        drawText(timerText, 0.35f, 0.036f, 0.38f);
    } else if (wasBanned) {
        wasBanned = false;
        giveRoleLoadout(activeRole);
        notify("~g~5 Minutes Passed: Weapons Unlocked!");
    }
}

void handleRoleRespawn() {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0x4F8644AF03D0E0D6ULL);
    int player = *(int*)nativeCall();

    nativeInit(0x5F9532F3B5CC2551ULL);
    pushArg(ped); pushArg(0);
    int isDead = *(int*)nativeCall();

    nativeInit(0x388A47C51ABDAC8EULL);
    pushArg(player);
    int isPlayerDead = *(int*)nativeCall();

    if (isDead != 0 || isPlayerDead != 0) {
        isSitting = false;
        weaponBanEndTime = GetTickCount64() + 300000ULL;

        if (activeRole == 0 || activeRole == 1) {
            nativeInit(0x2131046957F31B04ULL);
            pushArg(1);
            nativeCall();

            scriptWait(2000);

            float rx = 0.0f, ry = 0.0f, rz = 0.0f, rHeading = 0.0f;
            if (activeRole == 0) {
                rx = 425.5f; ry = -979.5f; rz = 30.7f; rHeading = 90.0f;
            } else {
                rx = 895.0f; ry = -2120.0f; rz = 30.5f; rHeading = 180.0f;
            }

            nativeInit(0x07503F7948F491A7ULL);
            pushArg(rx); pushArg(ry); pushArg(rz);
            nativeCall();

            nativeInit(0xEA23C49EAA83ACFBULL);
            pushArg(rx); pushArg(ry); pushArg(rz);
            pushArg(rHeading);
            pushArg(1);
            pushArg(0);
            nativeCall();

            scriptWait(300);
            applySelection(activeRole, activeOutfit);

            nativeInit(0xD4E8E24955024033ULL);
            pushArg(500);
            nativeCall();

            nativeInit(0xB4EDDC19532BFB85ULL);
            nativeCall();

            nativeInit(0xE20B3A342B438137ULL);
            pushArg(player);
            nativeCall();

            if (activeRole == 0) notify("~b~Respawned at Police Station! ~r~(No weapons for 5 mins)");
            else notify("~r~Respawned at Gang Base! ~r~(No weapons for 5 mins)");
        } else {
            while (true) {
                scriptWait(200);
                nativeInit(0x388A47C51ABDAC8EULL);
                pushArg(player);
                if ((*(int*)nativeCall()) == 0) break;
            }
            notify("~r~You died! No weapons allowed for 5 minutes.");
        }
    }
}

void enforcePoliceStationZone() {
    if (activeRole == 0) {
        nativeInit(0x4F8644AF03D0E0D6ULL);
        int player = *(int*)nativeCall();
        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player); pushArg(1);
        nativeCall();
        return;
    }

    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();
    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(ped); pushArg(1);
    Vector3 pos = *(Vector3*)nativeCall();

    if (getDist(pos, 441.0f, -982.0f, 30.6f) <= 55.0f) {
        nativeInit(0xADF692B254977C0CULL);
        pushArg(ped); pushArg((u32)0xA2719263); pushArg(1);
        nativeCall();

        nativeInit(0xFE99B66D079CF6BCULL);
        pushArg(0); pushArg(37); pushArg(1); nativeCall();
        nativeInit(0xFE99B66D079CF6BCULL);
        pushArg(0); pushArg(24); pushArg(1); nativeCall();
        nativeInit(0xFE99B66D079CF6BCULL);
        pushArg(0); pushArg(25); pushArg(1); nativeCall();
    }
}
void handleSpeedometerAndFuel() {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0x997ABD671D25CA0BULL);
    pushArg(ped); pushArg(0);
    if ((*(int*)nativeCall()) == 0) return;

    nativeInit(0x9A9112A0FE9A4713ULL);
    pushArg(ped); pushArg(0);
    int veh = *(int*)nativeCall();
    if (veh == 0) return;

    int idx = veh & 0xFFFF;
    if (!vehFuelInit[idx]) {
        vehFuel[idx] = 85.0f;
        vehFuelInit[idx] = true;
    }

    nativeInit(0xD5037BA82E12416FULL);
    pushArg(veh);
    float speedMs = *(float*)nativeCall();
    int kmh = (int)(speedMs * 3.6f);

    nativeInit(0xC45D23BAF168AAB8ULL);
    pushArg(veh);
    float engHealth = *(float*)nativeCall();

    nativeInit(0xAE31E7DF9B5B132EULL);
    pushArg(veh);
    int isRunning = *(int*)nativeCall();

    if (isRunning != 0 && vehFuel[idx] > 0.0f) {
        float drain = 0.004f + (speedMs * 0.0012f);
        vehFuel[idx] -= drain;
        if (vehFuel[idx] < 0.0f) vehFuel[idx] = 0.0f;
    }

    if (vehFuel[idx] <= 0.0f) {
        nativeInit(0x2497C4717C8B881EULL);
        pushArg(veh); pushArg(0); pushArg(1); pushArg(1);
        nativeCall();
    }

    drawRect(0.88f, 0.87f, 0.17f, 0.13f, 15, 15, 20, 210);

    char spdTxt[64];
    std::snprintf(spdTxt, sizeof(spdTxt), "SPEED: ~b~%d ~w~KM/H", kmh);
    drawText(spdTxt, 0.81f, 0.815f, 0.38f);

    char fuelTxt[64];
    if (vehFuel[idx] > 20.0f)
        std::snprintf(fuelTxt, sizeof(fuelTxt), "FUEL: ~g~%.0f%%", vehFuel[idx]);
    else
        std::snprintf(fuelTxt, sizeof(fuelTxt), "FUEL: ~r~%.0f%%", vehFuel[idx]);
    drawText(fuelTxt, 0.81f, 0.845f, 0.38f);

    if (vehFuel[idx] <= 0.0f) {
        drawText("~r~[!] OUT OF FUEL - ENGINE OFF", 0.81f, 0.875f, 0.31f);
    } else if (vehFuel[idx] <= 20.0f) {
        drawText("~o~[!] LOW FUEL WARNING", 0.81f, 0.875f, 0.32f);
    } else {
        drawText("~g~[OK] FUEL NORMAL", 0.81f, 0.875f, 0.32f);
    }

    if (engHealth < 650.0f) {
        drawText("~r~[!] ENGINE DAMAGE - REPAIR NEEDED", 0.81f, 0.90f, 0.30f);
    } else {
        drawText("~g~[OK] ENGINE HEALTHY", 0.81f, 0.90f, 0.32f);
    }
}
int customColorList[8] = { 0, 27, 38, 64, 88, 92, 111, 145 };
const char* customColorNames[8] = {
    "Black", "Red", "Orange", "Blue", "Yellow", "Lime Green", "White", "Purple"
};
int currentColorPick = 0;

void handleServiceStation(int isOpen, u64& actionCooldown, int confirmPressed, bool rJustPressed) {
    float gasX = 265.0f, gasY = -1261.0f, gasZ = fixZ(265.0f, -1261.0f, 29.2f);
    float washX = 257.0f, washY = -1261.0f, washZ = fixZ(257.0f, -1261.0f, 29.2f);
    float repX = 249.0f, repY = -1261.0f, repZ = fixZ(249.0f, -1261.0f, 29.2f);
    float cusX = 241.0f, cusY = -1261.0f, cusZ = fixZ(241.0f, -1261.0f, 29.2f);

    drawColorMarker(gasX, gasY, gasZ, 255, 165, 0, 3.2f);
    drawColorMarker(washX, washY, washZ, 0, 200, 255, 3.2f);
    drawColorMarker(repX, repY, repZ, 0, 255, 100, 3.2f);
    drawColorMarker(cusX, cusY, cusZ, 200, 0, 255, 3.2f);

    if (isOpen != 0) return;

    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0x997ABD671D25CA0BULL);
    pushArg(ped); pushArg(0);
    if ((*(int*)nativeCall()) == 0) return;

    nativeInit(0x9A9112A0FE9A4713ULL);
    pushArg(ped); pushArg(0);
    int veh = *(int*)nativeCall();

    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(veh); pushArg(1);
    Vector3 vPos = *(Vector3*)nativeCall();
    u64 now = GetTickCount64();

    if (getDist(vPos, gasX, gasY, gasZ) <= 3.6f) {
        drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 210);
        drawText("~o~Gas Station:~w~ Press ~g~Confirm~w~ to Refuel ($100)", 0.29f, 0.825f, 0.38f);
        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 700;
            if (playerMoney >= 100) {
                playerMoney -= 100;
                int idx = veh & 0xFFFF;
                vehFuel[idx] = 100.0f;
                vehFuelInit[idx] = true;
                nativeInit(0x2497C4717C8B881EULL);
                pushArg(veh); pushArg(1); pushArg(1); pushArg(0);
                nativeCall();
                notify("~g~Tank Refueled 100%! (-$100)");
            } else notify("~r~Not enough money!");
        }
    }

    if (getDist(vPos, washX, washY, washZ) <= 3.6f) {
        drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 210);
        drawText("~b~Car Wash:~w~ Press ~g~Confirm~w~ to Wash Vehicle ($50)", 0.29f, 0.825f, 0.38f);
        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 700;
            if (playerMoney >= 50) {
                playerMoney -= 50;
                nativeInit(0x79D3B596FE44EE8BULL);
                pushArg(veh); pushArg(0.0f);
                nativeCall();
                notify("~b~Vehicle Washed & Spotless! (-$50)");
            } else notify("~r~Not enough money!");
        }
    }

    if (getDist(vPos, repX, repY, repZ) <= 3.6f) {
        drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 210);
        drawText("~g~Mechanic Repair:~w~ Press ~g~Confirm~w~ to Fix Vehicle ($250)", 0.28f, 0.825f, 0.38f);
        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 700;
            if (playerMoney >= 250) {
                playerMoney -= 250;
                nativeInit(0x115722B1B9C14C1CULL);
                pushArg(veh);
                nativeCall();
                nativeInit(0x953DA1E1B12C0491ULL);
                pushArg(veh);
                nativeCall();
                notify("~g~Vehicle Fully Repaired! (-$250)");
            } else notify("~r~Not enough money!");
        }
    }

    if (getDist(vPos, cusX, cusY, cusZ) <= 3.6f) {
        if (rJustPressed) {
            currentColorPick = (currentColorPick + 1) % 8;
        }
        drawRect(0.50f, 0.84f, 0.54f, 0.08f, 0, 0, 0, 210);
        char cHelp[128];
        std::snprintf(cHelp, sizeof(cHelp), "~p~Custom Shop:~w~ Color [%s] (~y~R~w~: Next) | ~g~Confirm~w~: Apply ($500)", customColorNames[currentColorPick]);
        drawText(cHelp, 0.25f, 0.825f, 0.36f);

        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 700;
            if (playerMoney >= 500) {
                playerMoney -= 500;
                int c = customColorList[currentColorPick];
                nativeInit(0x4F1D4BE3A7F24601ULL);
                pushArg(veh); pushArg(c); pushArg(c);
                nativeCall();

                nativeInit(0x1F2AA07F00B3217AULL);
                pushArg(veh); pushArg(0);
                nativeCall();
                nativeInit(0x6AF0636DDEDCB6DDULL);
                pushArg(veh); pushArg(11); pushArg(3); pushArg(0);
                nativeCall();
                nativeInit(0x2A1F4F37F95BAD08ULL);
                pushArg(veh); pushArg(18); pushArg(1);
                nativeCall();

                notify("~p~Custom Paint & Turbo Applied! (-$500)");
            } else notify("~r~Not enough money!");
        }
    }
}
int policeClothIdx = 0;
int gangClothIdx = 0;

void applyPoliceOutfitItem(int idx) {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    if (idx == 0) {
        changeModel("s_m_y_cop_01");
        notify("~b~Equipped: LSPD Patrol Uniform");
    } else if (idx == 1) {
        changeModel("s_m_y_swat_01");
        notify("~b~Equipped: SWAT Heavy Tactical Gear");
    } else if (idx == 2) {
        changeModel("s_m_y_sheriff_01");
        notify("~b~Equipped: County Sheriff Uniform");
    } else if (idx == 3) {
        changeModel("s_m_y_hwaycop_01");
        notify("~b~Equipped: Highway Motorcycle Cop");
    } else if (idx == 4) {
        changeModel("s_m_m_ciasec_01");
        notify("~b~Equipped: FIB / Detective Suit");
    }

    scriptWait(200);
    nativeInit(0xD80958FC74E988A6ULL);
    ped = *(int*)nativeCall();
    nativeInit(0xCEA04D83135264CCULL);
    pushArg(ped); pushArg(100);
    nativeCall();
    giveRoleLoadout(0);
}

void applyGangOutfitItem(int idx) {
    if (idx == 0) {
        changeModel("g_m_y_famca_01");
        notify("~g~Equipped: Families Street Outfit");
    } else if (idx == 1) {
        changeModel("g_m_y_famdnf_01");
        notify("~g~Equipped: Families OG Hoodie");
    } else if (idx == 2) {
        changeModel("g_m_y_ballaorig_01");
        notify("~p~Equipped: Ballas Original Jacket");
    } else if (idx == 3) {
        changeModel("g_m_y_ballasout_01");
        notify("~p~Equipped: Ballas Street Gear");
    } else if (idx == 4) {
        changeModel("g_m_y_mexgoon_01");
        notify("~r~Equipped: Cartel Boss Outfit");
    }

    scriptWait(200);
    giveRoleLoadout(1);
}

void handleClothingShops(int isOpen, u64& actionCooldown, int confirmPressed, bool rJustPressed) {
    float copShopX = 428.0f, copShopY = -982.0f, copShopZ = fixZ(428.0f, -982.0f, 30.7f);
    float gangShopX = 105.0f, gangShopY = -1942.0f, gangShopZ = fixZ(105.0f, -1942.0f, 20.8f);

    drawColorMarker(copShopX, copShopY, copShopZ, 0, 150, 255, 2.4f);
    drawColorMarker(gangShopX, gangShopY, gangShopZ, 50, 255, 50, 2.4f);

    if (isOpen != 0) return;

    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();
    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(ped); pushArg(1);
    Vector3 pos = *(Vector3*)nativeCall();
    u64 now = GetTickCount64();

    const char* copClothes[5] = {
        "LSPD Patrol Uniform + Armor",
        "SWAT Tactical Gear + Armor",
        "Sheriff Uniform + Armor",
        "Highway Patrol + Armor",
        "FIB Detective Suit + Armor"
    };

    const char* gangClothes[5] = {
        "Families Street Wear",
        "Families OG Hoodie",
        "Ballas Purple Jacket",
        "Ballas Street Gear",
        "Cartel Tactical Outfit"
    };

    if (getDist(pos, copShopX, copShopY, copShopZ) <= 2.4f) {
        if (activeRole != 0) {
            drawRect(0.50f, 0.84f, 0.42f, 0.07f, 100, 0, 0, 200);
            drawText("~r~Police Clothing Shop (Police Only!)", 0.33f, 0.825f, 0.38f);
            return;
        }
        if (rJustPressed) policeClothIdx = (policeClothIdx + 1) % 5;

        drawRect(0.50f, 0.84f, 0.50f, 0.08f, 0, 0, 0, 210);
        char txt[128];
        std::snprintf(txt, sizeof(txt), "~b~Police Wardrobe:~w~ %s | ~y~R~w~: Next | ~g~Confirm~w~: Wear", copClothes[policeClothIdx]);
        drawText(txt, 0.26f, 0.825f, 0.37f);

        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 700;
            applyPoliceOutfitItem(policeClothIdx);
        }
    }

    if (getDist(pos, gangShopX, gangShopY, gangShopZ) <= 2.4f) {
        if (activeRole != 1) {
            drawRect(0.50f, 0.84f, 0.42f, 0.07f, 100, 0, 0, 200);
            drawText("~r~Gang Clothing Shop (Gang Members Only!)", 0.32f, 0.825f, 0.38f);
            return;
        }
        if (rJustPressed) gangClothIdx = (gangClothIdx + 1) % 5;

        drawRect(0.50f, 0.84f, 0.50f, 0.08f, 0, 0, 0, 210);
        char txt[128];
        std::snprintf(txt, sizeof(txt), "~g~Gang Wardrobe:~w~ %s | ~y~R~w~: Next | ~g~Confirm~w~: Wear", gangClothes[gangClothIdx]);
        drawText(txt, 0.26f, 0.825f, 0.37f);

        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 700;
            applyGangOutfitItem(gangClothIdx);
        }
    }
}
int dealerShopIdx = 0;
int dealerManageIdx = 0;
int dealerSellIdx = 0;
int currentOfferPrice = 0;
float previewRotation = 0.0f;

int findNearestBuyerPed(Vector3 myPos, float maxRadius) {
    nativeInit(0xD80958FC74E988A6ULL);
    int myPed = *(int*)nativeCall();

    int foundPed = 0;
    float bestDist = maxRadius;

    for (int i = 0; i < 32; i++) {
        nativeInit(0x43A66C31C68491C0ULL);
        pushArg(i);
        int otherPed = *(int*)nativeCall();
        if (otherPed != 0 && otherPed != myPed) {
            nativeInit(0x3FEF770D40960D5AULL);
            pushArg(otherPed); pushArg(1);
            Vector3 oPos = *(Vector3*)nativeCall();
            float d = getDist(myPos, oPos.x, oPos.y, oPos.z);
            if (d < bestDist) {
                bestDist = d;
                foundPed = otherPed;
            }
        }
    }

    if (foundPed != 0) return foundPed;

    int closestNpc = 0;
    nativeInit(0xC33AB876A77F8164ULL);
    pushArg(myPos.x); pushArg(myPos.y); pushArg(myPos.z);
    pushArg(maxRadius);
    pushArg(1); pushArg(1);
    pushArg(&closestNpc);
    pushArg(0); pushArg(0); pushArg(-1);
    if ((*(int*)nativeCall()) != 0 && closestNpc != 0 && closestNpc != myPed) {
        return closestNpc;
    }

    return 0;
}

void handleCarDealership(int isOpen, u64& actionCooldown, int confirmPressed, bool rJustPressed) {
    float buyX = -44.0f, buyY = -1114.0f, buyZ = fixZ(-44.0f, -1114.0f, 26.4f);
    float setX = -37.0f, setY = -1114.0f, setZ = fixZ(-37.0f, -1114.0f, 26.4f);
    float sellX = -30.0f, sellY = -1114.0f, sellZ = fixZ(-30.0f, -1114.0f, 26.4f);

    drawColorMarker(buyX, buyY, buyZ, 0, 140, 255, 2.6f);
    drawColorMarker(setX, setY, setZ, 255, 215, 0, 2.6f);
    drawColorMarker(sellX, sellY, sellZ, 0, 230, 90, 2.6f);

    if (isOpen != 0) return;

    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();
    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(ped); pushArg(1);
    Vector3 pos = *(Vector3*)nativeCall();
    u64 now = GetTickCount64();

    bool inBuyZone = (getDist(pos, buyX, buyY, buyZ) <= 2.8f);
    bool inSetZone = (getDist(pos, setX, setY, setZ) <= 2.8f);
    bool inSellZone = (getDist(pos, sellX, sellY, sellZ) <= 3.6f);

    if (inBuyZone) {
        if (rJustPressed) {
            dealerShopIdx = (dealerShopIdx + 1) % 8;
        }
        previewRotation += 0.6f;
        if (previewRotation >= 360.0f) previewRotation = 0.0f;

        updatePreviewVehicle(dealershipCars[dealerShopIdx].model, -44.0f, -1107.0f, fixZ(-44.0f, -1107.0f, 26.4f), previewRotation);

        drawRect(0.50f, 0.83f, 0.56f, 0.10f, 0, 0, 0, 220);
        char line1[128];
        std::snprintf(line1, sizeof(line1), "~b~[BUY CAR]~w~ %s | Price: ~g~$%d",
            dealershipCars[dealerShopIdx].name, dealershipCars[dealerShopIdx].price);
        drawText(line1, 0.24f, 0.795f, 0.40f);
        drawText("~y~R~w~: Next Car  |  ~g~Confirm~w~: Buy Car & Add to Your Garage", 0.24f, 0.835f, 0.36f);

        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 800;
            int cost = dealershipCars[dealerShopIdx].price;
            if (playerMoney >= cost) {
                playerMoney -= cost;
                OwnedCar nc;
                nc.model = dealershipCars[dealerShopIdx].model;
                nc.displayName = dealershipCars[dealerShopIdx].name;
                nc.buyPrice = cost;
                nc.minPrice = (int)(cost * 0.70f);
                nc.maxPrice = (int)(cost * 1.30f);
                nc.colorIndex = -1;
                nc.upgraded = false;
                myOwnedCars.push_back(nc);

                spawnCustomVehicle(nc.model.c_str(), -1, false, "~g~Car Purchased & Registered to You!");
            } else {
                notify("~r~Not enough money to buy this car!");
            }
        }
    }
    if (inSetZone) {
        if (myOwnedCars.empty()) {
            drawRect(0.50f, 0.84f, 0.46f, 0.07f, 0, 0, 0, 210);
            drawText("~y~[PRICE SETTINGS]~w~ You don't own any cars yet!", 0.29f, 0.825f, 0.38f);
            return;
        }

        if (dealerManageIdx >= (int)myOwnedCars.size()) dealerManageIdx = 0;
        if (rJustPressed) {
            dealerManageIdx = (dealerManageIdx + 1) % (int)myOwnedCars.size();
        }

        OwnedCar& car = myOwnedCars[dealerManageIdx];

        if ((GetAsyncKeyState(VK_LEFT) & 0x8000) && now > actionCooldown) {
            actionCooldown = now + 200;
            car.minPrice -= 2000;
            if (car.minPrice < 5000) car.minPrice = 5000;
            if (car.minPrice > car.maxPrice) car.minPrice = car.maxPrice;
        }
        if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) && now > actionCooldown) {
            actionCooldown = now + 200;
            car.minPrice += 2000;
            if (car.minPrice > car.maxPrice) car.maxPrice = car.minPrice;
        }
        if ((GetAsyncKeyState(VK_DOWN) & 0x8000) && now > actionCooldown) {
            actionCooldown = now + 200;
            car.maxPrice -= 2000;
            if (car.maxPrice < car.minPrice) car.maxPrice = car.minPrice;
        }
        if ((GetAsyncKeyState(VK_UP) & 0x8000) && now > actionCooldown) {
            actionCooldown = now + 200;
            car.maxPrice += 2000;
        }

        drawRect(0.50f, 0.82f, 0.60f, 0.13f, 0, 0, 0, 220);
        char pInfo[160];
        std::snprintf(pInfo, sizeof(pInfo), "~y~[SET MIN/MAX]~w~ %s | Min: ~g~$%d~w~ | Max: ~o~$%d",
            car.displayName.c_str(), car.minPrice, car.maxPrice);
        drawText(pInfo, 0.22f, 0.77f, 0.39f);
        drawText("~y~Left/Right~w~: Change Min Price  |  ~y~Up/Down~w~: Change Max Price  |  ~y~R~w~: Next Car", 0.22f, 0.81f, 0.34f);
        drawText("~g~Confirm~w~: Save Price Range", 0.22f, 0.845f, 0.35f);

        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 700;
            notify("~g~Min & Max Selling Price Saved!");
        }
    }

    if (inSellZone) {
        if (myOwnedCars.empty()) {
            drawRect(0.50f, 0.84f, 0.46f, 0.07f, 0, 0, 0, 210);
            drawText("~g~[SELL CAR]~w~ You don't own any cars to sell!", 0.29f, 0.825f, 0.38f);
            return;
        }

        if (dealerSellIdx >= (int)myOwnedCars.size()) dealerSellIdx = 0;
        if (rJustPressed) {
            dealerSellIdx = (dealerSellIdx + 1) % (int)myOwnedCars.size();
            currentOfferPrice = myOwnedCars[dealerSellIdx].minPrice;
        }

        OwnedCar& sellCar = myOwnedCars[dealerSellIdx];
        if (currentOfferPrice < sellCar.minPrice || currentOfferPrice > sellCar.maxPrice) {
            currentOfferPrice = sellCar.minPrice;
        }

        if ((GetAsyncKeyState(VK_UP) & 0x8000) && now > actionCooldown) {
            actionCooldown = now + 180;
            currentOfferPrice += 1000;
            if (currentOfferPrice > sellCar.maxPrice) currentOfferPrice = sellCar.maxPrice;
        }
        if ((GetAsyncKeyState(VK_DOWN) & 0x8000) && now > actionCooldown) {
            actionCooldown = now + 180;
            currentOfferPrice -= 1000;
            if (currentOfferPrice < sellCar.minPrice) currentOfferPrice = sellCar.minPrice;
        }

        int buyerPed = findNearestBuyerPed(pos, 6.0f);

        drawRect(0.50f, 0.82f, 0.62f, 0.13f, 0, 0, 0, 220);
        char sLine1[160];
        std::snprintf(sLine1, sizeof(sLine1), "~g~[SELL TO FRIEND]~w~ %s | Offer: ~g~$%d~w~ (Min $%d - Max $%d)",
            sellCar.displayName.c_str(), currentOfferPrice, sellCar.minPrice, sellCar.maxPrice);
        drawText(sLine1, 0.21f, 0.77f, 0.37f);

        if (buyerPed != 0) {
            drawText("~g~[Buyer Ready Next to Car!]~w~ Up/Down: Set Price | ~g~Confirm~w~: Complete Sale", 0.21f, 0.81f, 0.35f);
        } else {
            drawText("~r~[!] Bring your friend/buyer next to the car to sell!", 0.21f, 0.81f, 0.35f);
        }
        drawText("~y~R~w~: Switch Car", 0.21f, 0.845f, 0.34f);

        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 800;
            if (buyerPed == 0) {
                notify("~r~No buyer/friend standing next to the car!");
            } else {
                playerMoney += currentOfferPrice;
                myOwnedCars.erase(myOwnedCars.begin() + dealerSellIdx);
                if (dealerSellIdx >= (int)myOwnedCars.size()) dealerSellIdx = 0;

                nativeInit(0x997ABD671D25CA0BULL);
                pushArg(ped); pushArg(0);
                if ((*(int*)nativeCall()) != 0) {
                    nativeInit(0x9A9112A0FE9A4713ULL);
                    pushArg(ped); pushArg(0);
                    int veh = *(int*)nativeCall();
                    nativeInit(0xD3DBCE61A490BE02ULL);
                    pushArg(ped); pushArg(veh); pushArg(0);
                    nativeCall();
                    nativeInit(0xC20E50AA46D09CA8ULL);
                    pushArg(buyerPed); pushArg(veh); pushArg(5000); pushArg(-1); pushArg(1.5f); pushArg(1); pushArg(0);
                    nativeCall();
                }

                char soldMsg[128];
                std::snprintf(soldMsg, sizeof(soldMsg), "~g~Sold Car to Friend for $%d!", currentOfferPrice);
                notify(soldMsg);
            }
        }
    }

    if (!inBuyZone && previewVeh != 0 && lastPreviewHash == getHashKey(dealershipCars[dealerShopIdx].model)) {
        clearPreviewVehicle();
    }
}
int isConfirmPressed() {
    int controls[3] = { 21, 201, 18 };
    for (int i = 0; i < 3; i++) {
        nativeInit(0x580417101DDB492FULL);
        pushArg(0); pushArg(controls[i]);
        if ((*(int*)nativeCall()) != 0) return 1;

        nativeInit(0xF3A21BCD95725A4AULL);
        pushArg(0); pushArg(controls[i]);
        if ((*(int*)nativeCall()) != 0) return 1;
    }
    return 0;
}

int isClosePressed() {
    nativeInit(0x580417101DDB492FULL);
    pushArg(0); pushArg(22);
    if ((*(int*)nativeCall()) != 0) return 1;

    nativeInit(0xF3A21BCD95725A4AULL);
    pushArg(0); pushArg(22);
    return (*(int*)nativeCall()) != 0;
}

void handlePersonalOwnedGarage(int isOpen, u64& actionCooldown, int confirmPressed, bool rJustPressed, Vector3 pos) {
    float copOwnedX = 463.5f, copOwnedY = -1019.5f, copOwnedZ = fixZ(463.5f, -1019.5f, 28.4f);
    float gangOwnedX = 905.5f, gangOwnedY = -2120.0f, gangOwnedZ = fixZ(905.5f, -2120.0f, 30.5f);

    drawColorMarker(copOwnedX, copOwnedY, copOwnedZ, 180, 0, 255, 2.5f);
    drawColorMarker(gangOwnedX, gangOwnedY, gangOwnedZ, 180, 0, 255, 2.5f);

    if (isOpen != 0) return;

    bool atCopOwned = (activeRole == 0 && getDist(pos, copOwnedX, copOwnedY, copOwnedZ) <= 2.6f);
    bool atGangOwned = (activeRole == 1 && getDist(pos, gangOwnedX, gangOwnedY, gangOwnedZ) <= 2.6f);

    if (atCopOwned || atGangOwned) {
        if (myOwnedCars.empty()) {
            drawRect(0.50f, 0.84f, 0.48f, 0.08f, 0, 0, 0, 210);
            drawText("~p~[BOUGHT CARS GARAGE]~w~ No purchased cars! Buy one at Dealership.", 0.27f, 0.825f, 0.37f);
            return;
        }

        if (selectedOwnedCarIdx >= (int)myOwnedCars.size()) selectedOwnedCarIdx = 0;
        if (rJustPressed) {
            selectedOwnedCarIdx = (selectedOwnedCarIdx + 1) % (int)myOwnedCars.size();
        }

        OwnedCar& oc = myOwnedCars[selectedOwnedCarIdx];
        previewRotation += 0.6f;
        if (previewRotation >= 360.0f) previewRotation = 0.0f;

        if (atCopOwned) updatePreviewVehicle(oc.model.c_str(), 463.5f, -1014.5f, fixZ(463.5f, -1014.5f, 28.4f), previewRotation);
        else updatePreviewVehicle(oc.model.c_str(), 905.5f, -2115.0f, fixZ(905.5f, -2115.0f, 30.5f), previewRotation);

        drawRect(0.50f, 0.84f, 0.54f, 0.08f, 0, 0, 0, 210);
        char msg[160];
        std::snprintf(msg, sizeof(msg), "~p~[MY BOUGHT CARS]~w~ %s | ~y~R~w~: Next | ~g~Confirm~w~: Spawn", oc.displayName.c_str());
        drawText(msg, 0.25f, 0.825f, 0.38f);

        u64 now = GetTickCount64();
        if (confirmPressed && now > actionCooldown) {
            actionCooldown = now + 700;
            spawnCustomVehicle(oc.model.c_str(), oc.colorIndex, oc.upgraded, "~p~Spawned Your Purchased Car!");
        }
    }
}
void ScriptMain() {
    scriptWait(3000);

    createCustomBlip(441.0f, -982.0f, 30.6f, 60, 3, "Police Station");
    createCustomBlip(895.0f, -2120.0f, 30.5f, 84, 1, "Gang Base");
    createCustomBlip(-40.0f, -1114.0f, 26.4f, 225, 2, "Car Dealership (Buy/Sell)");
    createCustomBlip(255.0f, -1261.0f, 29.2f, 361, 47, "Gas / Wash / Repair / Custom");
    createCustomBlip(428.0f, -982.0f, 30.7f, 73, 3, "Police Clothing Shop");
    createCustomBlip(105.0f, -1942.0f, 20.8f, 73, 2, "Gang Clothing Shop");

    int isOpen = 1;
    int selectedIndex = 0;
    int copVehIndex = 0;
    int gangVehIndex = 0;
    bool rDown = false;
    u64 actionCooldown = 0;

    const char* items[7] = {
        "1. POLICE - LSPD Officer (4 Weapons)",
        "2. POLICE - SWAT Tactical (4 Weapons)",
        "3. POLICE - Sheriff Officer (4 Weapons)",
        "4. GANG - Green Families (4 Weapons)",
        "5. GANG - Purple Ballas (4 Weapons)",
        "6. GANG - Red Cartel (4 Weapons)",
        "7. CIVILIAN - Normal Citizen (No Weapons)"
    };

    while (true) {
        scriptWait(0);

        nativeInit(0xB0034A223497FFCBULL);
        if ((*(int*)nativeCall()) != 0) continue;

        bool rJustPressed = false;
        if (GetAsyncKeyState(0x52) & 0x8000) {
            if (!rDown) {
                rDown = true;
                rJustPressed = true;
            }
        } else {
            rDown = false;
        }

        int confirmPressed = isConfirmPressed();

        char moneyTxt[64];
        std::snprintf(moneyTxt, sizeof(moneyTxt), "~g~$%d", playerMoney);
        drawText(moneyTxt, 0.88f, 0.04f, 0.55f);

        handleRoleRespawn();
        enforceWeaponCooldown();
        enforcePoliceStationZone();
        handleChairSitting();
        handleSpeedometerAndFuel();
        handleServiceStation(isOpen, actionCooldown, confirmPressed, rJustPressed);
        handleClothingShops(isOpen, actionCooldown, confirmPressed, rJustPressed);
        handleCarDealership(isOpen, actionCooldown, confirmPressed, rJustPressed);

        drawColorMarker(454.6f, -1017.4f, 28.4f, 0, 120, 255);
        drawColorMarker(899.5f, -2120.0f, 30.5f, 0, 220, 80);
        drawColorMarker(891.5f, -2123.5f, 30.5f, 255, 50, 50);
        drawColorMarker(891.5f, -2117.0f, 30.5f, 255, 180, 0);

        nativeInit(0xD80958FC74E988A6ULL);
        int ped = *(int*)nativeCall();
        nativeInit(0x3FEF770D40960D5AULL);
        pushArg(ped); pushArg(1);
        Vector3 pos = *(Vector3*)nativeCall();

        handlePersonalOwnedGarage(isOpen, actionCooldown, confirmPressed, rJustPressed, pos);

        int inCopGarage   = (getDist(pos, 454.6f, -1017.4f, 28.4f) <= 2.5f) ? 1 : 0;
        int inGangGarage  = (getDist(pos, 899.5f, -2120.0f, 30.5f) <= 2.5f) ? 1 : 0;
        int inGangEnter   = (getDist(pos, 891.5f, -2123.5f, 30.5f) <= 2.0f) ? 1 : 0;
        int inGangExit    = (getDist(pos, 891.5f, -2117.0f, 30.5f) <= 2.0f) ? 1 : 0;

        u64 now = GetTickCount64();

        if (isOpen == 0 && activeRole == 0 && inCopGarage == 1) {
            previewRotation += 0.6f;
            if (previewRotation >= 360.0f) previewRotation = 0.0f;
            updatePreviewVehicle(policeCars[copVehIndex], 454.6f, -1012.5f, 28.4f, previewRotation);

            drawRect(0.50f, 0.84f, 0.52f, 0.08f, 0, 0, 0, 200);
            char help[160];
            std::snprintf(help, sizeof(help), "~b~Cop Garage (%d/11):~w~ %s | ~g~Confirm~w~: Spawn | ~y~R~w~: Next",
                copVehIndex + 1, policeCarNames[copVehIndex]);
            drawText(help, 0.26f, 0.82f, 0.38f);

            if (confirmPressed && now > actionCooldown) {
                actionCooldown = now + 600;
                spawnCustomVehicle(policeCars[copVehIndex], -1, false, "~b~Police Vehicle Spawned!");
            }
        }

        if (isOpen == 0 && activeRole == 1 && inGangGarage == 1) {
            previewRotation += 0.6f;
            if (previewRotation >= 360.0f) previewRotation = 0.0f;
            updatePreviewVehicle(gangCars[gangVehIndex], 899.5f, -2115.0f, 30.5f, previewRotation);

            drawRect(0.50f, 0.84f, 0.52f, 0.08f, 0, 0, 0, 200);
            char help[160];
            std::snprintf(help, sizeof(help), "~g~Gang Garage (%d/3):~w~ %s | ~g~Confirm~w~: Spawn | ~y~R~w~: Next",
                gangVehIndex + 1, gangCarNames[gangVehIndex]);
            drawText(help, 0.26f, 0.82f, 0.38f);

            if (confirmPressed && now > actionCooldown) {
                actionCooldown = now + 600;
                spawnCustomVehicle(gangCars[gangVehIndex], -1, false, "~g~Gang Vehicle Spawned!");
            }
        }
        if (isOpen == 0 && activeRole == 1 && inGangEnter == 1) {
            drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 200);
            drawText("~r~Gang Base:~w~ Press ~g~Confirm~w~ to Enter Rooms", 0.30f, 0.82f, 0.38f);

            if (confirmPressed && now > actionCooldown) {
                actionCooldown = now + 600;
                teleportPed(891.5f, -2115.0f, 30.5f, 0.0f);
                notify("~r~Entered Gang Base Rooms!");
            }
        }

        if (isOpen == 0 && activeRole == 1 && inGangExit == 1) {
            drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 200);
            drawText("~y~Gang Base:~w~ Press ~g~Confirm~w~ to Go Outside", 0.30f, 0.82f, 0.38f);

            if (confirmPressed && now > actionCooldown) {
                actionCooldown = now + 600;
                teleportPed(891.5f, -2125.5f, 30.5f, 180.0f);
                notify("~y~Exited Gang Base!");
            }
        }

        if (rJustPressed) {
            bool inCustomZone = false;
            nativeInit(0x997ABD671D25CA0BULL);
            pushArg(ped); pushArg(0);
            if ((*(int*)nativeCall()) != 0) {
                if (getDist(pos, 241.0f, -1261.0f, 29.2f) <= 3.6f) inCustomZone = true;
            }

            bool inAnyInteractiveZone =
                (isOpen == 0 && activeRole == 0 && inCopGarage == 1) ||
                (isOpen == 0 && activeRole == 1 && inGangGarage == 1) ||
                (isOpen == 0 && getDist(pos, -44.0f, -1114.0f, 26.4f) <= 2.8f) ||
                (isOpen == 0 && getDist(pos, -37.0f, -1114.0f, 26.4f) <= 2.8f) ||
                (isOpen == 0 && getDist(pos, -30.0f, -1114.0f, 26.4f) <= 3.6f) ||
                (isOpen == 0 && getDist(pos, 428.0f, -982.0f, 30.7f) <= 2.4f) ||
                (isOpen == 0 && getDist(pos, 105.0f, -1942.0f, 20.8f) <= 2.4f) ||
                (isOpen == 0 && activeRole == 0 && getDist(pos, 463.5f, -1019.5f, 28.4f) <= 2.6f) ||
                (isOpen == 0 && activeRole == 1 && getDist(pos, 905.5f, -2120.0f, 30.5f) <= 2.6f) ||
                inCustomZone;

            if (isOpen == 0 && activeRole == 0 && inCopGarage == 1) {
                copVehIndex = (copVehIndex + 1) % 11;
            } else if (isOpen == 0 && activeRole == 1 && inGangGarage == 1) {
                gangVehIndex = (gangVehIndex + 1) % 3;
            } else if (isOpen == 0 && !inAnyInteractiveZone) {
                isOpen = 1;
                selectedIndex = 0;
            } else if (isOpen == 1) {
                selectedIndex = (selectedIndex + 1) % 7;
            }
        }

        if (isOpen == 1) {
            nativeInit(0xFE99B66D079CF6BCULL);
            pushArg(0); pushArg(21); pushArg(1); nativeCall();
            nativeInit(0xFE99B66D079CF6BCULL);
            pushArg(0); pushArg(22); pushArg(1); nativeCall();

            drawRect(0.50f, 0.48f, 0.46f, 0.42f, 0, 0, 0, 225);
            drawText("~y~CHOOSE YOUR ROLE (R: Next | Confirm: Select | Jump: Close)", 0.28f, 0.29f, 0.38f);

            for (int i = 0; i < 7; i++) {
                char line[128];
                if (i == selectedIndex) std::snprintf(line, sizeof(line), "~g~> %s", items[i]);
                else std::snprintf(line, sizeof(line), "~w~  %s", items[i]);
                drawText(line, 0.29f, 0.34f + (i * 0.042f), 0.40f);
            }

            if (isClosePressed()) {
                isOpen = 0;
            } else if (confirmPressed) {
                int choice = selectedIndex;
                isOpen = 0;
                if (choice == 0) applySelection(0, 0);
                else if (choice == 1) applySelection(0, 1);
                else if (choice == 2) applySelection(0, 2);
                else if (choice == 3) applySelection(1, 0);
                else if (choice == 4) applySelection(1, 1);
                else if (choice == 5) applySelection(1, 2);
                else applySelection(2, 0);
            }
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hMod, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hMod);
    return TRUE;
}
