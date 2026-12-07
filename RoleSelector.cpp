#include <windows.h>
#include <cstdio>

typedef unsigned long long u64;
typedef unsigned int u32;

extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(unsigned long time);
extern "C" __declspec(dllimport) void nativeInit(u64 hash);
extern "C" __declspec(dllimport) void nativePush64(u64 val);
extern "C" __declspec(dllimport) u64* nativeCall();

template <typename T>
void pushArg(T val) {
    u64 v = 0;
    *(T*)(&v) = val;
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

void changeModel(const char* modelName) {
    u32 model = getHashKey(modelName);

    nativeInit(0x963D27A58DF860ACULL); // REQUEST_MODEL
    pushArg(model);
    nativeCall();

    for (int i = 0; i < 50; i++) {
        nativeInit(0x98A4EB5D89A0C952ULL); // HAS_MODEL_LOADED
        pushArg(model);
        if ((*(int*)nativeCall()) != 0) break;
        scriptWait(20);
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

void giveWeaponHash(u32 weaponHash, int ammo) {
    nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
    int ped = *(int*)nativeCall();

    nativeInit(0xBF0FD6E56C964FCBULL); // GIVE_WEAPON_TO_PED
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
    nativeInit(0xF25DF915FA38C5F3ULL); // REMOVE_ALL_PED_WEAPONS
    pushArg(ped);
    pushArg(1);
    nativeCall();
}
void applySelection(int role, int outfit) {
    nativeInit(0x4F8644AF03D0E0D6ULL); // PLAYER_ID
    int player = *(int*)nativeCall();

    if (role == 0) {
        // ٣ تاخمی ڕاستەقینەی پۆلیس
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

        scriptWait(200);
        removeAllWeapons();
        // Tەنها چەکە دیاریکراوەکانی پۆلیس (٤ چەک)
        giveWeaponHash(0x678B81B1, 1);    // Nightstick
        giveWeaponHash(0x3656C8C1, 1);    // Stun Gun
        giveWeaponHash(0x5EF9FEC4, 250);  // Combat Pistol
        giveWeaponHash(0x83BF0278, 500);  // Carbine Rifle

        nativeInit(0x32C62AA929C2DA6AULL); // SET_POLICE_IGNORE_PLAYER
        pushArg(player);
        pushArg(1);
        nativeCall();
    }
    else if (role == 1) {
        // ٣ تاخمی ڕاستەقینەی باند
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

        scriptWait(200);
        removeAllWeapons();
        // Tەنها چەکە دیاریکراوەکانی باند (٤ چەک)
        giveWeaponHash(0x99B507EA, 1);    // Knife
        giveWeaponHash(0x1B06D571, 200);  // Pistol
        giveWeaponHash(0x13532244, 400);  // Micro SMG
        giveWeaponHash(0xBFEFFF6D, 600);  // AK-47 Assault Rifle

        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(0);
        nativeCall();
    }
    else {
        // هاوڵاتی مەدەنی (بێ چەک)
        changeModel("a_m_y_hipster_01");
        scriptWait(200);
        removeAllWeapons();

        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(0);
        nativeCall();

        notify("~w~Civilian Role Selected (No Weapons)");
    }
}

int isConfirmPressed() {
    nativeInit(0x580417101DDB492FULL); // Sprint / A = 21
    pushArg(0);
    pushArg(21);
    if ((*(int*)nativeCall()) != 0) return 1;

    nativeInit(0x91AEF906BCA88877ULL);
    pushArg(0);
    pushArg(21);
    return (*(int*)nativeCall()) != 0;
}

int isClosePressed() {
    nativeInit(0x580417101DDB492FULL); // Jump / X = 22
    pushArg(0);
    pushArg(22);
    if ((*(int*)nativeCall()) != 0) return 1;

    nativeInit(0x91AEF906BCA88877ULL);
    pushArg(0);
    pushArg(22);
    return (*(int*)nativeCall()) != 0;
}

void ScriptMain() {
    scriptWait(3000);
    int isOpen = 1; // لە سەرەتای یاری بە خۆکارانە دەکرێتەوە
    int selectedIndex = 0;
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

    while (true) {
        scriptWait(0);

        // پیتی R (0x52): کردنەوەی لیستی Choose Your Role یان چوونە سەر بژاردەی دواتر
        if (GetAsyncKeyState(0x52) & 0x8000) {
            if (!rDown) {
                rDown = true;
                if (isOpen == 0) {
                    isOpen = 1;
                    selectedIndex = 0;
                } else {
                    selectedIndex = (selectedIndex + 1) % 7;
                }
            }
        } else { rDown = false; }

        if (isOpen == 1) {
            drawRect(0.50f, 0.48f, 0.44f, 0.42f, 0, 0, 0, 225);
            drawText("~y~CHOOSE YOUR ROLE (R: Next | A: Select | X: Close)", 0.30f, 0.29f, 0.40f);

            for (int i = 0; i < 7; i++) {
                char line[64];
                if (i == selectedIndex) sprintf(line, "~g~> %s", items[i]);
                else sprintf(line, "~w~  %s", items[i]);
                drawText(line, 0.30f, 0.34f + (i * 0.042f), 0.41f);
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


