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
    nativeInit(0xA40F9C2623F6A8B5ULL); // NETWORK_GET_VC_WALLET_BALANCE
    pushArg(-1);
    int w = *(int*)nativeCall();
    if (w > 0) return w;

    nativeInit(0xA40F9C2623F6A8B5ULL);
    pushArg(0);
    return *(int*)nativeCall();
}

int getOnlineBankCash() {
    nativeInit(0x76EF28DA05EA395AULL); // NETWORK_GET_VC_BANK_BALANCE
    return *(int*)nativeCall();
}

void addOnlineCash(int amount) {
    if (amount <= 0) return;
    nativeInit(0x821418C727FCACD7ULL); // NETWORK_EARN_FROM_ROCKSTAR
    pushArg(amount);
    nativeCall();
}

void removeOnlineCash(int amount) {
    if (amount <= 0) return;
    nativeInit(0x289016EC778D60E0ULL); // NETWORK_SPENT_CASH_DROP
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

int isPlayerNearby(float maxDist) {
    nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
    int myPed = *(int*)nativeCall();

    nativeInit(0x4F8644AF03D0E0D6ULL); // PLAYER_ID
    int myId = *(int*)nativeCall();

    nativeInit(0x3FEF770D40960D5AULL); // GET_ENTITY_COORDS
    pushArg(myPed);
    pushArg(1);
    Vector3 myPos = *(Vector3*)nativeCall();

    for (int i = 0; i < 32; i++) {
        if (i == myId) continue;

        nativeInit(0xB8DFD30D6973E135ULL); // NETWORK_IS_PLAYER_ACTIVE
        pushArg(i);
        if ((*(int*)nativeCall()) != 0) {
            nativeInit(0x43A66C31C68491C0ULL); // GET_PLAYER_PED
            pushArg(i);
            int otherPed = *(int*)nativeCall();

            if (otherPed != 0 && otherPed != myPed) {
                nativeInit(0x3FEF770D40960D5AULL); // GET_ENTITY_COORDS
                pushArg(otherPed);
                pushArg(1);
                Vector3 otherPos = *(Vector3*)nativeCall();

                float dx = myPos.x - otherPos.x;
                float dy = myPos.y - otherPos.y;
                float dz = myPos.z - otherPos.z;
                float dist = sqrtf(dx * dx + dy * dy + dz * dz);

                if (dist <= maxDist) return 1;
            }
        }
    }
    return 0;
}

int askAmount() {
    nativeInit(0x00DC833F2568DBF6ULL); // DISPLAY_ONSCREEN_KEYBOARD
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
        nativeInit(0x0CF2B696BBF945AEULL); // UPDATE_ONSCREEN_KEYBOARD
        int status = *(int*)nativeCall();

        if (status == 1) {
            nativeInit(0x8362B09B91893647ULL); // GET_ONSCREEN_KEYBOARD_RESULT
            const char* res = *(const char**)nativeCall();
            if (res && res[0] != '\0') return atoi(res);
            return 0;
        } else if (status == 2 || status == 3) {
            return 0;
        }
    }
}

void ScriptMain() {
    notify("~g~GTA Online Cash Transfer Ready!");
    bool kDown = false, lDown = false, jDown = false;

    while (true) {
        scriptWait(0);

        // دوگمەی K: ناردنی کاش بۆ یاریزانی نزیک
        if (GetAsyncKeyState(0x4B) & 0x8000) {
            if (!kDown) {
                kDown = true;
                if (!isPlayerNearby(4.0f)) {
                    notify("~r~No player nearby!");
                } else {
                    int amt = askAmount();
                    if (amt > 0) {
                        int current = getOnlineWalletCash();
                        if (current >= amt) {
                            removeOnlineCash(amt);
                            char buf[80];
                            sprintf(buf, "~g~Sent $%d! Cash: $%d", amt, getOnlineWalletCash());
                            notify(buf);
                        } else {
                            notify("~r~Not enough cash!");
                        }
                    }
                }
            }
        } else { kDown = false; }

        // دوگمەی L: وەرگرتنی کاش لە یاریزانی نزیک
        if (GetAsyncKeyState(0x4C) & 0x8000) {
            if (!lDown) {
                lDown = true;
                if (!isPlayerNearby(4.0f)) {
                    notify("~r~No player nearby!");
                } else {
                    int amt = askAmount();
                    if (amt > 0) {
                        addOnlineCash(amt);
                        char buf[80];
                        sprintf(buf, "~g~Received $%d! Cash: $%d", amt, getOnlineWalletCash());
                        notify(buf);
                    }
                }
            }
        } else { lDown = false; }

        // دوگمەی J: بینینی کاش و بانکی ئۆنڵاین
        if (GetAsyncKeyState(0x4A) & 0x8000) {
            if (!jDown) {
                jDown = true;
                char buf[96];
                sprintf(buf, "~g~Cash: $%d ~w~| ~b~Bank: $%d", getOnlineWalletCash(), getOnlineBankCash());
                notify(buf);
            }
        } else { jDown = false; }
    }
}

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hMod, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hMod);
    return TRUE;
}
