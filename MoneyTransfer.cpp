typedef unsigned long long u64;
typedef unsigned long size_t;
typedef struct FILE FILE;

FILE* fopen(const char* filename, const char* mode);
int fprintf(FILE* stream, const char* format, ...);
int fscanf(FILE* stream, const char* format, ...);
int fclose(FILE* stream);
int snprintf(char* str, size_t size, const char* format, ...);
char* getenv(const char* name);

void scriptRegister(void* module, void(*LP_SCRIPT_MAIN)(void));
void scriptUnregister(void* module);
void scriptWait(unsigned long time);
void nativeInit(u64 hash);
void nativePush64(u64 val);
u64* nativeCall(void);

void pushInt(int val) {
    u64 v = 0;
    *(int*)(&v) = val;
    nativePush64(v);
}

void pushStr(const char* val) {
    u64 v = 0;
    *(const char**)(&v) = val;
    nativePush64(v);
}

int isControlPressed(int index, int control) {
    nativeInit(0xF3A21BCD95725A4AULL);
    pushInt(index);
    pushInt(control);
    if ((*(int*)nativeCall()) != 0) return 1;

    nativeInit(0xE2587F8CBBD87B1DULL);
    pushInt(index);
    pushInt(control);
    return (*(int*)nativeCall()) != 0;
}

int isControlJustPressed(int index, int control) {
    nativeInit(0x580417101DDB492FULL);
    pushInt(index);
    pushInt(control);
    if ((*(int*)nativeCall()) != 0) return 1;

    nativeInit(0x91AEF906BCA88877ULL);
    pushInt(index);
    pushInt(control);
    return (*(int*)nativeCall()) != 0;
}

void notify(const char* text) {
    nativeInit(0x202709F4C58A0424ULL);
    pushStr("STRING");
    nativeCall();

    nativeInit(0x6C188BE134E074AAULL);
    pushStr(text);
    nativeCall();

    nativeInit(0x2ED7843F8F801023ULL);
    pushInt(0);
    pushInt(1);
    nativeCall();
}

int balance = 5000;

void getIniPath(char* outPath, size_t size) {
    const char* home = getenv("HOME");
    if (home) {
        snprintf(outPath, size, "%s/Documents/GTAV/MyMoney.ini", home);
    } else {
        snprintf(outPath, size, "MyMoney.ini");
    }
}

void saveMoney(void) {
    char path[512];
    getIniPath(path, sizeof(path));
    FILE* f = fopen(path, "w");
    if (f) {
        fprintf(f, "%d", balance);
        fclose(f);
    }
}

void loadMoney(void) {
    char path[512];
    getIniPath(path, sizeof(path));
    FILE* f = fopen(path, "r");
    if (f) {
        fscanf(f, "%d", &balance);
        fclose(f);
    } else {
        saveMoney();
    }
}

void ScriptMain(void) {
    loadMoney();
    notify("~g~MoneyTransfer Mod Loaded!");

    while (1) {
        scriptWait(0);
        if (isControlPressed(0, 44)) {
            if (isControlJustPressed(0, 27) || isControlJustPressed(0, 172)) {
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
            if (isControlJustPressed(0, 19) || isControlJustPressed(0, 173)) {
                balance += 1000;
                saveMoney();
                char buf[64];
                snprintf(buf, sizeof(buf), "~g~Received $1,000! Balance: $%d", balance);
                notify(buf);
            }
            if (isControlJustPressed(0, 175)) {
                char buf[64];
                snprintf(buf, sizeof(buf), "~b~Balance: ~g~$%d", balance);
                notify(buf);
            }
        }
    }
}

__attribute__((constructor))
void init_mod(void) {
    scriptRegister((void*)&init_mod, ScriptMain);
}

__attribute__((destructor))
void cleanup_mod(void) {
    scriptUnregister((void*)&init_mod);
}
