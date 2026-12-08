#include <windows.h>
#include <cstdio>
#include <cstring>
#include <cmath>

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

void drawText(const char* text, float x, float y, float scale) {
    nativeInit(0x66E0276CC5F6B9DAULL);
    pushArg(4);
    nativeCall();

    nativeInit(0x07C837F9A01C34C9ULL);
    pushArg(scale); pushArg(scale);
    nativeCall();

    nativeInit(0xBE6B23FFA53FB442ULL);
    pushArg(255); pushArg(255); pushArg(255); pushArg(255);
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

void drawColorMarker(float x, float y, float z, int r, int g, int b) {
    nativeInit(0x28477EC23D892089ULL);
    pushArg(1);
    pushArg(x); pushArg(y); pushArg(z - 1.0f);
    pushArg(0.0f); pushArg(0.0f); pushArg(0.0f);
    pushArg(0.0f); pushArg(0.0f); pushArg(0.0f);
    pushArg(2.4f); pushArg(2.4f); pushArg(1.0f);
    pushArg(r); pushArg(g); pushArg(b); pushArg(160);
    pushArg(0); pushArg(0); pushArg(2); pushArg(0);
    pushArg((u64)0); pushArg((u64)0); pushArg(0);
    nativeCall();
}

void createCustomBlip(float x, float y, float z, int sprite, int color, const char* name) {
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
    pushArg(blip); pushArg(1.2f);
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

void spawnRoleVehicle(const char* vehName, bool isPolice) {
    u32 model = getHashKey(vehName);
    if (!loadModelSafe(model)) {
        notify("~r~Vehicle model not found in game!");
        return;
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

    nativeInit(0x19AAC8F07BFEC53EULL);
    pushArg(model);
    if ((*(int*)nativeCall()) == 0) return;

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

        nativeInit(0x49733E92263139D1ULL);
        pushArg(veh);
        nativeCall();

        nativeInit(0xF75B0D629E1C063DULL);
        pushArg(ped); pushArg(veh); pushArg(-1);
        nativeCall();

        nativeInit(0xE532F5D78798DAABULL);
        pushArg(model);
        nativeCall();

        if (isPolice) notify("~b~Police Vehicle Spawned!");
        else notify("~g~Gang Vehicle Spawned!");
    } else {
        notify("~r~Failed to spawn vehicle!");
    }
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

float getDist(Vector3 a, float bx, float by, float bz) {
    float dx = a.x - bx;
    float dy = a.y - by;
    float dz = a.z - bz;
    return sqrtf(dx * dx + dy * dy + dz * dz);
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
void ScriptMain() {
    scriptWait(3000);

    createCustomBlip(441.0f, -982.0f, 30.6f, 60, 3, "Police Station");
    createCustomBlip(895.0f, -2120.0f, 30.5f, 84, 1, "Gang Base");

    int isOpen = 1;
    int selectedIndex = 0;
    int copVehIndex = 0;
    int gangVehIndex = 0;
    bool rDown = false;

    const char* items[7] = {
        "1. POLICE - LSPD Officer (4 Weapons)",
        "2. POLICE - SWAT Tactical (4 Weapons)",
        "3. POLICE - Sheriff Officer (4 Weapons)",
        "4. GANG - Green Families (4 Weapons)",
        "5. GANG - Purple Ballas (4 Weapons)",
        "6. GANG - Red Cartel (4 Weapons)",
        "7. CIVILIAN - Normal Citizen (No Weapons)"
    };

    const char* policeCars[4] = { "police", "police2", "police3", "riot" };
    const char* policeCarNames[4] = {
        "Police Cruiser",
        "Police Buffalo",
        "Police Interceptor",
        "SWAT Riot Truck"
    };

    const char* gangCars[4] = { "sultan", "baller", "buffalo2", "peyote" };
    const char* gangCarNames[4] = {
        "Gang Sultan",
        "Cartel Baller SUV",
        "Gang Buffalo S",
        "Gang Classic Peyote"
    };

    while (true) {
        scriptWait(0);

        handleRoleRespawn();
        enforceWeaponCooldown();
        enforcePoliceStationZone();
        handleChairSitting();

        drawColorMarker(454.6f, -1017.4f, 28.4f, 0, 120, 255);
        drawColorMarker(899.5f, -2120.0f, 30.5f, 0, 220, 80);
        drawColorMarker(891.5f, -2123.5f, 30.5f, 255, 50, 50);
        drawColorMarker(891.5f, -2117.0f, 30.5f, 255, 180, 0);

        nativeInit(0xD80958FC74E988A6ULL);
        int ped = *(int*)nativeCall();
        nativeInit(0x3FEF770D40960D5AULL);
        pushArg(ped); pushArg(1);
        Vector3 pos = *(Vector3*)nativeCall();

        int inCopGarage   = (getDist(pos, 454.6f, -1017.4f, 28.4f) <= 2.5f) ? 1 : 0;
        int inGangGarage  = (getDist(pos, 899.5f, -2120.0f, 30.5f) <= 2.5f) ? 1 : 0;
        int inGangEnter   = (getDist(pos, 891.5f, -2123.5f, 30.5f) <= 2.0f) ? 1 : 0;
        int inGangExit    = (getDist(pos, 891.5f, -2117.0f, 30.5f) <= 2.0f) ? 1 : 0;

        if (isOpen == 0 && activeRole == 0 && inCopGarage == 1) {
            drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 200);
            char help[128];
            std::snprintf(help, sizeof(help), "~b~Cop Garage:~w~ %s | ~g~Sprint(A)~w~: Spawn | ~y~R~w~: Next", policeCarNames[copVehIndex]);
            drawText(help, 0.28f, 0.82f, 0.38f);

            if (isConfirmPressed()) {
                spawnRoleVehicle(policeCars[copVehIndex], true);
                scriptWait(600);
            }
        }

        if (isOpen == 0 && activeRole == 1 && inGangGarage == 1) {
            drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 200);
            char help[128];
            std::snprintf(help, sizeof(help), "~g~Gang Garage:~w~ %s | ~g~Sprint(A)~w~: Spawn | ~y~R~w~: Next", gangCarNames[gangVehIndex]);
            drawText(help, 0.28f, 0.82f, 0.38f);

            if (isConfirmPressed()) {
                spawnRoleVehicle(gangCars[gangVehIndex], false);
                scriptWait(600);
            }
        }

        if (isOpen == 0 && activeRole == 1 && inGangEnter == 1) {
            drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 200);
            drawText("~r~Gang Base:~w~ Press ~g~Sprint (A)~w~ to Enter Rooms", 0.30f, 0.82f, 0.38f);

            if (isConfirmPressed()) {
                teleportPed(891.5f, -2115.0f, 30.5f, 0.0f);
                notify("~r~Entered Gang Base Rooms!");
                scriptWait(600);
            }
        }

        if (isOpen == 0 && activeRole == 1 && inGangExit == 1) {
            drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 200);
            drawText("~y~Gang Base:~w~ Press ~g~Sprint (A)~w~ to Go Outside", 0.30f, 0.82f, 0.38f);

            if (isConfirmPressed()) {
                teleportPed(891.5f, -2125.5f, 30.5f, 180.0f);
                notify("~y~Exited Gang Base!");
                scriptWait(600);
            }
        }

        if (GetAsyncKeyState(0x52) & 0x8000) {
            if (!rDown) {
                rDown = true;
                if (isOpen == 0 && activeRole == 0 && inCopGarage == 1) {
                    copVehIndex = (copVehIndex + 1) % 4;
                } else if (isOpen == 0 && activeRole == 1 && inGangGarage == 1) {
                    gangVehIndex = (gangVehIndex + 1) % 4;
                } else if (isOpen == 0) {
                    isOpen = 1;
                    selectedIndex = 0;
                } else {
                    selectedIndex = (selectedIndex + 1) % 7;
                }
            }
        } else {
            rDown = false;
        }

        if (isOpen == 1) {
            nativeInit(0xFE99B66D079CF6BCULL);
            pushArg(0); pushArg(21); pushArg(1); nativeCall();
            nativeInit(0xFE99B66D079CF6BCULL);
            pushArg(0); pushArg(22); pushArg(1); nativeCall();

            drawRect(0.50f, 0.48f, 0.46f, 0.42f, 0, 0, 0, 225);
            drawText("~y~CHOOSE YOUR ROLE (R: Next | A: Select | X: Close)", 0.29f, 0.29f, 0.39f);

            for (int i = 0; i < 7; i++) {
                char line[128];
                if (i == selectedIndex) std::snprintf(line, sizeof(line), "~g~> %s", items[i]);
                else std::snprintf(line, sizeof(line), "~w~  %s", items[i]);
                drawText(line, 0.29f, 0.34f + (i * 0.042f), 0.40f);
            }

            if (isClosePressed()) {
                isOpen = 0;
            } else if (isConfirmPressed()) {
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
