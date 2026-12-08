#include <windows.h>
#include <cstdio>

typedef unsigned long long UINT64;
typedef int Entity;
typedef int Ped;
typedef int Vehicle;
typedef int Blip;
typedef DWORD Hash;

struct Vector3 {
    float x; DWORD _px;
    float y; DWORD _py;
    float z; DWORD _pz;
};

extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(DWORD time);
extern "C" __declspec(dllimport) void nativeInit(UINT64 hash);
extern "C" __declspec(dllimport) void nativePush64(UINT64 val);
extern "C" __declspec(dllimport) PUINT64 nativeCall();

template<typename T> inline void nativePush(T val) { UINT64 val64 = 0; *(T*)(&val64) = val; nativePush64(val64); }
template<typename R> inline R invoke(UINT64 hash) { nativeInit(hash); return *(R*)nativeCall(); }
template<typename R, typename T1> inline R invoke(UINT64 hash, T1 p1) { nativeInit(hash); nativePush(p1); return *(R*)nativeCall(); }
template<typename R, typename T1, typename T2> inline R invoke(UINT64 hash, T1 p1, T2 p2) { nativeInit(hash); nativePush(p1); nativePush(p2); return *(R*)nativeCall(); }
template<typename R, typename T1, typename T2, typename T3> inline R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3) { nativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); return *(R*)nativeCall(); }
template<typename R, typename T1, typename T2, typename T3, typename T4> inline R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4) { nativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4); return *(R*)nativeCall(); }
template<typename R, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
inline R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4, T5 p5, T6 p6, T7 p7) {
    nativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4); nativePush(p5); nativePush(p6); nativePush(p7);
    return *(R*)nativeCall();
}

void DrawMarkerNative(int type, float x, float y, float z, float sx, float sy, float sz, int r, int g, int b, int a) {
    nativeInit(0x28477EC23D892089); nativePush(type);
    nativePush(x); nativePush(y); nativePush(z);
    nativePush(0.0f); nativePush(0.0f); nativePush(0.0f);
    nativePush(0.0f); nativePush(0.0f); nativePush(0.0f);
    nativePush(sx); nativePush(sy); nativePush(sz);
    nativePush(r); nativePush(g); nativePush(b); nativePush(a);
    nativePush(0); nativePush(1); nativePush(2); nativePush(0);
    nativePush((UINT64)0); nativePush((UINT64)0); nativePush(0);
    nativeCall();
}

void DrawTextScreen(const char* text, float x, float y, float scale, int r, int g, int b, int a) {
    invoke<int>(0x66E0276CC5F6B9DA, 4);
    invoke<int>(0x07C837F9A01C34C9, scale, scale);
    invoke<int>(0xBE6B23FFA53FB442, r, g, b, a);
    invoke<int>(0x2513DFB0FB8400FE);
    nativeInit(0x25FBB336DF1804CB); nativePush("STRING"); nativeCall();
    nativeInit(0x6C188BE134E074AA); nativePush(text); nativeCall();
    nativeInit(0xCD015E5BB0D96A57); nativePush(x); nativePush(y); nativeCall();
}

void DrawRectScreen(float x, float y, float w, float h, int r, int g, int b, int a) {
    nativeInit(0x3A618A217E5154F0);
    nativePush(x); nativePush(y); nativePush(w); nativePush(h);
    nativePush(r); nativePush(g); nativePush(b); nativePush(a);
    nativeCall();
}

void ShowNotify(const char* text) {
    nativeInit(0x202709F4C58A0424); nativePush("STRING"); nativeCall();
    nativeInit(0x6C188BE134E074AA); nativePush(text); nativeCall();
    nativeInit(0x2ED7843F8F801023); nativePush(0); nativePush(0); nativeCall();
}

void ShowHelp(const char* text) {
    nativeInit(0x8509B634FBE7DA11); nativePush("STRING"); nativeCall();
    nativeInit(0x6C188BE134E074AA); nativePush(text); nativeCall();
    nativeInit(0x238FFE5C7B0498A6); nativePush(0); nativePush(0); nativePush(1); nativePush(-1); nativeCall();
}

void ShowSubtitle(const char* text, int duration) {
    nativeInit(0xB87A37EEB7FAA67D); nativePush("STRING"); nativeCall();
    nativeInit(0x6C188BE134E074AA); nativePush(text); nativeCall();
    nativeInit(0x9D77056A530643B5); nativePush(duration); nativePush(1); nativeCall();
}

void ChangePlayerSkin(const char* modelName) {
    Hash model = invoke<Hash>(0xD24D37CC275948CC, modelName);
    if (invoke<BOOL>(0xC0296A2EDF545E92, model)) {
        invoke<int>(0x963D27A58DF860AC, model);
        while (!invoke<BOOL>(0x98A4EB5D89A0C952, model)) scriptWait(0);
        int playerIdx = invoke<int>(0x4F8644AF03D0E0D6);
        invoke<int>(0x00A1CADD00108836, playerIdx, model);
        invoke<int>(0xE532F5D78798DAAB, model);
    }
}
float dealerX   = -43.5f,  dealerY   = -1098.5f, dealerZ   = 26.4f;
float sellZoneX = -27.5f,  sellZoneY = -1082.0f, sellZoneZ = 26.6f;
float washX     = 47.5f,   washY     = -1392.0f, washZ     = 29.3f;
float customX   = -356.5f, customY   = -134.8f,  customZ   = 39.0f;
float pump1X    = -72.5f,  pump1Y    = -1758.5f, pump1Z    = 29.5f;
float pump2X    = -67.5f,  pump2Y    = -1764.5f, pump2Z    = 29.5f;
float policeShopX = 454.5f,  policeShopY = -991.5f,  policeShopZ = 30.7f;
float gangShopX   = 106.5f,  gangShopY   = -1941.5f, gangShopZ   = 20.8f;

struct CarItem { const char* category; const char* name; const char* model; int price; };
CarItem shopCars[8] = {
    { "[SUPER]",   "T20 Hypercar",        "t20",       200000 },
    { "[SUPER]",   "Zentorno V12",        "zentorno",  150000 },
    { "[SUPER]",   "Adder Bugatti",       "adder",     180000 },
    { "[SPORTS]",  "Elegy RH8 (GTR)",     "elegy",     65000  },
    { "[ARMORED]", "Kuruma Armored",      "kuruma2",   95000  },
    { "[BMW]",     "Sentinel XS (M3)",    "sentinel2", 45000  },
    { "[SUV]",     "Baller Range Rover",  "baller3",   55000  },
    { "[PICKUP]",  "Toyota Hilux Rebel",  "rebel2",    30000  }
};

struct GasOption { const char* label; float addAmount; int price; };
GasOption gasOptions[3] = {
    { "1. Tozek Banzin (+20%)", 20.0f,  30  },
    { "2. Niwa Banzin (+50%)",  50.0f,  70  },
    { "3. Full Banzin (100%)",  100.0f, 120 }
};

struct OutfitItem { const char* name; const char* model; int price; };
OutfitItem policeOutfits[4] = {
    { "1. Polici Asayi (LSPD)",     "s_m_y_cop_01",       500  },
    { "2. Polici Hatucho (HWAY)",   "s_m_y_hwaycop_01",   750  },
    { "3. Hezi Taybat (SWAT)",      "s_m_y_swat_01",      1500 },
    { "4. Pshknar (FIB Agent)",     "s_m_m_fibsec_01",    1200 }
};

OutfitItem gangOutfits[4] = {
    { "1. Gangi Sawz (Families)",   "g_m_y_famca_01",     400  },
    { "2. Gangi Mor (Ballas)",      "g_m_y_ballaorig_01", 400  },
    { "3. Gangi Zard (Vagos)",      "g_m_y_mexgoon_01",   400  },
    { "4. Mafia & Gangster",        "g_m_m_chicold_01",   850  }
};

int selectedCar = 0;
int selectedGas = 2;
int selectedPolOutfit = 0;
int selectedGangOutfit = 0;

Vehicle previewVeh = 0;
bool inDealerZone = false;
Vehicle currentTrackedVeh = 0;
float currentFuel = 100.0f;
int blinkTick = 0;

bool offerSent = false;
int offerTimer = 0;
int sellPrice = 50000;
int minSellPrice = 10000;
int maxSellPrice = 200000;
bool blipsCreated = false;

int GetPlayerMoney() {
    Ped p = invoke<Ped>(0xD80958FC74E988A6);
    Hash pHash = invoke<Hash>(0x9F47B058362C84B5, p);
    Hash stat = invoke<Hash>(0xD24D37CC275948CC, "SP0_TOTAL_CASH");
    if (pHash == invoke<Hash>(0xD24D37CC275948CC, "player_one")) stat = invoke<Hash>(0xD24D37CC275948CC, "SP1_TOTAL_CASH");
    else if (pHash == invoke<Hash>(0xD24D37CC275948CC, "player_two")) stat = invoke<Hash>(0xD24D37CC275948CC, "SP2_TOTAL_CASH");
    int money = 0;
    invoke<BOOL>(0x767FBC2AC802EF3D, stat, &money, -1);
    return money;
}

void SetPlayerMoney(int amount) {
    Ped p = invoke<Ped>(0xD80958FC74E988A6);
    Hash pHash = invoke<Hash>(0x9F47B058362C84B5, p);
    Hash stat = invoke<Hash>(0xD24D37CC275948CC, "SP0_TOTAL_CASH");
    if (pHash == invoke<Hash>(0xD24D37CC275948CC, "player_one")) stat = invoke<Hash>(0xD24D37CC275948CC, "SP1_TOTAL_CASH");
    else if (pHash == invoke<Hash>(0xD24D37CC275948CC, "player_two")) stat = invoke<Hash>(0xD24D37CC275948CC, "SP2_TOTAL_CASH");
    invoke<BOOL>(0xB3271D7AB655B441, stat, amount, 1);
}

void AddMapBlip(float x, float y, float z, int sprite, int color, const char* name) {
    Blip b = invoke<Blip>(0x5A039BB0BCA604B6, x, y, z);
    invoke<int>(0xDF735600A4696DAF, b, sprite);
    invoke<int>(0x03D7FB09E75D6B7E, b, color);
    nativeInit(0xF9113A30DE5C6670); nativePush("STRING"); nativeCall();
    nativeInit(0x6C188BE134E074AA); nativePush(name); nativeCall();
    nativeInit(0xBC38B49BCB83BC9B); nativePush(b); nativeCall();
}

void SpawnPreviewCar(const char* modelName) {
    if (invoke<BOOL>(0x7239B21A38F536BA, previewVeh)) invoke<int>(0xEA386986E786A54F, &previewVeh);
    Hash model = invoke<Hash>(0xD24D37CC275948CC, modelName);
    invoke<int>(0x963D27A58DF860AC, model);
    while (!invoke<BOOL>(0x98A4EB5D89A0C952, model)) scriptWait(0);
    previewVeh = invoke<Vehicle>(0xAF35D0D2583051B0, model, dealerX - 4.5f, dealerY + 2.0f, dealerZ, 120.0f, 0, 0);
    invoke<int>(0x428CA6DBD1094446, previewVeh, 1);
    invoke<int>(0x3882114BDE571AD4, previewVeh, 1);
    invoke<int>(0xE532F5D78798DAAB, model);
}

void DrawVehicleDashboard(float speedKmh, float fuel, float engHealth) {
    blinkTick = (blinkTick + 1) % 30;
    float boxX = 0.50f, boxY = 0.90f;
    DrawRectScreen(boxX, boxY, 0.28f, 0.11f, 10, 12, 18, 210);
    DrawRectScreen(boxX, boxY - 0.055f, 0.28f, 0.004f, 0, 180, 255, 255);

    char spdTxt[40]; sprintf(spdTxt, "%d KM/H", (int)speedKmh);
    DrawTextScreen(spdTxt, boxX - 0.125f, boxY - 0.045f, 0.52f, 255, 255, 255, 255);
    float spdRatio = (speedKmh / 240.0f > 1.0f) ? 1.0f : speedKmh / 240.0f;
    DrawRectScreen(boxX - 0.055f, boxY + 0.005f, 0.13f, 0.012f, 40, 40, 50, 255);
    DrawRectScreen((boxX - 0.12f) + (0.13f * spdRatio * 0.5f), boxY + 0.005f, 0.13f * spdRatio, 0.012f, 0, 180, 255, 255);

    char fuelTxt[40]; sprintf(fuelTxt, "FUEL: %d%%", (int)fuel);
    int fR = (fuel > 25.0f) ? 50 : 255, fG = (fuel > 25.0f) ? 230 : 50;
    DrawTextScreen(fuelTxt, boxX + 0.035f, boxY - 0.040f, 0.38f, fR, fG, 50, 255);
    float fuelRatio = fuel / 100.0f;
    DrawRectScreen(boxX + 0.075f, boxY + 0.005f, 0.10f, 0.012f, 40, 40, 50, 255);
    DrawRectScreen((boxX + 0.025f) + (0.10f * fuelRatio * 0.5f), boxY + 0.005f, 0.10f * fuelRatio, 0.012f, fR, fG, 50, 255);

    if (engHealth < 700.0f) {
        if (blinkTick < 18) {
            DrawRectScreen(boxX - 0.06f, boxY + 0.032f, 0.12f, 0.024f, 220, 20, 20, 230);
            DrawTextScreen("[!] ENGINE", boxX - 0.105f, boxY + 0.020f, 0.33f, 255, 255, 255, 255);
        }
    } else DrawTextScreen("ENGINE OK", boxX - 0.115f, boxY + 0.020f, 0.32f, 100, 255, 120, 200);

    if (fuel <= 20.0f && blinkTick < 18) {
        DrawRectScreen(boxX + 0.07f, boxY + 0.032f, 0.11f, 0.024f, 255, 140, 0, 230);
        DrawTextScreen("[!] LOW FUEL", boxX + 0.025f, boxY + 0.020f, 0.32f, 255, 255, 255, 255);
    }
}

void DrawCarShopList() {
    DrawRectScreen(0.18f, 0.42f, 0.30f, 0.52f, 15, 15, 20, 215);
    DrawRectScreen(0.18f, 0.18f, 0.30f, 0.05f, 0, 180, 80, 240);
    DrawTextScreen("PESHANGAY SAYARA (PDM)", 0.05f, 0.165f, 0.45f, 255, 255, 255, 255);
    for (int i = 0; i < 8; i++) {
        float yPos = 0.22f + (i * 0.048f);
        if (i == selectedCar) DrawRectScreen(0.18f, yPos + 0.015f, 0.29f, 0.042f, 0, 200, 90, 180);
        char line[120]; sprintf(line, "%s %s  -  $%d", shopCars[i].category, shopCars[i].name, shopCars[i].price);
        DrawTextScreen(line, 0.045f, yPos, 0.36f, 255, 255, 255, 255);
    }
    DrawTextScreen("Up/Down: Halbzhira | E/Use: Krin", 0.045f, 0.62f, 0.35f, 100, 255, 100, 255);
}

void DrawGasMenu() {
    DrawRectScreen(0.18f, 0.35f, 0.28f, 0.28f, 15, 15, 20, 220);
    DrawRectScreen(0.18f, 0.23f, 0.28f, 0.045f, 200, 30, 30, 240);
    DrawTextScreen("BANZINXANA (GAS STATION)", 0.055f, 0.215f, 0.42f, 255, 255, 255, 255);
    for (int i = 0; i < 3; i++) {
        float yPos = 0.27f + (i * 0.052f);
        if (i == selectedGas) DrawRectScreen(0.18f, yPos + 0.015f, 0.27f, 0.044f, 220, 50, 50, 190);
        char line[100]; sprintf(line, "%s  -  $%d", gasOptions[i].label, gasOptions[i].price);
        DrawTextScreen(line, 0.05f, yPos, 0.37f, 255, 255, 255, 255);
    }
    DrawTextScreen("Up/Down: Gorin | E/Use: Prkrdn", 0.05f, 0.44f, 0.34f, 255, 180, 180, 255);
}

void DrawOutfitShop(const char* title, OutfitItem* items, int selectedIdx, int r, int g, int b) {
    DrawRectScreen(0.18f, 0.38f, 0.29f, 0.34f, 15, 15, 20, 220);
    DrawRectScreen(0.18f, 0.23f, 0.29f, 0.045f, r, g, b, 240);
    DrawTextScreen(title, 0.055f, 0.215f, 0.42f, 255, 255, 255, 255);
    for (int i = 0; i < 4; i++) {
        float yPos = 0.27f + (i * 0.052f);
        if (i == selectedIdx) DrawRectScreen(0.18f, yPos + 0.015f, 0.28f, 0.044f, r, g, b, 190);
        char line[100]; sprintf(line, "%s  -  $%d", items[i].name, items[i].price);
        DrawTextScreen(line, 0.05f, yPos, 0.37f, 255, 255, 255, 255);
    }
    DrawTextScreen("Up/Down: Halbzhira | E/Use: Krin", 0.05f, 0.49f, 0.34f, 220, 220, 220, 255);
}
void ScriptMain() {
    while (true) {
        if (!blipsCreated) {
            AddMapBlip(dealerX, dealerY, dealerZ, 225, 2, "Peshangay Sayara (Krin)");
            AddMapBlip(sellZoneX, sellZoneY, sellZoneZ, 225, 27, "Froshtni Sayara ba Hawre");
            AddMapBlip(pump1X, pump1Y, pump1Z, 361, 1, "Banzinxana");
            AddMapBlip(washX, washY, washZ, 100, 3, "Ghasli Sayara");
            AddMapBlip(customX, customY, customZ, 72, 5, "Fitar & Custom");
            AddMapBlip(policeShopX, policeShopY, policeShopZ, 73, 38, "Shopping Jli Police");
            AddMapBlip(gangShopX, gangShopY, gangShopZ, 73, 17, "Shopping Jli Gang");
            blipsCreated = true;
        }

        Ped player = invoke<Ped>(0xD80958FC74E988A6);
        Vector3 pPos = invoke<Vector3>(0x3FEF770D40960D5A, player, 1);

        DrawMarkerNative(1, dealerX, dealerY, dealerZ - 1.0f, 2.5f, 2.5f, 1.0f, 0, 255, 0, 130);
        DrawMarkerNative(1, sellZoneX, sellZoneY, sellZoneZ - 1.0f, 4.0f, 4.0f, 1.0f, 200, 0, 255, 130);
        DrawMarkerNative(1, pump1X, pump1Y, pump1Z - 1.0f, 3.8f, 3.8f, 1.0f, 255, 0, 0, 140);
        DrawMarkerNative(1, pump2X, pump2Y, pump2Z - 1.0f, 3.8f, 3.8f, 1.0f, 255, 0, 0, 140);
        DrawMarkerNative(1, washX, washY, washZ - 1.0f, 3.5f, 3.5f, 1.0f, 0, 150, 255, 120);
        DrawMarkerNative(1, customX, customY, customZ - 1.0f, 3.5f, 3.5f, 1.0f, 255, 255, 0, 120);
        DrawMarkerNative(1, policeShopX, policeShopY, policeShopZ - 1.0f, 2.2f, 2.2f, 1.0f, 20, 80, 255, 150);
        DrawMarkerNative(1, gangShopX, gangShopY, gangShopZ - 1.0f, 2.2f, 2.2f, 1.0f, 255, 110, 0, 150);

        // پێشانگای سەیارە
        float distDealer = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, dealerX, dealerY, dealerZ, 1);
        if (distDealer < 2.2f && !invoke<BOOL>(0x997ABD671D25CA0B, player, 0)) {
            if (!inDealerZone) { inDealerZone = true; SpawnPreviewCar(shopCars[selectedCar].model); }
            DrawCarShopList();
            if (invoke<BOOL>(0x580417101DDB492F, 0, 172) || invoke<BOOL>(0x580417101DDB492F, 0, 174)) { selectedCar = (selectedCar + 7) % 8; SpawnPreviewCar(shopCars[selectedCar].model); }
            if (invoke<BOOL>(0x580417101DDB492F, 0, 173) || invoke<BOOL>(0x580417101DDB492F, 0, 175)) { selectedCar = (selectedCar + 1) % 8; SpawnPreviewCar(shopCars[selectedCar].model); }
            if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                int money = GetPlayerMoney();
                if (money >= shopCars[selectedCar].price) {
                    SetPlayerMoney(money - shopCars[selectedCar].price);
                    if (invoke<BOOL>(0x7239B21A38F536BA, previewVeh)) invoke<int>(0xEA386986E786A54F, &previewVeh);
                    Hash m = invoke<Hash>(0xD24D37CC275948CC, shopCars[selectedCar].model);
                    invoke<int>(0x963D27A58DF860AC, m);
                    while (!invoke<BOOL>(0x98A4EB5D89A0C952, m)) scriptWait(0);
                    Vehicle bought = invoke<Vehicle>(0xAF35D0D2583051B0, m, sellZoneX, sellZoneY - 5.0f, sellZoneZ, 0.0f, 1, 0);
                    invoke<int>(0xF75B0D629E1C063D, player, bought, -1);
                    currentTrackedVeh = bought; currentFuel = 100.0f; inDealerZone = false;
                    ShowNotify("~g~Piroza! Sayaraket kri.");
                } else ShowNotify("~r~Paray tawawt niye!");
            }
        } else if (inDealerZone) {
            if (invoke<BOOL>(0x7239B21A38F536BA, previewVeh)) invoke<int>(0xEA386986E786A54F, &previewVeh);
            inDealerZone = false;
        }

        // شۆپینگی جلوبەرگی پۆلیس
        float distPol = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, policeShopX, policeShopY, policeShopZ, 1);
        if (distPol < 2.2f && !invoke<BOOL>(0x997ABD671D25CA0B, player, 0)) {
            DrawOutfitShop("SHOPPING JLI POLICE", policeOutfits, selectedPolOutfit, 20, 80, 220);
            if (invoke<BOOL>(0x580417101DDB492F, 0, 172) || invoke<BOOL>(0x580417101DDB492F, 0, 174)) selectedPolOutfit = (selectedPolOutfit + 3) % 4;
            if (invoke<BOOL>(0x580417101DDB492F, 0, 173) || invoke<BOOL>(0x580417101DDB492F, 0, 175)) selectedPolOutfit = (selectedPolOutfit + 1) % 4;
            if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                int cost = policeOutfits[selectedPolOutfit].price;
                if (GetPlayerMoney() >= cost) {
                    SetPlayerMoney(GetPlayerMoney() - cost);
                    ChangePlayerSkin(policeOutfits[selectedPolOutfit].model);
                    ShowNotify("~b~Piroza! Jli Police krayawa.");
                } else ShowNotify("~r~Paray tawawt niye!");
            }
        }

        // شۆپینگی جلوبەرگی گانگ
        float distGang = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, gangShopX, gangShopY, gangShopZ, 1);
        if (distGang < 2.2f && !invoke<BOOL>(0x997ABD671D25CA0B, player, 0)) {
            DrawOutfitShop("SHOPPING JLI GANG", gangOutfits, selectedGangOutfit, 230, 100, 0);
            if (invoke<BOOL>(0x580417101DDB492F, 0, 172) || invoke<BOOL>(0x580417101DDB492F, 0, 174)) selectedGangOutfit = (selectedGangOutfit + 3) % 4;
            if (invoke<BOOL>(0x580417101DDB492F, 0, 173) || invoke<BOOL>(0x580417101DDB492F, 0, 175)) selectedGangOutfit = (selectedGangOutfit + 1) % 4;
            if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                int cost = gangOutfits[selectedGangOutfit].price;
                if (GetPlayerMoney() >= cost) {
                    SetPlayerMoney(GetPlayerMoney() - cost);
                    ChangePlayerSkin(gangOutfits[selectedGangOutfit].model);
                    ShowNotify("~o~Piroza! Jli Gang krayawa.");
                } else ShowNotify("~r~Paray tawawt niye!");
            }
        }
        // ناو سەیارە: گێج، بەنزینخانە، فرۆشتن، غەسل، فیتەر
        if (invoke<BOOL>(0x997ABD671D25CA0B, player, 0)) {
            Vehicle veh = invoke<Vehicle>(0x9A9112A0FE9A4713, player, 0);
            if (veh != currentTrackedVeh) { currentTrackedVeh = veh; currentFuel = 75.0f; }

            float speedKmh = invoke<float>(0xD5037BA82E12416F, veh) * 3.6f;
            float engHealth = invoke<float>(0xC45D23BAF168AAB8, veh);

            if (invoke<BOOL>(0xAE31E7DF9B5B132E, veh) && speedKmh > 2.0f) {
                currentFuel -= (speedKmh * 0.00018f);
                if (currentFuel < 0.0f) currentFuel = 0.0f;
            }

            DrawVehicleDashboard(speedKmh, currentFuel, engHealth);

            if (currentFuel <= 0.1f) {
                invoke<int>(0x2497C4717C8B881E, veh, 0, 1, 1);
                ShowSubtitle("~r~[!] Banzini sayaraka xlas bwa! Bcho bo Banzinxana.", 100);
            } else if (engHealth < 350.0f && (invoke<int>(0xF2D2022A06D5B4D4, 0, 100) < 3)) {
                invoke<int>(0x2497C4717C8B881E, veh, 0, 1, 1);
            }

            // بەنزینخانە
            float dPump1 = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, pump1X, pump1Y, pump1Z, 1);
            float dPump2 = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, pump2X, pump2Y, pump2Z, 1);
            if (dPump1 < 3.8f || dPump2 < 3.8f) {
                DrawGasMenu();
                if (invoke<BOOL>(0x580417101DDB492F, 0, 172) || invoke<BOOL>(0x580417101DDB492F, 0, 174)) selectedGas = (selectedGas + 2) % 3;
                if (invoke<BOOL>(0x580417101DDB492F, 0, 173) || invoke<BOOL>(0x580417101DDB492F, 0, 175)) selectedGas = (selectedGas + 1) % 3;
                if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                    int cost = gasOptions[selectedGas].price;
                    if (GetPlayerMoney() >= cost) {
                        SetPlayerMoney(GetPlayerMoney() - cost);
                        if (selectedGas == 2) currentFuel = 100.0f;
                        else {
                            currentFuel += gasOptions[selectedGas].addAmount;
                            if (currentFuel > 100.0f) currentFuel = 100.0f;
                        }
                        invoke<int>(0x2497C4717C8B881E, veh, 1, 1, 0);
                        char msg[100]; sprintf(msg, "~g~Banzin pr krayawa! Esta %d%% tedaya.", (int)currentFuel);
                        ShowNotify(msg);
                    } else ShowNotify("~r~Paray tawawt niye!");
                }
            }

            // فرۆشتن بە هاوڕێ لە بازنەی مۆر
            float distSell = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, sellZoneX, sellZoneY, sellZoneZ, 1);
            if (distSell < 4.0f && invoke<Ped>(0xBB40DD2270B65366, veh, -1) == player) {
                if (invoke<BOOL>(0x22AC59A870E6A669, veh, 0)) {
                    ShowHelp("~p~[FROSHTN]~w~ Dabet hawrekat la tanishtt (Sakn) swar bet bo froshtni sayara!");
                } else if (!offerSent) {
                    char sellBuf[200];
                    sprintf(sellBuf, "~p~[FROSHTN BA HAWRE]~w~ Nrx: ~g~$%d~w~ (Min: $%d | Max: $%d)\n~INPUT_FRONTEND_RIGHT~ +$5k | ~INPUT_FRONTEND_LEFT~ -$5k | ~INPUT_CONTEXT~ Nardni Accept", sellPrice, minSellPrice, maxSellPrice);
                    ShowHelp(sellBuf);
                    if (invoke<BOOL>(0x580417101DDB492F, 0, 175) && sellPrice + 5000 <= maxSellPrice) sellPrice += 5000;
                    if (invoke<BOOL>(0x580417101DDB492F, 0, 174) && sellPrice - 5000 >= minSellPrice) sellPrice -= 5000;
                    if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) { offerSent = true; offerTimer = 300; ShowNotify("~p~[OFFER]~w~ Dawakari nirdra bo Sakn!"); }
                }
            }

            if (offerSent) {
                if (invoke<BOOL>(0x22AC59A870E6A669, veh, 0)) { offerSent = false; ShowNotify("~r~Sakn la sayaraka dabazi."); }
                else {
                    char accBuf[200];
                    sprintf(accBuf, "~y~[SAKN / KRIYAR]~w~ Dagmai ~INPUT_CONTEXT~ dagra bo ~g~[ACCEPT]~w~ krdni sayara ba $%d", sellPrice);
                    ShowHelp(accBuf);
                    if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                        offerSent = false; SetPlayerMoney(GetPlayerMoney() + sellPrice);
                        Ped passenger = invoke<Ped>(0xBB40DD2270B65366, veh, 0);
                        invoke<int>(0xD3DBCE61A490BE02, player, veh, 0);
                        if (invoke<BOOL>(0x7239B21A38F536BA, passenger)) invoke<int>(0xF75B0D629E1C063D, passenger, veh, -1);
                        ShowNotify("~g~[ACCEPTED] Sayaraka ba sarkawtuyi frosra!");
                    }
                    offerTimer--;
                    if (offerTimer <= 0) { offerSent = false; ShowNotify("~r~Kati Accept tawaw bw."); }
                }
            }

            // غەسل
            if (invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, washX, washY, washZ, 1) < 4.5f) {
                ShowHelp("Dagmai ~INPUT_CONTEXT~ dagra bo shushtni sayara ($50)");
                if (invoke<BOOL>(0x580417101DDB492F, 0, 51) && GetPlayerMoney() >= 50) {
                    SetPlayerMoney(GetPlayerMoney() - 50);
                    invoke<int>(0x79D3B596FE44EE8B, veh, 0.0f);
                    ShowNotify("~b~Sayaraka ba tawawi shora!");
                }
            }

            // فیتەر و تەعدیل
            if (invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, customX, customY, customZ, 1) < 4.5f) {
                ShowHelp("~y~[FITAR & CUSTOM]~w~\n~INPUT_CONTEXT~ Repair + Krdnaway Graj ($500) | ~INPUT_VEH_HEADLIGHT~ Turbo + Rang ($2000)");
                if (invoke<BOOL>(0x580417101DDB492F, 0, 51) && GetPlayerMoney() >= 500) {
                    SetPlayerMoney(GetPlayerMoney() - 500);
                    invoke<int>(0x115722B1B9C14C1C, veh);
                    invoke<int>(0x45F6D8EEF34ABEF1, veh, 1000.0f);
                    invoke<int>(0xAC6E290D79A0B6C1, veh, 0);
                    ShowNotify("~g~Sayaraka chak krayawa w amadaya bo chuna zhurawa!");
                }
                if (invoke<BOOL>(0x580417101DDB492F, 0, 74) && GetPlayerMoney() >= 2000) {
                    SetPlayerMoney(GetPlayerMoney() - 2000);
                    invoke<int>(0x1F2AA07F00B3217A, veh, 0);
                    invoke<int>(0x2A1F4F37F95BAD08, veh, 18, 1);
                    invoke<int>(0x4F1D4BE3A7F24601, veh, invoke<int>(0xF2D2022A06D5B4D4, 0, 150), 0);
                    ShowNotify("~g~Turbo w Rangi nwe bo sayaraka danra!");
                }
            }
        } else {
            offerSent = false;
        }

        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hInstance, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hInstance);
    return TRUE;
}
