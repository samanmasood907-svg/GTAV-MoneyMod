#include "sdk/inc/main.h"
#include "sdk/inc/natives.h"
#include <stdio.h>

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
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text);
    UI::_DRAW_NOTIFICATION(false, false);
}

void main() {
    LoadMoney();

    while (true) {
        WAIT(0);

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

        if (GetAsyncKeyState(0x48) & 1) {
            myBalance += 1000;
            SaveMoney();
            char msg[128];
            sprintf(msg, "~g~Received $1,000! ~w~Balance: ~g~$%d", myBalance);
            ShowNotify(msg);
        }

        if (GetAsyncKeyState(0x4D) & 1) {
            char msg[128];
            sprintf(msg, "~b~Your Balance: ~g~$%d", myBalance);
            ShowNotify(msg);
        }
    }
}

void ScriptMain() {
    main();
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
