#include <windows.h>
#include <cstring>

typedef unsigned long long u64;
typedef unsigned int u32;

extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(unsigned long time);
extern "C" __declspec(dllimport) void nativeInit(u64 hash);
extern "C" __declspec(dllimport) void nativePush64(u64 val);
extern "C" __declspec(dllimport) u64* nativeCall();

template <typename T>
void pushArg(T val) {
    u64 v = 0;
    std::memcpy(&v, &val, sizeof(T));
    nativePush64(v);
}

u32 getHashKey(const char* str) {
    nativeInit(0xD24D37CC275948CCULL); // GET_HASH_KEY
    pushArg(str);
    return *(u32*)nativeCall();
}

void notify(const char* text) {
    nativeInit(0x202709F4C58A0424ULL);
    pushArg("STRING");
    nativeCall();

    nativeInit(0x6C188BE134E074AAULL);
    pushArg(text);
    nativeCall();

    nativeInit(0x2ED7843F8F801023ULL);
    pushArg(0); pushArg(1);
    nativeCall();
}

u32 savedGangModel = 0;

bool isGangModel(u32 model) {
    if (model == getHashKey("g_m_y_famca_01")) return true;
    if (model == getHashKey("g_m_y_ballaorig_01")) return true;
    if (model == getHashKey("g_m_y_mexgoon_01")) return true;
    return false;
}

bool isPlayerGang() {
    nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
    int ped = *(int*)nativeCall();

    nativeInit(0x9F47B058362C84B5ULL); // GET_ENTITY_MODEL
    pushArg(ped);
    u32 currentModel = *(u32*)nativeCall();

    if (isGangModel(currentModel)) {
        savedGangModel = currentModel;
        return true;
    }
    return false;
}

void respawnAtGangHouse(u32 gangModel) {
    // 1. چاوەڕێکردن تا یارییەکە یاریزان زیندوو دەکاتەوە (دوای شاشەی Wasted)
    while (true) {
        scriptWait(200);
        nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
        int ped = *(int*)nativeCall();

        nativeInit(0x5F9532F3B5CC2551ULL); // IS_ENTITY_DEAD
        pushArg(ped);
        pushArg(0);
        int isDead = *(int*)nativeCall();

        nativeInit(0x70223823A3E87970ULL); // IS_PLAYER_BEING_ARRESTED
        nativeInit(0x4F8644AF03D0E0D6ULL); // PLAYER_ID
        int player = *(int*)nativeCall();

        nativeInit(0x388A47C51ABDAC8EULL); // IS_PLAYER_DEAD
        pushArg(player);
        int isPlayerDead = *(int*)nativeCall();

        if (isDead == 0 && isPlayerDead == 0) {
            break;
        }
    }

    scriptWait(500);

    // 2. گەڕاندنەوەی جلوبەرگ و مۆدێلی چەتەکە ئەگەر یارییەکە گۆڕیبێتی
    nativeInit(0x4F8644AF03D0E0D6ULL); // PLAYER_ID
    int player = *(int*)nativeCall();

    nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
    int ped = *(int*)nativeCall();

    nativeInit(0x9F47B058362C84B5ULL); // GET_ENTITY_MODEL
    pushArg(ped);
    u32 currentModel = *(u32*)nativeCall();

    if (currentModel != gangModel && gangModel != 0) {
        nativeInit(0x963D27A58DF860ACULL); // REQUEST_MODEL
        pushArg(gangModel);
        nativeCall();

        for (int i = 0; i < 300; i++) {
            nativeInit(0x98A4EB5D89A0C952ULL);
            pushArg(gangModel);
            if ((*(int*)nativeCall()) != 0) break;
            scriptWait(10);
        }

        nativeInit(0x00A1CADD00108836ULL); // SET_PLAYER_MODEL
        pushArg(player);
        pushArg(gangModel);
        nativeCall();

        nativeInit(0xD80958FC74E988A6ULL);
        ped = *(int*)nativeCall();

        nativeInit(0x45EEE61580806D63ULL); // SET_PED_DEFAULT_COMPONENT_VARIATION
        pushArg(ped);
        nativeCall();

        nativeInit(0xE532F5D78798DAABULL);
        pushArg(gangModel);
        nativeCall();
    }

    // 3. گواستنەوەی یاریزانەکە بۆ بەردەم خانووی چەتەکان (Forum Drive)
    float rx = -18.5f;
    float ry = -1448.0f;
    float rz = 30.6f;

    nativeInit(0x07503F7948F491A7ULL); // REQUEST_COLLISION_AT_COORD
    pushArg(rx); pushArg(ry); pushArg(rz);
    nativeCall();

    nativeInit(0x06843DA7060A026BULL); // SET_ENTITY_COORDS
    pushArg(ped);
    pushArg(rx); pushArg(ry); pushArg(rz);
    pushArg(0); pushArg(0); pushArg(0); pushArg(1);
    nativeCall();

    nativeInit(0x8E2530AA8ADA980EULL); // SET_ENTITY_HEADING
    pushArg(ped);
    pushArg(320.0f); // ڕووی لە خانووەکەیە
    nativeCall();

    // لابردنی ئەستێرەی پۆلیس دوای زیندووبوونەوە
    nativeInit(0xE20B3A342B438137ULL); // CLEAR_PLAYER_WANTED_LEVEL
    pushArg(player);
    nativeCall();

    notify("~r~Respawned at Gang Hideout!");
}

void setGangDoorsLocked(bool locked) {
    u32 frontDoorModel = getHashKey("v_ilev_fa_frontdoor");
    u32 backDoorModel  = getHashKey("v_ilev_fa_backdoor");

    nativeInit(0x6F8838D03D1DC226ULL);
    pushArg((u32)0x11223344);
    pushArg(frontDoorModel);
    pushArg(-14.86892f); pushArg(-1441.182f); pushArg(31.19323f);
    pushArg(0); pushArg(0); pushArg(0);
    nativeCall();

    nativeInit(0x6F8838D03D1DC226ULL);
    pushArg((u32)0x11223345);
    pushArg(backDoorModel);
    pushArg(-14.0725f); pushArg(-1427.648f); pushArg(31.19323f);
    pushArg(0); pushArg(0); pushArg(0);
    nativeCall();

    int state = locked ? 1 : 0;

    nativeInit(0x6BAB9442830C7F53ULL);
    pushArg((u32)0x11223344);
    pushArg(state);
    pushArg(0); pushArg(1);
    nativeCall();

    nativeInit(0x6BAB9442830C7F53ULL);
    pushArg((u32)0x11223345);
    pushArg(state);
    pushArg(0); pushArg(1);
    nativeCall();
}

void createRedGangBlip() {
    nativeInit(0x5A039BB0BCA604B6ULL);
    pushArg(-14.3f); pushArg(-1441.2f); pushArg(31.1f);
    int blip = *(int*)nativeCall();

    nativeInit(0xDF735600A4696DAFULL);
    pushArg(blip); pushArg(84);
    nativeCall();

    nativeInit(0x03D7FB09E75D6B7EULL);
    pushArg(blip); pushArg(1);
    nativeCall();

    nativeInit(0xD38744167B2FA257ULL);
    pushArg(blip); pushArg(1.2f);
    nativeCall();

    nativeInit(0xBE8BE4FE60E27B72ULL);
    pushArg(blip); pushArg(0);
    nativeCall();

    nativeInit(0xF9113A30DE5C6670ULL);
    pushArg("STRING");
    nativeCall();

    nativeInit(0x6C188BE134E074AAULL);
    pushArg("Gang Hideout");
    nativeCall();

    nativeInit(0xBC38B49BCB83BC9BULL);
    pushArg(blip);
    nativeCall();
}

void ScriptMain() {
    scriptWait(3500);
    createRedGangBlip();

    bool wasGangBeforeDeath = false;

    while (true) {
        scriptWait(250);

        nativeInit(0xD80958FC74E988A6ULL); // PLAYER_PED_ID
        int ped = *(int*)nativeCall();

        nativeInit(0x4F8644AF03D0E0D6ULL); // PLAYER_ID
        int player = *(int*)nativeCall();

        nativeInit(0x5F9532F3B5CC2551ULL); // IS_ENTITY_DEAD
        pushArg(ped);
        pushArg(0);
        int isDead = *(int*)nativeCall();

        nativeInit(0x388A47C51ABDAC8EULL); // IS_PLAYER_DEAD
        pushArg(player);
        int isPlayerDead = *(int*)nativeCall();

        if (isDead == 0 && isPlayerDead == 0) {
            if (isPlayerGang()) {
                wasGangBeforeDeath = true;
                setGangDoorsLocked(false);
            } else {
                wasGangBeforeDeath = false;
                savedGangModel = 0;
                setGangDoorsLocked(true);
            }
        } else {
            // یاریزان مردووە! ئەگەر پێش مردن چەتە بووبێت، لە شوێنی چەتەکان زیندووی دەکاتەوە
            if (wasGangBeforeDeath && savedGangModel != 0) {
                respawnAtGangHouse(savedGangModel);
                setGangDoorsLocked(false);
            }
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hMod, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hMod);
    return TRUE;
}
