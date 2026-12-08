#include <windows.h>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>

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
    std::memcpy(&v, &val, sizeof(T));
    nativePush64(v);
}

u32 getHashKey(const char* str) {
    nativeInit(0xD24D37CC275948CCULL);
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

void drawText(const char* text, float x, float y, float scale) {
    nativeInit(0x66E0276CC5F6B9DAULL);
    pushArg(4);
    nativeCall();
    nativeInit(0x07C837F9A01C34C9ULL);
    pushArg(scale); pushArg(scale);
    nativeCall();
    nativeInit(0xBE6B23FFA53FB442ULL);
    pushArg(255); pushArg(255); pushArg(255); pushArg(255);
    nativeCall();
    nativeInit(0x2513DFB0FB8400FEULL);
    nativeCall();
    nativeInit(0x25FBB336DF1804CBULL);
    pushArg("STRING");
    nativeCall();
    nativeInit(0x6C188BE134E074AAULL);
    pushArg(text);
    nativeCall();
    nativeInit(0xCD015E5BB0D96A57ULL);
    pushArg(x); pushArg(y);
    nativeCall();
}

void drawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
    nativeInit(0x3A618A217E5154F0ULL);
    pushArg(x); pushArg(y);
    pushArg(w); pushArg(h);
    pushArg(r); pushArg(g); pushArg(b); pushArg(a);
    nativeCall();
}

float fixZ(float x, float y, float z) {
    float groundZ = z;
    nativeInit(0xC906A7DAB05C8D2BULL);
    pushArg(x); pushArg(y); pushArg(z + 5.0f);
    pushArg(&groundZ); pushArg(0); pushArg(0);
    if ((*(int*)nativeCall()) != 0) return groundZ + 0.12f;
    return z;
}

void drawMarker(float x, float y, float z, int r, int g, int b, float size = 2.6f) {
    nativeInit(0x28477EC23D892089ULL);
    pushArg(1);
    pushArg(x); pushArg(y); pushArg(z - 1.0f);
    pushArg(0.0f); pushArg(0.0f); pushArg(0.0f);
    pushArg(0.0f); pushArg(0.0f); pushArg(0.0f);
    pushArg(size); pushArg(size); pushArg(1.0f);
    pushArg(r); pushArg(g); pushArg(b); pushArg(180);
    pushArg(0); pushArg(0); pushArg(2); pushArg(0);
    pushArg((u64)0); pushArg((u64)0); pushArg(0);
    nativeCall();
}

int createBlip(float x, float y, float z, int sprite, int color, const char* name) {
    nativeInit(0x5A039BB0BCA604B6ULL);
    pushArg(x); pushArg(y); pushArg(z);
    int blip = *(int*)nativeCall();
    nativeInit(0xDF735600A4696DAFULL);
    pushArg(blip); pushArg(sprite);
    nativeCall();
    nativeInit(0x03D7FB09E75D6B7EULL);
    pushArg(blip); pushArg(color);
    nativeCall();
    nativeInit(0xD38744167B2FA257ULL);
    pushArg(blip); pushArg(1.1f);
    nativeCall();
    nativeInit(0xBE8BE4FE60E27B72ULL);
    pushArg(blip); pushArg(0);
    nativeCall();
    nativeInit(0xF9113A30DE5C6670ULL);
    pushArg("STRING");
    nativeCall();
    nativeInit(0x6C188BE134E074AAULL);
    pushArg(name);
    nativeCall();
    nativeInit(0xBC38B49BCB83BC9BULL);
    pushArg(blip);
    nativeCall();
    return blip;
}
struct OwnedCar {
    std::string model;
    std::string name;
    int buyPrice;
    int minPrice;
    int maxPrice;
};

struct ShopCar {
    const char* model;
    const char* name;
    int price;
};

std::vector<OwnedCar> myCars;
int playerMoney = 300000;
float vehFuel[65536];
bool vehFuelInit[65536];
int previewVeh = 0;
u32 lastPreviewHash = 0;
int lastSpawnedVeh = 0;

ShopCar shopCars[8] = {
    { "adder",     "Truffade Adder",     120000 },
    { "zentorno",  "Pegassi Zentorno",   105000 },
    { "t20",       "Progen T20",         140000 },
    { "kuruma",    "Karin Kuruma",        45000 },
    { "elegy2",    "Annis Elegy RH8",     38000 },
    { "sultanrs",  "Karin Sultan RS",     55000 },
    { "dominator", "Vapid Dominator",     32000 },
    { "dubsta2",   "Benefactor Dubsta",   48000 }
};

const char* copCars[11] = {
    "police", "police2", "police3", "police4", "policeb",
    "policet", "riot", "fbi", "fbi2", "sheriff", "sheriff2"
};
const char* copCarNames[11] = {
    "Police Cruiser", "Police Buffalo", "Police Interceptor",
    "Unmarked Cruiser", "Police Bike", "Police Transporter",
    "SWAT Riot Truck", "FIB Buffalo", "FIB Granger",
    "Sheriff Cruiser", "Sheriff SUV"
};

const char* gangCars[3] = { "sultan", "baller", "peyote" };
const char* gangCarNames[3] = { "Gang Sultan", "Cartel Baller", "Gang Peyote" };

float getDist(Vector3 a, float bx, float by, float bz) {
    float dx = a.x - bx, dy = a.y - by, dz = a.z - bz;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

bool loadModelSafe(u32 model) {
    nativeInit(0xC0296A2EDF545E92ULL);
    pushArg(model);
    if ((*(int*)nativeCall()) == 0) return false;
    nativeInit(0x963D27A58DF860ACULL);
    pushArg(model);
    nativeCall();
    for (int i = 0; i < 400; i++) {
        nativeInit(0x98A4EB5D89A0C952ULL);
        pushArg(model);
        if ((*(int*)nativeCall()) != 0) return true;
        scriptWait(10);
    }
    return false;
}

void clearPreview() {
    if (previewVeh != 0) {
        nativeInit(0x7239B21A38F536BAULL);
        pushArg(previewVeh);
        if ((*(int*)nativeCall()) != 0) {
            nativeInit(0xEA386986E786A54FULL);
            pushArg(&previewVeh);
            nativeCall();
        }
        previewVeh = 0;
        lastPreviewHash = 0;
    }
}

void showPreview(const char* vehName, float x, float y, float z, float heading) {
    u32 model = getHashKey(vehName);
    if (model == lastPreviewHash && previewVeh != 0) {
        nativeInit(0x8E2530AA8ADA980EULL);
        pushArg(previewVeh); pushArg(heading);
        nativeCall();
        return;
    }
    clearPreview();
    if (!loadModelSafe(model)) return;

    nativeInit(0xAF35D0D2583051B0ULL);
    pushArg(model); pushArg(x); pushArg(y); pushArg(z);
    pushArg(heading); pushArg(0); pushArg(0); pushArg(0);
    previewVeh = *(int*)nativeCall();
    lastPreviewHash = model;

    if (previewVeh != 0) {
        nativeInit(0x428CA6DBD1094446ULL);
        pushArg(previewVeh); pushArg(1); nativeCall();
        nativeInit(0x1A9205C1B9EE827FULL);
        pushArg(previewVeh); pushArg(0); pushArg(0); nativeCall();
        nativeInit(0x3882114BDE571AD4ULL);
        pushArg(previewVeh); pushArg(1); nativeCall();
    }
    nativeInit(0xE532F5D78798DAABULL);
    pushArg(model); nativeCall();
}

void spawnCar(const char* vehName, const char* msg) {
    clearPreview();
    u32 model = getHashKey(vehName);
    if (!loadModelSafe(model)) { notify("~r~Model not found!"); return; }

    if (lastSpawnedVeh != 0) {
        nativeInit(0x7239B21A38F536BAULL);
        pushArg(lastSpawnedVeh);
        if ((*(int*)nativeCall()) != 0) {
            nativeInit(0xEA386986E786A54FULL);
            pushArg(&lastSpawnedVeh); nativeCall();
        }
        lastSpawnedVeh = 0;
    }

    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();
    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(ped); pushArg(1);
    Vector3 p = *(Vector3*)nativeCall();
    nativeInit(0xE83D4F9BA2A38914ULL);
    pushArg(ped);
    float h = *(float*)nativeCall();

    float rad = h * 0.0174532925f;
    float sx = p.x - sinf(rad) * 3.5f;
    float sy = p.y + cosf(rad) * 3.5f;
    float sz = p.z + 0.5f;

    nativeInit(0xAF35D0D2583051B0ULL);
    pushArg(model); pushArg(sx); pushArg(sy); pushArg(sz);
    pushArg(h); pushArg(0); pushArg(0); pushArg(0);
    int veh = *(int*)nativeCall();

    if (veh != 0) {
        lastSpawnedVeh = veh;
        int idx = veh & 0xFFFF;
        vehFuel[idx] = 100.0f;
        vehFuelInit[idx] = true;
        nativeInit(0xF75B0D629E1C063DULL);
        pushArg(ped); pushArg(veh); pushArg(-1); nativeCall();
        notify(msg);
    }
    nativeInit(0xE532F5D78798DAABULL);
    pushArg(model); nativeCall();
}
void updateSpeedoAndFuel() {
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();

    nativeInit(0x997ABD671D25CA0BULL);
    pushArg(ped); pushArg(0);
    if ((*(int*)nativeCall()) == 0) return;

    nativeInit(0x9A9112A0FE9A4713ULL);
    pushArg(ped); pushArg(0);
    int veh = *(int*)nativeCall();
    if (veh == 0) return;

    int idx = veh & 0xFFFF;
    if (!vehFuelInit[idx]) {
        vehFuel[idx] = 85.0f;
        vehFuelInit[idx] = true;
    }

    nativeInit(0xD5037BA82E12416FULL);
    pushArg(veh);
    float speedMs = *(float*)nativeCall();
    int kmh = (int)(speedMs * 3.6f);

    nativeInit(0xC45D23BAF168AAB8ULL);
    pushArg(veh);
    float engHealth = *(float*)nativeCall();

    nativeInit(0xAE31E7DF9B5B132EULL);
    pushArg(veh);
    int isRunning = *(int*)nativeCall();

    if (isRunning != 0 && vehFuel[idx] > 0.0f) {
        vehFuel[idx] -= (0.004f + speedMs * 0.0012f);
        if (vehFuel[idx] < 0.0f) vehFuel[idx] = 0.0f;
    }

    if (vehFuel[idx] <= 0.0f) {
        nativeInit(0x2497C4717C8B881EULL);
        pushArg(veh); pushArg(0); pushArg(1); pushArg(1);
        nativeCall();
    }

    drawRect(0.88f, 0.87f, 0.17f, 0.13f, 15, 15, 20, 215);

    char spd[64];
    std::snprintf(spd, sizeof(spd), "SPEED: ~b~%d ~w~KM/H", kmh);
    drawText(spd, 0.81f, 0.815f, 0.38f);

    char fuel[64];
    if (vehFuel[idx] > 20.0f) std::snprintf(fuel, sizeof(fuel), "FUEL: ~g~%.0f%%", vehFuel[idx]);
    else std::snprintf(fuel, sizeof(fuel), "FUEL: ~r~%.0f%%", vehFuel[idx]);
    drawText(fuel, 0.81f, 0.845f, 0.38f);

    if (vehFuel[idx] <= 0.0f) drawText("~r~[!] NO FUEL - ENGINE OFF", 0.81f, 0.875f, 0.31f);
    else if (vehFuel[idx] <= 20.0f) drawText("~o~[!] LOW FUEL WARNING", 0.81f, 0.875f, 0.32f);
    else drawText("~g~[OK] FUEL GOOD", 0.81f, 0.875f, 0.32f);

    if (engHealth < 650.0f) drawText("~r~[!] ENGINE BROKEN - REPAIR", 0.81f, 0.90f, 0.30f);
    else drawText("~g~[OK] ENGINE GOOD", 0.81f, 0.90f, 0.32f);
}
int customColors[8] = { 0, 27, 38, 64, 88, 92, 111, 145 };
const char* customColorNames[8] = { "Black", "Red", "Orange", "Blue", "Yellow", "Green", "White", "Purple" };
int colorIdx = 0;

void updateServiceStation(u64& cooldown, bool confirm, bool rPressed) {
    float gasX = 265.0f, gasY = -1261.0f, gasZ = fixZ(265.0f, -1261.0f, 29.2f);
    float washX = 257.0f, washY = -1261.0f, washZ = fixZ(257.0f, -1261.0f, 29.2f);
    float repX = 249.0f, repY = -1261.0f, repZ = fixZ(249.0f, -1261.0f, 29.2f);
    float cusX = 241.0f, cusY = -1261.0f, cusZ = fixZ(241.0f, -1261.0f, 29.2f);

    drawMarker(gasX, gasY, gasZ, 255, 165, 0, 3.2f);
    drawMarker(washX, washY, washZ, 0, 200, 255, 3.2f);
    drawMarker(repX, repY, repZ, 0, 255, 100, 3.2f);
    drawMarker(cusX, cusY, cusZ, 200, 0, 255, 3.2f);

    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();
    nativeInit(0x997ABD671D25CA0BULL);
    pushArg(ped); pushArg(0);
    if ((*(int*)nativeCall()) == 0) return;

    nativeInit(0x9A9112A0FE9A4713ULL);
    pushArg(ped); pushArg(0);
    int veh = *(int*)nativeCall();
    nativeInit(0x3FEF770D40960D5AULL);
    pushArg(veh); pushArg(1);
    Vector3 vPos = *(Vector3*)nativeCall();
    u64 now = GetTickCount64();

    if (getDist(vPos, gasX, gasY, gasZ) <= 3.6f) {
        drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 215);
        drawText("~o~Gas Station:~w~ Press ~g~Confirm~w~ to Refuel ($100)", 0.29f, 0.825f, 0.38f);
        if (confirm && now > cooldown && playerMoney >= 100) {
            cooldown = now + 700;
            playerMoney -= 100;
            int idx = veh & 0xFFFF;
            vehFuel[idx] = 100.0f;
            vehFuelInit[idx] = true;
            nativeInit(0x2497C4717C8B881EULL);
            pushArg(veh); pushArg(1); pushArg(1); pushArg(0); nativeCall();
            notify("~g~Refueled 100%! (-$100)");
        }
    }

    if (getDist(vPos, washX, washY, washZ) <= 3.6f) {
        drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 215);
        drawText("~b~Car Wash:~w~ Press ~g~Confirm~w~ to Wash Car ($50)", 0.29f, 0.825f, 0.38f);
        if (confirm && now > cooldown && playerMoney >= 50) {
            cooldown = now + 700;
            playerMoney -= 50;
            nativeInit(0x79D3B596FE44EE8BULL);
            pushArg(veh); pushArg(0.0f); nativeCall();
            notify("~b~Car Washed! (-$50)");
        }
    }

    if (getDist(vPos, repX, repY, repZ) <= 3.6f) {
        drawRect(0.50f, 0.84f, 0.46f, 0.08f, 0, 0, 0, 215);
        drawText("~g~Repair Shop:~w~ Press ~g~Confirm~w~ to Fix Car ($250)", 0.28f, 0.825f, 0.38f);
        if (confirm && now > cooldown && playerMoney >= 250) {
            cooldown = now + 700;
            playerMoney -= 250;
            nativeInit(0x115722B1B9C14C1CULL);
            pushArg(veh); nativeCall();
            nativeInit(0x953DA1E1B12C0491ULL);
            pushArg(veh); nativeCall();
            notify("~g~Car Repaired! (-$250)");
        }
    }

    if (getDist(vPos, cusX, cusY, cusZ) <= 3.6f) {
        if (rPressed) colorIdx = (colorIdx + 1) % 8;
        drawRect(0.50f, 0.84f, 0.54f, 0.08f, 0, 0, 0, 215);
        char txt[128];
        std::snprintf(txt, sizeof(txt), "~p~Custom Shop:~w~ Color [%s] (~y~R~w~: Next) | ~g~Confirm~w~: Apply & Turbo ($500)", customColorNames[colorIdx]);
        drawText(txt, 0.25f, 0.825f, 0.36f);

        if (confirm && now > cooldown && playerMoney >= 500) {
            cooldown = now + 700;
            playerMoney -= 500;
            int c = customColors[colorIdx];
            nativeInit(0x4F1D4BE3A7F24601ULL);
            pushArg(veh); pushArg(c); pushArg(c); nativeCall();
            nativeInit(0x1F2AA07F00B3217AULL);
            pushArg(veh); pushArg(0); nativeCall();
            nativeInit(0x6AF0636DDEDCB6DDULL);
            pushArg(veh); pushArg(11); pushArg(3); pushArg(0); nativeCall();
            nativeInit(0x2A1F4F37F95BAD08ULL);
            pushArg(veh); pushArg(18); pushArg(1); nativeCall();
            notify("~p~Custom Paint & Turbo Applied! (-$500)");
        }
    }
}
int copClothIdx = 0;
int gangClothIdx = 0;

void changeOutfit(const char* modelName, bool giveArmor, const char* msg) {
    u32 model = getHashKey(modelName);
    if (!loadModelSafe(model)) return;

    nativeInit(0x4F8644AF03D0E0D6ULL);
    int player = *(int*)nativeCall();
    nativeInit(0x00A1CADD00108836ULL);
    pushArg(player); pushArg(model); nativeCall();

    scriptWait(150);
    nativeInit(0xD80958FC74E988A6ULL);
    int ped = *(int*)nativeCall();
    nativeInit(0x45EEE61580806D63ULL);
    pushArg(ped); nativeCall();

    if (giveArmor) {
        nativeInit(0xCEA04D83135264CCULL);
        pushArg(ped); pushArg(100); nativeCall();
    }
    nativeInit(0xE532F5D78798DAABULL);
    pushArg(model); nativeCall();
    notify(msg);
}

void updateClothingShops(u64& cooldown, bool confirm, bool rPressed, Vector3 pos) {
    // شوێنی جلی پۆلیس: بەردەم بنکەی پۆلیس
    float copX = 428.0f, copY = -982.0f, copZ = fixZ(428.0f, -982.0f, 30.7f);
    // شوێنی جلی گەنگ: ناوەندی Grove Street (شوێنێکی جیاواز)
    float gangX = 105.0f, gangY = -1942.0f, gangZ = fixZ(105.0f, -1942.0f, 20.8f);

    drawMarker(copX, copY, copZ, 0, 150, 255, 2.4f);
    drawMarker(gangX, gangY, gangZ, 50, 255, 50, 2.4f);

    const char* copModels[5] = { "s_m_y_cop_01", "s_m_y_swat_01", "s_m_y_sheriff_01", "s_m_y_hwaycop_01", "s_m_m_ciasec_01" };
    const char* copNames[5]  = { "LSPD Patrol + Armor", "SWAT Tactical + Armor", "Sheriff Uniform + Armor", "Highway Cop + Armor", "FIB Detective + Armor" };

    const char* gangModels[5] = { "g_m_y_famca_01", "g_m_y_famdnf_01", "g_m_y_ballaorig_01", "g_m_y_ballasout_01", "g_m_y_mexgoon_01" };
    const char* gangNames[5]  = { "Families Street", "Families OG Hoodie", "Ballas Jacket", "Ballas Street", "Cartel Boss" };

    u64 now = GetTickCount64();

    if (getDist(pos, copX, copY, copZ) <= 2.5f) {
        if (rPressed) copClothIdx = (copClothIdx + 1) % 5;
        drawRect(0.50f, 0.84f, 0.50f, 0.08f, 0, 0, 0, 215);
        char txt[128];
        std::snprintf(txt, sizeof(txt), "~b~Police Wardrobe:~w~ %s | ~y~R~w~: Next | ~g~Confirm~w~: Wear", copNames[copClothIdx]);
        drawText(txt, 0.26f, 0.825f, 0.37f);

        if (confirm && now > cooldown) {
            cooldown = now + 700;
            changeOutfit(copModels[copClothIdx], true, "~b~Police Uniform Equipped!");
        }
    }

    if (getDist(pos, gangX, gangY, gangZ) <= 2.5f) {
        if (rPressed) gangClothIdx = (gangClothIdx + 1) % 5;
        drawRect(0.50f, 0.84f, 0.50f, 0.08f, 0, 0, 0, 215);
        char txt[128];
        std::snprintf(txt, sizeof(txt), "~g~Gang Wardrobe:~w~ %s | ~y~R~w~: Next | ~g~Confirm~w~: Wear", gangNames[gangClothIdx]);
        drawText(txt, 0.26f, 0.825f, 0.37f);

        if (confirm && now > cooldown) {
            cooldown = now + 700;
            changeOutfit(gangModels[gangClothIdx], false, "~g~Gang Outfit Equipped!");
        }
    }
}
int shopIdx = 0;
int manageIdx = 0;
int sellIdx = 0;
int offerPrice = 0;
float previewRot = 0.0f;

int findBuyerNearby(Vector3 myPos, float radius) {
    nativeInit(0xD80958FC74E988A6ULL);
    int myPed = *(int*)nativeCall();

    int found = 0;
    float best = radius;

    for (int i = 0; i < 32; i++) {
        nativeInit(0x43A66C31C68491C0ULL);
        pushArg(i);
        int other = *(int*)nativeCall();
        if (other != 0 && other != myPed) {
            nativeInit(0x3FEF770D40960D5AULL);
            pushArg(other); pushArg(1);
            Vector3 oPos = *(Vector3*)nativeCall();
            float d = getDist(myPos, oPos.x, oPos.y, oPos.z);
            if (d < best) { best = d; found = other; }
        }
    }
    if (found != 0) return found;

    int npc = 0;
    nativeInit(0xC33AB876A77F8164ULL);
    pushArg(myPos.x); pushArg(myPos.y); pushArg(myPos.z);
    pushArg(radius); pushArg(1); pushArg(1);
    pushArg(&npc); pushArg(0); pushArg(0); pushArg(-1);
    if ((*(int*)nativeCall()) != 0 && npc != 0 && npc != myPed) return npc;
    return 0;
}

void updateDealership(u64& cooldown, bool confirm, bool rPressed, Vector3 pos) {
    // ٣ بازنە بە ٣ ڕەنگی جیاواز لە گۆڕەپانی کراوەی بەردەم پێشانگای سەیارە
    float buyX = -44.0f, buyY = -1114.0f, buyZ = fixZ(-44.0f, -1114.0f, 26.4f);   // بازنەی ١ (شین): کڕین + Preview
    float setX = -37.0f, setY = -1114.0f, setZ = fixZ(-37.0f, -1114.0f, 26.4f);   // بازنەی ٢ (زەرد): Min / Max Price
    float sellX = -30.0f, sellY = -1114.0f, sellZ = fixZ(-30.0f, -1114.0f, 26.4f); // بازنەی ٣ (سەوز): فرۆشتن بە هاوڕێ

    drawMarker(buyX, buyY, buyZ, 0, 140, 255, 2.6f);
    drawMarker(setX, setY, setZ, 255, 215, 0, 2.6f);
    drawMarker(sellX, sellY, sellZ, 0, 230, 90, 2.6f);

    u64 now = GetTickCount64();
    bool inBuy  = (getDist(pos, buyX, buyY, buyZ) <= 2.8f);
    bool inSet  = (getDist(pos, setX, setY, setZ) <= 2.8f);
    bool inSell = (getDist(pos, sellX, sellY, sellZ) <= 3.6f);

    // ١. بازنەی شین: کڕین + پیشاندانی سەیارەکە (Preview)
    if (inBuy) {
        if (rPressed) shopIdx = (shopIdx + 1) % 8;
        previewRot += 0.6f;
        if (previewRot >= 360.0f) previewRot = 0.0f;

        showPreview(shopCars[shopIdx].model, -44.0f, -1107.0f, fixZ(-44.0f, -1107.0f, 26.4f), previewRot);

        drawRect(0.50f, 0.83f, 0.56f, 0.10f, 0, 0, 0, 220);
        char l1[128];
        std::snprintf(l1, sizeof(l1), "~b~[BUY CAR]~w~ %s | Price: ~g~$%d", shopCars[shopIdx].name, shopCars[shopIdx].price);
        drawText(l1, 0.24f, 0.795f, 0.40f);
        drawText("~y~R~w~: Next Car  |  ~g~Confirm~w~: Buy Car & Register to You", 0.24f, 0.835f, 0.36f);

        if (confirm && now > cooldown) {
            cooldown = now + 800;
            int price = shopCars[shopIdx].price;
            if (playerMoney >= price) {
                playerMoney -= price;
                OwnedCar c;
                c.model = shopCars[shopIdx].model;
                c.name = shopCars[shopIdx].name;
                c.buyPrice = price;
                c.minPrice = (int)(price * 0.70f);
                c.maxPrice = (int)(price * 1.30f);
                myCars.push_back(c);
                spawnCar(c.model.c_str(), "~g~Car Purchased & Added to Your Garage!");
            } else notify("~r~Not enough money!");
        }
    }

    // ٢. بازنەی زەرد: دیاریکردنی Min Price و Max Price
    if (inSet) {
        if (myCars.empty()) {
            drawRect(0.50f, 0.84f, 0.46f, 0.07f, 0, 0, 0, 215);
            drawText("~y~[MIN/MAX PRICE]~w~ You don't own any cars yet!", 0.29f, 0.825f, 0.38f);
            return;
        }
        if (manageIdx >= (int)myCars.size()) manageIdx = 0;
        if (rPressed) manageIdx = (manageIdx + 1) % (int)myCars.size();

        OwnedCar& c = myCars[manageIdx];
        if ((GetAsyncKeyState(VK_LEFT) & 0x8000) && now > cooldown) {
            cooldown = now + 180;
            c.minPrice -= 2000;
            if (c.minPrice < 5000) c.minPrice = 5000;
            if (c.minPrice > c.maxPrice) c.minPrice = c.maxPrice;
        }
        if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) && now > cooldown) {
            cooldown = now + 180;
            c.minPrice += 2000;
            if (c.minPrice > c.maxPrice) c.maxPrice = c.minPrice;
        }
        if ((GetAsyncKeyState(VK_DOWN) & 0x8000) && now > cooldown) {
            cooldown = now + 180;
            c.maxPrice -= 2000;
            if (c.maxPrice < c.minPrice) c.maxPrice = c.minPrice;
        }
        if ((GetAsyncKeyState(VK_UP) & 0x8000) && now > cooldown) {
            cooldown = now + 180;
            c.maxPrice += 2000;
        }

        drawRect(0.50f, 0.82f, 0.60f, 0.13f, 0, 0, 0, 220);
        char info[160];
        std::snprintf(info, sizeof(info), "~y~[SET MIN/MAX]~w~ %s | Min: ~g~$%d~w~ | Max: ~o~$%d", c.name.c_str(), c.minPrice, c.maxPrice);
        drawText(info, 0.22f, 0.77f, 0.39f);
        drawText("~y~Left/Right~w~: Min Price | ~y~Up/Down~w~: Max Price | ~y~R~w~: Next Car", 0.22f, 0.81f, 0.34f);
        drawText("~g~Confirm~w~: Save Prices", 0.22f, 0.845f, 0.35f);

        if (confirm && now > cooldown) {
            cooldown = now + 700;
            notify("~g~Min & Max Selling Price Saved!");
        }
    }

    // ٣. بازنەی سەوز: فرۆشتن بە هاوڕێ یان کەسێک لە تەنیشت سەیارەکە
    if (inSell) {
        if (myCars.empty()) {
            drawRect(0.50f, 0.84f, 0.46f, 0.07f, 0, 0, 0, 215);
            drawText("~g~[SELL CAR]~w~ You have no cars to sell!", 0.29f, 0.825f, 0.38f);
            return;
        }
        if (sellIdx >= (int)myCars.size()) sellIdx = 0;
        if (rPressed) {
            sellIdx = (sellIdx + 1) % (int)myCars.size();
            offerPrice = myCars[sellIdx].minPrice;
        }

        OwnedCar& sc = myCars[sellIdx];
        if (offerPrice < sc.minPrice || offerPrice > sc.maxPrice) offerPrice = sc.minPrice;

        if ((GetAsyncKeyState(VK_UP) & 0x8000) && now > cooldown) {
            cooldown = now + 180;
            offerPrice += 1000;
            if (offerPrice > sc.maxPrice) offerPrice = sc.maxPrice;
        }
        if ((GetAsyncKeyState(VK_DOWN) & 0x8000) && now > cooldown) {
            cooldown = now + 180;
            offerPrice -= 1000;
            if (offerPrice < sc.minPrice) offerPrice = sc.minPrice;
        }

        int buyer = findBuyerNearby(pos, 6.0f);

        drawRect(0.50f, 0.82f, 0.62f, 0.13f, 0, 0, 0, 220);
        char s1[160];
        std::snprintf(s1, sizeof(s1), "~g~[SELL TO FRIEND]~w~ %s | Offer: ~g~$%d~w~ ($%d - $%d)", sc.name.c_str(), offerPrice, sc.minPrice, sc.maxPrice);
        drawText(s1, 0.21f, 0.77f, 0.37f);

        if (buyer != 0) drawText("~g~[Buyer Ready!]~w~ Up/Down: Price | ~g~Confirm~w~: Complete Sale", 0.21f, 0.81f, 0.35f);
        else drawText("~r~[!] Bring your friend/buyer next to the car to sell!", 0.21f, 0.81f, 0.35f);
        drawText("~y~R~w~: Next Car", 0.21f, 0.845f, 0.34f);

        if (confirm && now > cooldown) {
            cooldown = now + 800;
            if (buyer == 0) {
                notify("~r~No friend/buyer next to the car!");
            } else {
                playerMoney += offerPrice;
                myCars.erase(myCars.begin() + sellIdx);
                if (sellIdx >= (int)myCars.size()) sellIdx = 0;

                nativeInit(0xD80958FC74E988A6ULL);
                int ped = *(int*)nativeCall();
                nativeInit(0x997ABD671D25CA0BULL);
                pushArg(ped); pushArg(0);
                if ((*(int*)nativeCall()) != 0) {
                    nativeInit(0x9A9112A0FE9A4713ULL);
                    pushArg(ped); pushArg(0);
                    int veh = *(int*)nativeCall();
                    nativeInit(0xD3DBCE61A490BE02ULL);
                    pushArg(ped); pushArg(veh); pushArg(0); nativeCall();
                    nativeInit(0xC20E50AA46D09CA8ULL);
                    pushArg(buyer); pushArg(veh); pushArg(5000); pushArg(-1); pushArg(1.5f); pushArg(1); pushArg(0); nativeCall();
                }

                char sold[128];
                std::snprintf(sold, sizeof(sold), "~g~Sold Car to Friend for $%d!", offerPrice);
                notify(sold);
            }
        }
    }

    if (!inBuy && previewVeh != 0 && lastPreviewHash == getHashKey(shopCars[shopIdx].model)) {
        clearPreview();
    }
}
int ownedIdx = 0;
int copVehIdx = 0;
int gangVehIdx = 0;

void updateExtraGarages(u64& cooldown, bool confirm, bool rPressed, Vector3 pos) {
    // ٢ بازنەی ڕەنگی مۆر (Purple) تایبەت بە سەیارە کڕدراوەکان (لە بنکەی پۆلیس و بنکەی گەنگ)
    float copOwnedX = 463.5f, copOwnedY = -1019.5f, copOwnedZ = fixZ(463.5f, -1019.5f, 28.4f);
    float gangOwnedX = 906.0f, gangOwnedY = -2120.0f, gangOwnedZ = fixZ(906.0f, -2120.0f, 30.5f);

    // بازنەی سەیارەکانی پۆلیس (١١ سەیارە) و گەنگ (٣ سەیارە)
    float copAllX = 448.0f, copAllY = -1019.5f, copAllZ = fixZ(448.0f, -1019.5f, 28.4f);
    float gang3X = 893.0f, gang3Y = -2120.0f, gang3Z = fixZ(893.0f, -2120.0f, 30.5f);

    drawMarker(copOwnedX, copOwnedY, copOwnedZ, 180, 0, 255, 2.5f);  // مۆر: سەیارە کڕدراوەکان (پۆلیس)
    drawMarker(gangOwnedX, gangOwnedY, gangOwnedZ, 180, 0, 255, 2.5f); // مۆر: سەیارە کڕدراوەکان (گەنگ)
    drawMarker(copAllX, copAllY, copAllZ, 0, 180, 255, 2.5f);         // شین: هەموو سەیارەکانی پۆلیس
    drawMarker(gang3X, gang3Y, gang3Z, 50, 255, 100, 2.5f);           // سەوز: ٣ سەیارەی گەنگ

    u64 now = GetTickCount64();

    // گەراجی سەیارە کڕدراوەکان (مۆر)
    bool inOwned = (getDist(pos, copOwnedX, copOwnedY, copOwnedZ) <= 2.6f) ||
                   (getDist(pos, gangOwnedX, gangOwnedY, gangOwnedZ) <= 2.6f);

    if (inOwned) {
        if (myCars.empty()) {
            drawRect(0.50f, 0.84f, 0.48f, 0.08f, 0, 0, 0, 215);
            drawText("~p~[MY BOUGHT CARS]~w~ No purchased cars yet!", 0.28f, 0.825f, 0.38f);
            return;
        }
        if (ownedIdx >= (int)myCars.size()) ownedIdx = 0;
        if (rPressed) ownedIdx = (ownedIdx + 1) % (int)myCars.size();

        previewRot += 0.6f;
        if (previewRot >= 360.0f) previewRot = 0.0f;
        showPreview(myCars[ownedIdx].model.c_str(), pos.x, pos.y + 4.5f, pos.z, previewRot);

        drawRect(0.50f, 0.84f, 0.54f, 0.08f, 0, 0, 0, 215);
        char msg[128];
        std::snprintf(msg, sizeof(msg), "~p~[MY BOUGHT CARS]~w~ %s | ~y~R~w~: Next | ~g~Confirm~w~: Spawn", myCars[ownedIdx].name.c_str());
        drawText(msg, 0.25f, 0.825f, 0.38f);

        if (confirm && now > cooldown) {
            cooldown = now + 700;
            spawnCar(myCars[ownedIdx].model.c_str(), "~p~Spawned Your Purchased Car!");
        }
    }

    // گەراجی هەموو سەیارەکانی پۆلیس (١١ دانە + Preview)
    if (getDist(pos, copAllX, copAllY, copAllZ) <= 2.6f) {
        if (rPressed) copVehIdx = (copVehIdx + 1) % 11;
        previewRot += 0.6f;
        if (previewRot >= 360.0f) previewRot = 0.0f;
        showPreview(copCars[copVehIdx], copAllX, copAllY + 5.0f, copAllZ, previewRot);

        drawRect(0.50f, 0.84f, 0.54f, 0.08f, 0, 0, 0, 215);
        char msg[128];
        std::snprintf(msg, sizeof(msg), "~b~[ALL POLICE CARS %d/11]~w~ %s | ~y~R~w~: Next | ~g~Confirm~w~: Spawn", copVehIdx + 1, copCarNames[copVehIdx]);
        drawText(msg, 0.24f, 0.825f, 0.38f);

        if (confirm && now > cooldown) {
            cooldown = now + 700;
            spawnCar(copCars[copVehIdx], "~b~Police Car Spawned!");
        }
    }

    // گەراجی ٣ سەیارەی گەنگ + Preview
    if (getDist(pos, gang3X, gang3Y, gang3Z) <= 2.6f) {
        if (rPressed) gangVehIdx = (gangVehIdx + 1) % 3;
        previewRot += 0.6f;
        if (previewRot >= 360.0f) previewRot = 0.0f;
        showPreview(gangCars[gangVehIdx], gang3X, gang3Y + 5.0f, gang3Z, previewRot);

        drawRect(0.50f, 0.84f, 0.54f, 0.08f, 0, 0, 0, 215);
        char msg[128];
        std::snprintf(msg, sizeof(msg), "~g~[GANG CARS %d/3]~w~ %s | ~y~R~w~: Next | ~g~Confirm~w~: Spawn", gangVehIdx + 1, gangCarNames[gangVehIdx]);
        drawText(msg, 0.25f, 0.825f, 0.38f);

        if (confirm && now > cooldown) {
            cooldown = now + 700;
            spawnCar(gangCars[gangVehIdx], "~g~Gang Car Spawned!");
        }
    }
}
bool checkConfirm() {
    int keys[3] = { 21, 201, 18 };
    for (int i = 0; i < 3; i++) {
        nativeInit(0x580417101DDB492FULL);
        pushArg(0); pushArg(keys[i]);
        if ((*(int*)nativeCall()) != 0) return true;

        nativeInit(0xF3A21BCD95725A4AULL);
        pushArg(0); pushArg(keys[i]);
        if ((*(int*)nativeCall()) != 0) return true;
    }
    return false;
}

void ScriptMain() {
    scriptWait(3500);

    // نیشانەکانی سەر نەخشە (Blips)
    createBlip(-40.0f, -1114.0f, 26.4f, 225, 2, "Car Dealership (Buy & Sell)");
    createBlip(255.0f, -1261.0f, 29.2f, 361, 47, "Gas / Wash / Repair / Custom");
    createBlip(428.0f, -982.0f, 30.7f, 73, 3, "Police Clothing Shop");
    createBlip(105.0f, -1942.0f, 20.8f, 73, 2, "Gang Clothing Shop");

    bool rDown = false;
    u64 cooldown = 0;

    while (true) {
        scriptWait(0);

        nativeInit(0xB0034A223497FFCBULL);
        if ((*(int*)nativeCall()) != 0) continue;

        bool rPressed = false;
        if (GetAsyncKeyState(0x52) & 0x8000) {
            if (!rDown) { rDown = true; rPressed = true; }
        } else {
            rDown = false;
        }

        bool confirm = checkConfirm();

        // پشاندانی پارە لە سەرەوەی شاشە
        char moneyStr[64];
        std::snprintf(moneyStr, sizeof(moneyStr), "~g~$%d", playerMoney);
        drawText(moneyStr, 0.88f, 0.08f, 0.50f);

        nativeInit(0xD80958FC74E988A6ULL);
        int ped = *(int*)nativeCall();
        nativeInit(0x3FEF770D40960D5AULL);
        pushArg(ped); pushArg(1);
        Vector3 pos = *(Vector3*)nativeCall();

        updateSpeedoAndFuel();
        updateServiceStation(cooldown, confirm, rPressed);
        updateClothingShops(cooldown, confirm, rPressed, pos);
        updateDealership(cooldown, confirm, rPressed, pos);
        updateExtraGarages(cooldown, confirm, rPressed, pos);
    }
}

BOOL APIENTRY DllMain(HMODULE hMod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hMod, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hMod);
    return TRUE;
}
