typedef unsigned long long u64;
typedef unsigned long size_t;
typedef struct FILE FILE;

#define RTLD_DEFAULT ((void*)-2)

void* dlsym(void* handle, const char* symbol);
FILE* fopen(const char* filename, const char* mode);
int fprintf(FILE* stream, const char* format, ...);
int fscanf(FILE* stream, const char* format, ...);
int fclose(FILE* stream);
int snprintf(char* str, size_t size, const char* format, ...);
char* getenv(const char* name);
int usleep(unsigned int usec);
int pthread_create(void** thread, const void* attr, void* (*start_routine)(void*), void* arg);

typedef void (*fn_scriptRegister)(void* module, void(*LP_SCRIPT_MAIN)(void));
typedef void (*fn_scriptWait)(unsigned long time);
typedef void (*fn_nativeInit)(u64 hash);
typedef void (*fn_nativePush64)(u64 val);
typedef u64* (*fn_nativeCall)(void);

fn_scriptRegister p_scriptRegister = 0;
fn_scriptWait p_scriptWait = 0;
fn_nativeInit p_nativeInit = 0;
fn_nativePush64 p_nativePush64 = 0;
fn_nativeCall p_nativeCall = 0;

void pushInt(int val) {
    u64 v = 0;
    *(int*)(&v) = val;
    p_nativePush64(v);
}

void pushStr(const char* val) {
    u64 v = 0;
    *(const char**)(&v) = val;
    p_nativePush64(v);
}

int isControlPressed(int index, int control) {
    p_nativeInit(0xF3A21BCD95725A4AULL);
    pushInt(index);
    pushInt(control);
    if ((*(int*)p_nativeCall()) != 0) return 1;

    p_nativeInit(0xE2587F8CBBD87B1DULL);
    pushInt(index);
    pushInt(control);
    return (*(int*)p_nativeCall()) != 0;
}

int isControlJustPressed(int index, int control) {
    p_nativeInit(0x580417101DDB492FULL);
    pushInt(index);
    pushInt(control);
    if ((*(int*)p_nativeCall()) != 0) return 1;

    p_nativeInit(0x91AEF906BCA88877ULL);
    pushInt(index);
    pushInt(control);
    return (*(int*)p_nativeCall()) != 0;
}

void notify(const char* text) {
    p_nativeInit(0x202709F4C58A0424ULL);
    pushStr("STRING");
    p_nativeCall();

    p_nativeInit(0x6C188BE134E074AAULL);
    pushStr(text);
    p_nativeCall();

    p_nativeInit(0x2ED7843F8F801023ULL);
    pushInt(0);
    pushInt(1);
    p_nativeCall();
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
        p_scriptWait(0);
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

void* wait_and_hook(void* arg) {
    while (1) {
        p_scriptRegister = (fn_scriptRegister)dlsym(RTLD_DEFAULT, "scriptRegister");
        p_scriptWait = (fn_scriptWait)dlsym(RTLD_DEFAULT, "scriptWait");
        p_nativeInit = (fn_nativeInit)dlsym(RTLD_DEFAULT, "nativeInit");
        p_nativePush64 = (fn_nativePush64)dlsym(RTLD_DEFAULT, "nativePush64");
        p_nativeCall = (fn_nativeCall)dlsym(RTLD_DEFAULT, "nativeCall");

        if (p_scriptRegister && p_scriptWait && p_nativeInit && p_nativePush64 && p_nativeCall) {
            p_scriptRegister((void*)&wait_and_hook, ScriptMain);
            break;
        }
        usleep(500000);
    }
    return 0;
}

__attribute__((constructor))
void init_mod(void) {
    void* tid;
    pthread_create(&tid, 0, wait_and_hook, 0);
}
