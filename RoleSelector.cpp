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
    pushArg(0);
    pushArg(1);
    nativeCall();
}

void drawText(const char* text, float x, float y, float scale) {
    nativeInit(0x66E0276CC5F6B9DAULL);
    pushArg(4);
    nativeCall();

    nativeInit(0x07C837F9A01C34C9ULL);
    pushArg(scale);
    pushArg(scale);
    nativeCall();

    nativeInit(0xBE6B23FFA53FB442ULL);
    pushArg(255);
    pushArg(255);
    pushArg(255);
    pushArg(255);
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
    pushArg(x);
    pushArg(y);
    nativeCall();
}

void drawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
    nativeInit(0x3A618A217E5154F0ULL);
    pushArg(x);
    pushArg(y);
    pushArg(w);
    pushArg(h);
    pushArg(r);
    pushArg(g);
    pushArg(b);
    pushArg(a);
    nativeCall();
}

void drawRedMarker(float x, float y, float z) {
    nativeInit(0x28477EC23D892089ULL);
    pushArg(1);
    pushArg(x);
    pushArg(y);
    pushArg(z - 1.0f);
    pushArg(0.0f); pushArg(0.0f); pushArg(0.0f);
    pushArg(0.0f); pushArg(0.0f); pushArg(0.0f);
    pushArg(2.5f); pushArg(2.5f); pushArg(1.0f);
    pushArg(255); pushArg(0); pushArg(0); pushArg(160);
    pushArg(0); pushArg(0); pushArg(2); pushArg(0);
    pushArg((u64)0); pushArg((u64)0); pushArg(0);
    nativeCall();
}
bool loadModelSafe(u32 model) {
    nativeInit(0xC0296A2EDF545E92ULL); // IS_MODEL_IN_CDIMAGE
    pushArg(model);
    if ((*(int*)nativeCall()) == 0) return false;

    nativeInit(0x963D27A58DF860ACULL); // REQUEST_MODEL
    pushArg(model);
    nativeCall();

    for (int i = 0; i < 500; i++) {
        nativeInit(0x98A4EB5D89A0C952ULL); // HAS_MODEL_LOADED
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

    nativeInit(0x4F8644AF03D0E0D6ULL); // PLAYER_ID
    int player = *(int*)nativeCall();

    nativeInit(0x00A1CADD00108836ULL); // SET_PLAYER_MODEL
    pushArg(player);
    pushArg(model);
    nativeCall();

    nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
    int newPed = *(int*)nativeCall();

    nativeInit(0x45EEE61580806D63ULL); // SET_PED_DEFAULT_COMPONENT_VARIATION
    pushArg(newPed);
    nativeCall();

    nativeInit(0xE532F5D78798DAABULL); // SET_MODEL_AS_NO_LONGER_NEEDED
    pushArg(model);
    nativeCall();
}

int lastSpawnedVeh = 0;

void spawnPoliceVehicle(const char* vehName) {
    u32 model = getHashKey(vehName);
    if (!loadModelSafe(model)) {
        notify("~r~Failed to load vehicle model!");
        return;
    }

    if (lastSpawnedVeh != 0) {
        nativeInit(0x7239B21A38F536BAULL); // DOES_ENTITY_EXIST
        pushArg(lastSpawnedVeh);
        if ((*(int*)nativeCall()) != 0) {
            nativeInit(0xEA386986E786A54FULL); // DELETE_VEHICLE
            pushArg(&lastSpawnedVeh);
            nativeCall();
        }
        lastSpawnedVeh = 0;
    }

    nativeInit(0x19AAC8F07BFEC53EULL); // IS_MODEL_A_VEHICLE
    pushArg(model);
    if ((*(int*)nativeCall()) == 0) {
        notify("~r~Not a valid vehicle model!");
        return;
    }

    nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
    int ped = *(int*)nativeCall();

    nativeInit(0x3FEF770D40960D5AULL); // GET_ENTITY_COORDS
    pushArg(ped);
    pushArg(1);
    Vector3 pPos = *(Vector3*)nativeCall();

    nativeInit(0xE83D4F9BA2A38914ULL); // GET_ENTITY_HEADING
    pushArg(ped);
    float heading = *(float*)nativeCall();

    float rad = heading * 0.0174532925f;
    float spawnX = pPos.x - sinf(rad) * 3.5f;
    float spawnY = pPos.y + cosf(rad) * 3.5f;
    float spawnZ = pPos.z + 0.5f;

    nativeInit(0x07503F7948F491A7ULL); // REQUEST_COLLISION_AT_COORD
    pushArg(spawnX);
    pushArg(spawnY);
    pushArg(spawnZ);
    nativeCall();

    nativeInit(0xAF35D0D2583051B0ULL); // CREATE_VEHICLE
    pushArg(model);
    pushArg(spawnX);
    pushArg(spawnY);
    pushArg(spawnZ);
    pushArg(heading);
    pushArg(0); // isNetwork = 0 (زۆر گرنگە بۆ وەشانی مۆبایل و ئۆفلاین)
    pushArg(0); // bScriptHostVeh = 0
    pushArg(0);
    int veh = *(int*)nativeCall();

    if (veh != 0) {
        lastSpawnedVeh = veh;

        nativeInit(0x49733E92263139D1ULL); // SET_VEHICLE_ON_GROUND_PROPERLY
        pushArg(veh);
        nativeCall();

        nativeInit(0xF75B0D629E1C063DULL); // SET_PED_INTO_VEHICLE
        pushArg(ped);
        pushArg(veh);
        pushArg(-1);
        nativeCall();

        nativeInit(0xE532F5D78798DAABULL); // SET_MODEL_AS_NO_LONGER_NEEDED
        pushArg(model);
        nativeCall();

        notify("~b~Police Vehicle Spawned!");
    } else {
        notify("~r~Failed to spawn vehicle!");
    }
}

void giveWeaponHash(u32 weaponHash, int ammo) {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0xBF0FD6E56C964FCBULL);
    pushArg(ped);
    pushArg(weaponHash);
    pushArg(ammo);
    pushArg(0);
    pushArg(1);
    nativeCall();
}

void removeAllWeapons() {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0xF25DF915FA38C5F3ULL);
    pushArg(ped);
    pushArg(1);
    nativeCall();
}

int activeRole = 2;

void applySelection(int role, int outfit) {
    activeRole = role;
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
        removeAllWeapons();
        giveWeaponHash(0x678B81B1, 1);
        giveWeaponHash(0x3656C8C1, 1);
        giveWeaponHash(0x5EF9FEC4, 250);
        giveWeaponHash(0x83BF0278, 500);

        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(1);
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
        removeAllWeapons();
        giveWeaponHash(0x99B507EA, 1);
        giveWeaponHash(0x1B06D571, 200);
        giveWeaponHash(0x13532244, 400);
        giveWeaponHash(0xBFEFFF6D, 600);

        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(0);
        nativeCall();
    }
    else {
        changeModel("a_m_y_hipster_01");
        scriptWait(250);
        removeAllWeapons();

        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(0);
        nativeCall();

        notify("~w~Civilian Role Selected (No Weapons)");
    }
}
int isConfirmPressed() {
    int controls[3] = { 21, 201, 18 };
    for (int i = 0; i < 3; i++) {
        nativeInit(0x580417101DDB492FULL);
        pushArg(0);
        pushArg(controls[i]);
        if ((*(int*)nativeCall()) != 0) return 1;

        nativeInit(0xF3A21BCD95725A4AULL);
        pushArg(0);
        pushArg(controls[i]);
        if ((*(int*)nativeCall()) != 0) return 1;
    }
    return 0;
}

int isClosePressed() {
    nativeInit(0x580417101DDB492FULL);
    pushArg(0);
    pushArg(22);
    if ((*(int*)nativeCall()) != 0) return 1;

    nativeInit(0xF3A21BCD95725A4AULL);
    pushArg(0);
    pushArg(22);
    return (*(int*)nativeCall()) != 0;
}

void enforcePoliceStationZone() {
    if (activeRole == 0) {
        nativeInit(0x4F8644AF03D0E0D6ULL);
        int player = *(int*)nativeCall();
        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(1);
        nativeCall();
        return;
    }

    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(ped);
    pushArg(1);
    Vector3 pos = *(Vector3*)nativeCall();

    float dx = pos.x - 441.0f;
    float dy = pos.y - (-982.0f);
    float dz = pos.z - 30.6f;
    if (sqrtf(dx * dx + dy * dy + dz * dz) <= 55.0f) {
        nativeInit(0xADF692B254977C0CULL);
        pushArg(ped);
        pushArg((u32)0xA2719263);
        pushArg(1);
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
    int isOpen = 1;
    int selectedIndex = 0;
    int vehIndex = 0;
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

    while (true) {
        scriptWait(0);

        enforcePoliceStationZone();

        drawRedMarker(454.6f, -1017.4f, 28.4f);

        nativeInit(0xD80958FC74E988A6ULL);
        int ped = *(int*)nativeCall();
        nativeInit(0x3FEF770D40960D5AULL);
        pushArg(ped);
        pushArg(1);
        Vector3 pos = *(Vector3*)nativeCall();

        float gx = pos.x - 454.6f;
        float gy = pos.y - (-1017.4f);
        float gz = pos.z - 28.4f;
        int inGarageCircle = (sqrtf(gx * gx + gy * gy + gz * gz) <= 2.5f) ? 1 : 0;

        if (isOpen == 0 && activeRole == 0 && inGarageCircle == 1) {
            drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 200);
            char help[128];
            std::snprintf(help, sizeof(help), "~b~Garage:~w~ %s | ~g~Sprint(A)~w~: Spawn | ~y~R~w~: Next", policeCarNames[vehIndex]);
            drawText(help, 0.28f, 0.82f, 0.38f);

            if (isConfirmPressed()) {
                spawnPoliceVehicle(policeCars[vehIndex]);
                scriptWait(600);
            }
        }

        if (GetAsyncKeyState(0x52) & 0x8000) {
            if (!rDown) {
                rDown = true;
                if (isOpen == 0 && activeRole == 0 && inGarageCircle == 1) {
                    vehIndex = (vehIndex + 1) % 4;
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
