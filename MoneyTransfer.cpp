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

bool isControlPressed(int index, int control) {
    nativeInit(0xF3A21BCD95725A4A);
    pushArg(index);
    pushArg(control);
    return (*(int*)nativeCall()) != 0;
}

bool isControlJustPressed(int index, int control) {
    nativeInit(0x580417101DDB492F);
    pushArg(index);
    pushArg(control);
    return (*(int*)nativeCall()) != 0;
}

void notify(const char* text) {
    nativeInit(0x202709F4C58A0424);
    pushArg(text);
    nativeCall();

    nativeInit(0x6C188BE134E074AA);
    pushArg(text);
    nativeCall();

    nativeInit(0x2ED7843F8F801023);
    pushArg(false);
    pushArg(false);
    nativeCall();
}

int balance = 5000;

void saveMoney() {
    FILE* f = fopen("MyMoney.ini", "w");
    if (f) { fprintf(f, "%d", balance); fclose(f); }
}

void loadMoney() {
    FILE* f = fopen("MyMoney.ini", "r");
    if (f) { fscanf(f, "%d", &balance); fclose(f); }
    else { saveMoney(); }
}

void ScriptMain() {
    loadMoney();
    while (true) {
        scriptWait(0);
        if (isControlPressed(0, 44)) { // RB (Cover)
            if (isControlJustPressed(0, 27)) { // تیری سەرەوە: ناردنی $1,000
                if (balance >= 1000) {
                    balance -= 1000;
                    saveMoney();
                    char buf[64];
                    sprintf_s(buf, "~g~Sent $1,000! Balance: $%d", balance);
                    notify(buf);
                } else {
                    notify("~r~Not enough money!");
                }
            }
            if (isControlJustPressed(0, 19)) { // تیری خوارەوە: وەرگرتنی $1,000
                balance += 1000;
                saveMoney();
                char buf[64];
                sprintf_s(buf, "~g~Received $1,000! Balance: $%d", balance);
                notify(buf);
            }
            if (isControlJustPressed(0, 175)) { // تیری ڕاست: بینینی باڵانس
                char buf[64];
                sprintf_s(buf, "~b~Balance: ~g~$%d", balance);
                notify(buf);
            }
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hMod, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hMod);
    return TRUE;
}
