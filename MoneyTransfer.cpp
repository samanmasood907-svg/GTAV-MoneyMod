#include <cstdio>
#include <cstdlib>
#include <string>

typedef unsigned long long u64;

extern "C" void scriptRegister(void* module, void(*LP_SCRIPT_MAIN)());
extern "C" void scriptUnregister(void* module);
extern "C" void scriptWait(unsigned long time);
extern "C" void nativeInit(u64 hash);
extern "C" void nativePush64(u64 val);
extern "C" u64* nativeCall();

template <typename T>
void pushArg(T val) {
    u64 v = 0;
    *(T*)(&v) = val;
    nativePush64(v);
}

// پشکنینی دوگمەکان بە هەردوو شێوازی ئاسایی و ناچالاککراو (بۆ دوگمەکانی سەر شاشەی مۆبایل)
bool isControlPressed(int index, int control) {
    nativeInit(0xF3A21BCD95725A4A); // IS_CONTROL_PRESSED
    pushArg(index);
    pushArg(control);
    if ((*(int*)nativeCall()) != 0) return true;

    nativeInit(0xE2587F8CBBD87B1D); // IS_DISABLED_CONTROL_PRESSED
    pushArg(index);
    pushArg(control);
    return (*(int*)nativeCall()) != 0;
}

bool isControlJustPressed(int index, int control) {
    nativeInit(0x580417101DDB492F); // IS_CONTROL_JUST_PRESSED
    pushArg(index);
    pushArg(control);
    if ((*(int*)nativeCall()) != 0) return true;

    nativeInit(0x91AEF906BCA88877); // IS_DISABLED_CONTROL_JUST_PRESSED
    pushArg(index);
    pushArg(control);
    return (*(int*)nativeCall()) != 0;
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

std::string getIniPath() {
    const char* home = getenv("HOME");
    if (home) {
        return std::string(home) + "/Documents/GTAV/MyMoney.ini";
    }
    return "MyMoney.ini";
}

void saveMoney() {
    FILE* f = fopen(getIniPath().c_str(), "w");
    if (f) {
        fprintf(f, "%d", balance);
        fclose(f);
    }
}

void loadMoney() {
    FILE* f = fopen(getIniPath().c_str(), "r");
    if (f) {
        fscanf(f, "%d", &balance);
        fclose(f);
    } else {
        saveMoney();
    }
}

void ScriptMain() {
    loadMoney();
    notify("~g~MoneyTransfer Mod Loaded!");

    while (true) {
        scriptWait(0);
        if (isControlPressed(0, 44)) { // RB (Cover)
            if (isControlJustPressed(0, 27) || isControlJustPressed(0, 172)) { // تیری سەرەوە: ناردنی $1,000
                if (balance >= 1000) {
                    balance -= 1000;
                    saveMoney();
                    char buf[64];
                    snprintf(buf, sizeof(buf), "~g~Sent $1,000! Balance: $%d", balance);
                    notify(buf);
                } else {
                    notify("~r~Not enough money!");
                }
            }
            if (isControlJustPressed(0, 19) || isControlJustPressed(0, 173)) { // تیری خوارەوە: وەرگرتنی $1,000
                balance += 1000;
                saveMoney();
                char buf[64];
                snprintf(buf, sizeof(buf), "~g~Received $1,000! Balance: $%d", balance);
                notify(buf);
            }
            if (isControlJustPressed(0, 175)) { // تیری ڕاست: بینینی باڵانس
                char buf[64];
                snprintf(buf, sizeof(buf), "~b~Balance: ~g~$%d", balance);
                notify(buf);
            }
        }
    }
}

// خاڵی دەستپێک بۆ سیستەمی iOS
__attribute__((constructor))
void init_mod() {
    scriptRegister((void*)&init_mod, ScriptMain);
}

__attribute__((destructor))
void cleanup_mod() {
    scriptUnregister((void*)&init_mod);
}
