#include <windows.h>
#include <stdio.h>

typedef unsigned long long Hash;
typedef int Ped;
typedef unsigned __int64 UINT64;

#define IMPORT __declspec(dllimport)
IMPORT void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
IMPORT void scriptUnregister(HMODULE module);
IMPORT void scriptWait(unsigned long time);
IMPORT void nativeInit(UINT64 hash);
IMPORT void nativePush64(UINT64 val);
IMPORT PUINT64 nativeCall();

template <typename T>
static inline void nativePush(T val) {
    UINT64 val64 = 0;
    *(T*)(&val64) = val;
    nativePush64(val64);
}

template <typename R>
static inline R invoke(UINT64 hash) {
    nativeInit(hash);
    return *(R*)nativeCall();
}

template <typename R, typename T1>
static inline R invoke(UINT64 hash, T1 p1) {
    nativeInit(hash);
    nativePush(p1);
    return *(R*)nativeCall();
}

template <typename R, typename T1, typename T2>
static inline R invoke(UINT64 hash, T1 p1, T2 p2) {
    nativeInit(hash);
    nativePush(p1);
    nativePush(p2);
    return *(R*)nativeCall();
}

int myBalance = 5000;

void LoadMoney() {
    FILE* f = fopen("MyMoney.ini", "r");
    if (f) {
        fscanf(f, "%d", &myBalance);
        fclose(f);
    } else {
        FILE* fOut = fopen("MyMoney.ini", "w");
        if (fOut) {
            fprintf(fOut, "%d", myBalance);
            fclose(fOut);
        }
    }
}

void SaveMoney() {
    FILE* f = fopen("MyMoney.ini", "w");
    if (f) {
        fprintf(f, "%d", myBalance);
        fclose(f);
    }
}

void ShowNotify(const char* text) {
    invoke<void, const char*>(0x202709F4C58A0424, "STRING");
    invoke<void, const char*>(0x6C188BE134E074AA, text);
    invoke<int, bool, bool>(0x2ED7843F8F801023, false, false);
}

void ScriptMain() {
    LoadMoney();

    while (true) {
        scriptWait(0);

        // دوگمەی G بۆ ناردنی $1,000
        if (GetAsyncKeyState(0x47) & 1) {
            if (myBalance >= 1000) {
                myBalance -= 1000;
                SaveMoney();
                char msg[128];
                sprintf(msg, "~g~Sent $1,000! ~w~Balance: ~g~$%d", myBalance);
                ShowNotify(msg);
            } else {
                ShowNotify("~r~Not enough money ($1,000 required).");
            }
        }

        // دوگمەی H بۆ وەرگرتنی $1,000
        if (GetAsyncKeyState(0x48) & 1) {
            myBalance += 1000;
            SaveMoney();
            char msg[128];
            sprintf(msg, "~g~Received $1,000! ~w~Balance: ~g~$%d", myBalance);
            ShowNotify(msg);
        }

        // دوگمەی M بۆ بینینی باڵانس
        if (GetAsyncKeyState(0x4D) & 1) {
            char msg[128];
            sprintf(msg, "~b~Your Balance: ~g~$%d", myBalance);
            ShowNotify(msg);
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        scriptRegister(hInstance, ScriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(hInstance);
    }
    return TRUE;
}
