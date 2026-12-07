#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cmath>

typedef unsigned long long u64;
typedef unsigned int u32;

extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(unsigned long time);
extern "C" __declspec(dllimport) void nativeInit(u64 hash);
extern "C" __declspec(dllimport) void nativePush64(u64 val);
extern "C" __declspec(dllimport) u64* nativeCall();
extern "C" __declspec(dllimport) int worldGetAllObjects(int* arr, int arrSize);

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
    *(T*)(&v) = val;
    nativePush64(v);
}

u32 getHashKey(const char* str) {
    nativeInit(0xD24D37CC275948CCULL);
    pushArg(str);
    return *(u32*)nativeCall();
}

int getOnlineWalletCash() {
    nativeInit(0xA40F9C2623F6A8B5ULL);
    pushArg(-1);
    int w = *(int*)nativeCall();
    if (w > 0) return w;

    nativeInit(0xA40F9C2623F6A8B5ULL);
    pushArg(0);
    return *(int*)nativeCall();
}

int getOnlineBankCash() {
    nativeInit(0x76EF28DA05EA395AULL);
    return *(int*)nativeCall();
}

void addOnlineCash(int amount) {
    if (amount <= 0) return;
    nativeInit(0x821418C727FCACD7ULL);
    pushArg(amount);
    nativeCall();
}

void removeOnlineCash(int amount) {
    if (amount <= 0) return;
    nativeInit(0x289016EC778D60E0ULL);
    pushArg(amount);
    pushArg(0);
    pushArg(0);
    nativeCall();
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

void setCloth(int ped, int compId, int drawable, int texture) {
    nativeInit(0x262B14F48D29DE80ULL);
    pushArg(ped);
    pushArg(compId);
    pushArg(drawable);
    pushArg(texture);
    pushArg(0);
    nativeCall();
}

void giveWeapon(int ped, const char* weaponName, int ammo) {
    nativeInit(0xBF0FD6E56C964FCBULL);
    pushArg(ped);
    pushArg(getHashKey(weaponName));
    pushArg(ammo);
    pushArg(0);
    pushArg(1);
    nativeCall();
}

void seizeAllWeapons() {
    nativeInit(0xD80958FC74E988A6ULL);
    int myPed = *(int*)nativeCall();
    nativeInit(0xF25DF915FA38C5F3ULL);
    pushArg(myPed);
    pushArg(1);
    nativeCall();
}
int currentRole = 2;
int outfitIndex = 0;

void applyOutfitOnly() {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    if (currentRole == 0) {
        if (outfitIndex == 0) {
            setCloth(ped, 1, 0, 0);
            setCloth(ped, 3, 0, 0);
            setCloth(ped, 4, 35, 0);
            setCloth(ped, 6, 25, 0);
            setCloth(ped, 8, 58, 0);
            setCloth(ped, 11, 55, 0);
            notify("~b~Police Uniform 1: LSPD Officer");
        } else if (outfitIndex == 1) {
            setCloth(ped, 1, 52, 0);
            setCloth(ped, 3, 17, 0);
            setCloth(ped, 4, 34, 0);
            setCloth(ped, 6, 25, 0);
            setCloth(ped, 8, 15, 0);
            setCloth(ped, 11, 53, 0);
            notify("~b~Police Uniform 2: SWAT Tactical");
        } else {
            setCloth(ped, 1, 0, 0);
            setCloth(ped, 3, 1, 0);
            setCloth(ped, 4, 10, 0);
            setCloth(ped, 6, 10, 0);
            setCloth(ped, 8, 31, 0);
            setCloth(ped, 11, 4, 0);
            notify("~b~Police Uniform 3: Detective Suit");
        }
    } else if (currentRole == 1) {
        if (outfitIndex == 0) {
            setCloth(ped, 1, 51, 1);
            setCloth(ped, 3, 1, 0);
            setCloth(ped, 4, 5, 2);
            setCloth(ped, 6, 1, 0);
            setCloth(ped, 8, 15, 0);
            setCloth(ped, 11, 14, 1);
            notify("~g~Gang Outfit 1: Green Families");
        } else if (outfitIndex == 1) {
            setCloth(ped, 1, 51, 2);
            setCloth(ped, 3, 1, 0);
            setCloth(ped, 4, 5, 0);
            setCloth(ped, 6, 1, 0);
            setCloth(ped, 8, 15, 0);
            setCloth(ped, 11, 14, 2);
            notify("~p~Gang Outfit 2: Purple Ballas");
        } else {
            setCloth(ped, 1, 54, 0);
            setCloth(ped, 3, 1, 0);
            setCloth(ped, 4, 4, 0);
            setCloth(ped, 6, 1, 0);
            setCloth(ped, 8, 15, 0);
            setCloth(ped, 11, 3, 0);
            notify("~r~Gang Outfit 3: Red Cartel");
        }
    } else {
        setCloth(ped, 1, 0, 0);
        setCloth(ped, 3, 0, 0);
        setCloth(ped, 4, 1, 0);
        setCloth(ped, 6, 1, 0);
        setCloth(ped, 8, 15, 0);
        setCloth(ped, 11, 0, 0);
        notify("~w~Civilian Clothes Equipped");
    }
}

void applyRoleAndWeapons(int role) {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0x4F8644AF03D0E0D6ULL);
    int player = *(int*)nativeCall();

    currentRole = role;
    outfitIndex = 0;
    seizeAllWeapons();

    if (role == 0) {
        giveWeapon(ped, "WEAPON_NIGHTSTICK", 1);
        giveWeapon(ped, "WEAPON_STUNGUN", 1);
        giveWeapon(ped, "WEAPON_COMBATPISTOL", 250);
        giveWeapon(ped, "WEAPON_CARBINERIFLE", 500);
        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(1);
        nativeCall();
    } else if (role == 1) {
        giveWeapon(ped, "WEAPON_KNIFE", 1);
        giveWeapon(ped, "WEAPON_PISTOL", 200);
        giveWeapon(ped, "WEAPON_MICROSMG", 400);
        giveWeapon(ped, "WEAPON_ASSAULTRIFLE", 600);
        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(0);
        nativeCall();
    } else {
        nativeInit(0x32C62AA929C2DA6AULL);
        pushArg(player);
        pushArg(0);
        nativeCall();
    }
    applyOutfitOnly();
}

int isConfirmPressed() {
    nativeInit(0x580417101DDB492FULL);
    pushArg(0);
    pushArg(21);
    if ((*(int*)nativeCall()) != 0) return 1;

    nativeInit(0x91AEF906BCA88877ULL);
    pushArg(0);
    pushArg(21);
    return (*(int*)nativeCall()) != 0;
}

int isClosePressed() {
    nativeInit(0x580417101DDB492FULL);
    pushArg(0);
    pushArg(22);
    if ((*(int*)nativeCall()) != 0) return 1;

    nativeInit(0x91AEF906BCA88877ULL);
    pushArg(0);
    pushArg(22);
    return (*(int*)nativeCall()) != 0;
}

int isPlayerNearby(float maxDist) {
    nativeInit(0xD80958FC74E988A6ULL);
    int myPed = *(int*)nativeCall();

    nativeInit(0x4F8644AF03D0E0D6ULL);
    int myId = *(int*)nativeCall();

    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(myPed);
    pushArg(1);
    Vector3 myPos = *(Vector3*)nativeCall();

    for (int i = 0; i < 32; i++) {
        if (i == myId) continue;
        nativeInit(0xB8DFD30D6973E135ULL);
        pushArg(i);
        if ((*(int*)nativeCall()) != 0) {
            nativeInit(0x43A66C31C68491C0ULL);
            pushArg(i);
            int otherPed = *(int*)nativeCall();
            if (otherPed != 0 && otherPed != myPed) {
                nativeInit(0x3FEF770D40960D5AULL);
                pushArg(otherPed);
                pushArg(1);
                Vector3 otherPos = *(Vector3*)nativeCall();
                float dx = myPos.x - otherPos.x;
                float dy = myPos.y - otherPos.y;
                float dz = myPos.z - otherPos.z;
                if (sqrtf(dx * dx + dy * dy + dz * dz) <= maxDist) return 1;
            }
        }
    }
    return 0;
}

void playSearchAnim() {
    nativeInit(0xD80958FC74E988A6ULL);
    int myPed = *(int*)nativeCall();
    const char* dict = "amb@prop_human_bum_bin@idle_b";
    const char* anim = "idle_d";

    nativeInit(0xD3BD40951412FEF6ULL);
    pushArg(dict);
    nativeCall();

    for (int t = 0; t < 30; t++) {
        nativeInit(0xD031A9162D01088CULL);
        pushArg(dict);
        if ((*(int*)nativeCall()) != 0) break;
        scriptWait(10);
    }

    nativeInit(0xEA47FE3719165B94ULL);
    pushArg(myPed);
    pushArg(dict);
    pushArg(anim);
    pushArg(8.0f);
    pushArg(-8.0f);
    pushArg(2500);
    pushArg(48);
    pushArg(0.0f);
    pushArg(0);
    pushArg(0);
    pushArg(0);
    nativeCall();
}

void unlockNearbyDoors(float radius) {
    nativeInit(0x41B4893843BBDB74ULL);
    pushArg("v_policehub");
    nativeCall();

    nativeInit(0xD80958FC74E988A6ULL);
    int myPed = *(int*)nativeCall();
    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(myPed);
    pushArg(1);
    Vector3 myPos = *(Vector3*)nativeCall();

    int objects[1024];
    int count = worldGetAllObjects(objects, 1024);
    int unlocked = 0;

    for (int i = 0; i < count; i++) {
        int obj = objects[i];
        if (obj == 0) continue;
        nativeInit(0x7239B21A38F536BAULL);
        pushArg(obj);
        if ((*(int*)nativeCall()) == 0) continue;

        nativeInit(0x3FEF770D40960D5AULL);
        pushArg(obj);
        pushArg(1);
        Vector3 objPos = *(Vector3*)nativeCall();

        float dx = myPos.x - objPos.x;
        float dy = myPos.y - objPos.y;
        float dz = myPos.z - objPos.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) <= radius) {
            nativeInit(0x9F47B058362C84B5ULL);
            pushArg(obj);
            u32 model = *(u32*)nativeCall();

            nativeInit(0xF82D8F1926A02C3DULL);
            pushArg(model);
            pushArg(objPos.x);
            pushArg(objPos.y);
            pushArg(objPos.z);
            pushArg(0);
            pushArg(0.0f);
            pushArg(0);
            nativeCall();

            nativeInit(0x428CA6DBD1094446ULL);
            pushArg(obj);
            pushArg(0);
            nativeCall();
            unlocked++;
        }
    }
    char buf[64];
    sprintf(buf, "~g~Unlocked %d doors nearby!", unlocked);
    notify(buf);
}

int askAmount() {
    nativeInit(0x00DC833F2568DBF6ULL);
    pushArg(1);
    pushArg("FMMC_KEY_TIP8");
    pushArg("");
    pushArg("");
    pushArg("");
    pushArg("");
    pushArg("");
    pushArg(10);
    nativeCall();

    while (true) {
        scriptWait(0);
        nativeInit(0x0CF2B696BBF945AEULL);
        int status = *(int*)nativeCall();
        if (status == 1) {
            nativeInit(0x8362B09B91893647ULL);
            const char* res = *(const char**)nativeCall();
            if (res && res[0] != '\0') return atoi(res);
            return 0;
        } else if (status == 2 || status == 3) {
            return 0;
        }
    }
}
void ScriptMain() {
    scriptWait(3000);
    int menuMode = 3;
    int selectedIndex = 0;
    bool kDown = false, pDown = false;

    const char* moneyItems[3] = {
        "1. Send Cash (4m)",
        "2. Receive Cash (4m)",
        "3. Check Cash & Bank"
    };

    const char* rpItems[6] = {
        "1. Rob / Seize Cash (3.5m)",
        "2. Lose Seized Cash (3.5m)",
        "3. Confiscate Weapons",
        "4. Unlock Nearby Doors",
        "5. Change Uniform (3 Outfits)",
        "6. Switch Role (Police/Gang/Civil)"
    };

    const char* roleItems[3] = {
        "1. POLICE (3 Uniforms + 4 Weapons)",
        "2. GANG (3 Outfits + 4 Weapons)",
        "3. CIVILIAN (Casual + No Weapons)"
    };

    while (true) {
        scriptWait(0);

        if (GetAsyncKeyState(0x4B) & 0x8000) {
            if (!kDown) {
                kDown = true;
                if (menuMode == 3) selectedIndex = (selectedIndex + 1) % 3;
                else if (menuMode != 1) { menuMode = 1; selectedIndex = 0; }
                else selectedIndex = (selectedIndex + 1) % 3;
            }
        } else { kDown = false; }

        if (GetAsyncKeyState(0x50) & 0x8000) {
            if (!pDown) {
                pDown = true;
                if (menuMode == 3) selectedIndex = (selectedIndex + 1) % 3;
                else if (menuMode != 2) { menuMode = 2; selectedIndex = 0; }
                else selectedIndex = (selectedIndex + 1) % 6;
            }
        } else { pDown = false; }

        if (menuMode == 3) {
            drawRect(0.50f, 0.45f, 0.40f, 0.28f, 0, 0, 0, 225);
            drawText("~y~SELECT YOUR ROLE (K/P: Next | A: Confirm)", 0.32f, 0.33f, 0.42f);
            for (int i = 0; i < 3; i++) {
                char line[64];
                if (i == selectedIndex) sprintf(line, "~g~> %s", roleItems[i]);
                else sprintf(line, "~w~  %s", roleItems[i]);
                drawText(line, 0.32f, 0.39f + (i * 0.05f), 0.44f);
            }

            if (isConfirmPressed()) {
                int roleChoice = selectedIndex;
                menuMode = 0;
                applyRoleAndWeapons(roleChoice);
            }
        }
        else if (menuMode == 1) {
            drawRect(0.18f, 0.28f, 0.24f, 0.22f, 0, 0, 0, 190);
            drawText("~g~MONEY MENU (K: Next | A: Select | X: Close)", 0.07f, 0.18f, 0.36f);
            for (int i = 0; i < 3; i++) {
                char line[64];
                if (i == selectedIndex) sprintf(line, "~y~> %s", moneyItems[i]);
                else sprintf(line, "~w~  %s", moneyItems[i]);
                drawText(line, 0.07f, 0.23f + (i * 0.04f), 0.38f);
            }

            if (isClosePressed()) { menuMode = 0; }
            else if (isConfirmPressed()) {
                int choice = selectedIndex;
                menuMode = 0;
                if (choice == 0) {
                    if (!isPlayerNearby(4.0f)) notify("~r~No player nearby!");
                    else {
                        int amt = askAmount();
                        if (amt > 0) {
                            if (getOnlineWalletCash() >= amt) {
                                removeOnlineCash(amt);
                                char buf[80];
                                sprintf(buf, "~g~Sent $%d! Cash: $%d", amt, getOnlineWalletCash());
                                notify(buf);
                            } else notify("~r~Not enough cash!");
                        }
                    }
                } else if (choice == 1) {
                    if (!isPlayerNearby(4.0f)) notify("~r~No player nearby!");
                    else {
                        int amt = askAmount();
                        if (amt > 0) {
                            addOnlineCash(amt);
                            char buf[80];
                            sprintf(buf, "~g~Received $%d! Cash: $%d", amt, getOnlineWalletCash());
                            notify(buf);
                        }
                    }
                } else if (choice == 2) {
                    char buf[96];
                    sprintf(buf, "~g~Cash: $%d ~w~| ~b~Bank: $%d", getOnlineWalletCash(), getOnlineBankCash());
                    notify(buf);
                }
            }
        }
        else if (menuMode == 2) {
            drawRect(0.20f, 0.34f, 0.28f, 0.34f, 0, 0, 0, 190);
            drawText("~b~POLICE & RP (P: Next | A: Select | X: Close)", 0.07f, 0.18f, 0.36f);
            for (int i = 0; i < 6; i++) {
                char line[64];
                if (i == selectedIndex) sprintf(line, "~y~> %s", rpItems[i]);
                else sprintf(line, "~w~  %s", rpItems[i]);
                drawText(line, 0.07f, 0.23f + (i * 0.04f), 0.38f);
            }

            if (isClosePressed()) { menuMode = 0; }
            else if (isConfirmPressed()) {
                int choice = selectedIndex;
                menuMode = 0;
                if (choice == 0) {
                    if (!isPlayerNearby(3.5f)) notify("~r~No suspect/player nearby!");
                    else {
                        playSearchAnim();
                        int amt = askAmount();
                        if (amt > 0) {
                            addOnlineCash(amt);
                            char buf[80];
                            sprintf(buf, "~g~Robbed/Seized $%d! Cash: $%d", amt, getOnlineWalletCash());
                            notify(buf);
                        }
                    }
                } else if (choice == 1) {
                    if (!isPlayerNearby(3.5f)) notify("~r~No police/robber nearby!");
                    else {
                        int amt = askAmount();
                        if (amt > 0) {
                            int cur = getOnlineWalletCash();
                            int taken = (cur >= amt) ? amt : cur;
                            if (taken > 0) {
                                removeOnlineCash(taken);
                                char buf[80];
                                sprintf(buf, "~r~$%d Seized! Cash: $%d", taken, getOnlineWalletCash());
                                notify(buf);
                            } else notify("~y~You have $0 cash!");
                        }
                    }
                } else if (choice == 2) {
                    seizeAllWeapons();
                    notify("~r~All weapons confiscated!");
                } else if (choice == 3) {
                    unlockNearbyDoors(15.0f);
                } else if (choice == 4) {
                    outfitIndex = (outfitIndex + 1) % 3;
                    applyOutfitOnly();
                } else if (choice == 5) {
                    menuMode = 3;
                    selectedIndex = 0;
                }
            }
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hMod, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hMod);
    return TRUE;
}
