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

void seizeAllWeapons() {
    nativeInit(0xD80958FC74E988A6ULL);
    int myPed = *(int*)nativeCall();
    nativeInit(0xF25DF915FA38C5F3ULL);
    pushArg(myPed);
    pushArg(1);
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
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);

        if (dist <= radius) {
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

            nativeInit(0x1718DE8E3F2823CAULL);
            pushArg(obj);
            pushArg(1);
            nativeCall();

            if (dist <= 3.2f) {
                nativeInit(0xE83D4F9BA2A38914ULL);
                pushArg(obj);
                float h = *(float*)nativeCall();

                nativeInit(0x8E2530AA8ADA980EULL);
                pushArg(obj);
                pushArg(h + 95.0f);
                nativeCall();
            }
            unlocked++;
        }
    }
    char buf[64];
    sprintf(buf, "~g~Opened %d doors nearby!", unlocked);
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
    notify("~g~KurdRP Menu Loaded! (K: Money | P: Police & Doors)");

    int menuMode = 0;
    int selectedIndex = 0;
    bool kDown = false, pDown = false;

    const char* moneyItems[3] = {
        "1. Send Cash (4m)",
        "2. Receive Cash (4m)",
        "3. Check Cash & Bank"
    };

    const char* rpItems[4] = {
        "1. Rob / Seize Cash (3.5m)",
        "2. Lose Seized Cash (3.5m)",
        "3. Confiscate Weapons",
        "4. Unlock Nearby Doors"
    };

    while (true) {
        scriptWait(0);

        if (GetAsyncKeyState(0x4B) & 0x8000) {
            if (!kDown) {
                kDown = true;
                if (menuMode != 1) {
                    menuMode = 1;
                    selectedIndex = 0;
                } else {
                    selectedIndex = (selectedIndex + 1) % 3;
                }
            }
        } else { kDown = false; }

        if (GetAsyncKeyState(0x50) & 0x8000) {
            if (!pDown) {
                pDown = true;
                if (menuMode != 2) {
                    menuMode = 2;
                    selectedIndex = 0;
                } else {
                    selectedIndex = (selectedIndex + 1) % 4;
                }
            }
        } else { pDown = false; }

        if (menuMode == 1) {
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
            drawRect(0.19f, 0.30f, 0.26f, 0.26f, 0, 0, 0, 190);
            drawText("~b~POLICE & RP (P: Next | A: Select | X: Close)", 0.07f, 0.18f, 0.36f);
            for (int i = 0; i < 4; i++) {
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
