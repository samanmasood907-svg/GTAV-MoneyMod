#include <windows.h>
#include <cstdio>

typedef unsigned long long u64;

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

void notify(const char* text) {
    nativeInit(0x202709F4C58A0424);
    pushArg("STRING");
    nativeCall();

    nativeInit(0x6C188BE134E074AA);
    pushArg(text);
    nativeCall();

    nativeInit(0x2ED7843F8F801023);
    pushArg(false);
    pushArg(true);
    nativeCall();
}

int balance = 5000;

void saveMoney() {
    FILE* f = fopen("MyMoney.ini", "w");
    if (f) {
        fprintf(f, "%d", balance);
        fclose(f);
    }
}

void loadMoney() {
    FILE* f = fopen("MyMoney.ini", "r");
    if (f) {
        fscanf(f, "%d", &balance);
        fclose(f);
    } else {
        saveMoney();
    }
}

void ScriptMain() {
    loadMoney();
    notify("~g~MoneyTransfer ASI Loaded!");

    bool kDown = false, lDown = false, jDown = false;

    while (true) {
        scriptWait(0);

        // دوگمەی K (0x4B): ناردنی $1,000
        if (GetAsyncKeyState(0x4B) & 0x8000) {
            if (!kDown) {
                kDown = true;
                if (balance >= 1000) {
                    balance -= 1000;
                    saveMoney();
                    char buf[64];
                    sprintf(buf, "~g~Sent $1,000! Balance: $%d", balance);
                    notify(buf);
                } else {
                    notify("~r~Not enough money!");
                }
            }
        } else { kDown = false; }

        // دوگمەی L (0x4C): وەرگرتنی $1,000
        if (GetAsyncKeyState(0x4C) & 0x8000) {
            if (!lDown) {
                lDown = true;
                balance += 1000;
                saveMoney();
                char buf[64];
                sprintf(buf, "~g~Received $1,000! Balance: $%d", balance);
                notify(buf);
            }
        } else { lDown = false; }

        // دوگمەی J (0x4A): بینینی باڵانس
        if (GetAsyncKeyState(0x4A) & 0x8000) {
            if (!jDown) {
                jDown = true;
                char buf[64];
                sprintf(buf, "~b~Balance: ~g~$%d", balance);
                notify(buf);
            }
        } else { jDown = false; }
    }
}

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        scriptRegister(hMod, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(hMod);
    }
    return TRUE;
}
