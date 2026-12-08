#include <windows.h>
#include <cstdio>

typedef unsigned long long UINT64;
typedef unsigned int DWORD;
typedef int BOOL;
typedef int Entity;
typedef int Ped;
typedef int Vehicle;
typedef int Blip;
typedef DWORD Hash;

struct Vector3 {
    float x;
    DWORD _paddingx;
    float y;
    DWORD _paddingy;
    float z;
    DWORD _paddingz;
};

extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(DWORD time);
extern "C" __declspec(dllimport) void nativeInit(UINT64 hash);
extern "C" __declspec(dllimport) void nativePush64(UINT64 val);
extern "C" __declspec(dllimport) PUINT64 nativeCall();

template<typename T>
inline void nativePush(T val) {
    UINT64 val64 = 0;
    *(T*)(&val64) = val;
    nativePush64(val64);
}

template<typename R>
inline R invoke(UINT64 hash) {
    nativeInit(hash);
    return *(R*)nativeCall();
}

template<typename R, typename T1>
inline R invoke(UINT64 hash, T1 p1) {
    nativeInit(hash);
    nativePush(p1);
    return *(R*)nativeCall();
}

template<typename R, typename T1, typename T2>
inline R invoke(UINT64 hash, T1 p1, T2 p2) {
    nativeInit(hash);
    nativePush(p1);
    nativePush(p2);
    return *(R*)nativeCall();
}

template<typename R, typename T1, typename T2, typename T3>
inline R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3) {
    nativeInit(hash);
    nativePush(p1);
    nativePush(p2);
    nativePush(p3);
    return *(R*)nativeCall();
}

template<typename R, typename T1, typename T2, typename T3, typename T4>
inline R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4) {
    nativeInit(hash);
    nativePush(p1);
    nativePush(p2);
    nativePush(p3);
    nativePush(p4);
    return *(R*)nativeCall();
}

template<typename R, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
inline R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4, T5 p5, T6 p6, T7 p7) {
    nativeInit(hash);
    nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4);
    nativePush(p5); nativePush(p6); nativePush(p7);
    return *(R*)nativeCall();
}

void DrawMarkerNative(int type, float x, float y, float z, float sx, float sy, float sz, int r, int g, int b, int a) {
    nativeInit(0x28477EC23D892089);
    nativePush(type);
    nativePush(x); nativePush(y); nativePush(z);
    nativePush(0.0f); nativePush(0.0f); nativePush(0.0f);
    nativePush(0.0f); nativePush(0.0f); nativePush(0.0f);
    nativePush(sx); nativePush(sy); nativePush(sz);
    nativePush(r); nativePush(g); nativePush(b); nativePush(a);
    nativePush(0); nativePush(1); nativePush(2); nativePush(0);
    nativePush((UINT64)0); nativePush((UINT64)0); nativePush(0);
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
float dealerX = -45.2f, dealerY = -1097.3f, dealerZ = 26.4f;
float gasX    = -70.2f, gasY    = -1761.7f, gasZ    = 29.5f;
float washX   = 26.5f,  washY   = -1391.9f, washZ   = 29.3f;
float customX = -338.5f, customY = -136.8f, customZ = 39.0f;

struct CarItem { const char* name; const char* model; int price; };
CarItem shopCars[5] = {
    { "T20 (Super)", "t20", 200000 },
    { "Zentorno", "zentorno", 150000 },
    { "Kuruma (Armored)", "kuruma2", 95000 },
    { "BMW M3 (Sentinel)", "sentinel2", 45000 },
    { "Toyota Hilux (Rebel)", "rebel2", 30000 }
};

int selectedCar = 0;
Vehicle previewVeh = 0;
bool inDealerMenu = false;
Vehicle currentTrackedVeh = 0;
float currentFuel = 100.0f;
bool inSellMenu = false;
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
    if (invoke<BOOL>(0x7239B21A38F536BA, previewVeh)) {
        invoke<int>(0xEA386986E786A54F, &previewVeh);
    }
    Hash model = invoke<Hash>(0xD24D37CC275948CC, modelName);
    invoke<int>(0x963D27A58DF860AC, model);
    while (!invoke<BOOL>(0x98A4EB5D89A0C952, model)) scriptWait(0);
    previewVeh = invoke<Vehicle>(0xAF35D0D2583051B0, model, dealerX, dealerY + 3.5f, dealerZ, 90.0f, 0, 0);
    invoke<int>(0x428CA6DBD1094446, previewVeh, 1);
    invoke<int>(0x3882114BDE571AD4, previewVeh, 1);
    invoke<int>(0xE532F5D78798DAAB, model);
}

void ScriptMain() {
    while (true) {
        if (!blipsCreated) {
            AddMapBlip(dealerX, dealerY, dealerZ, 225, 2, "Peshangay Sayara");
            AddMapBlip(gasX, gasY, gasZ, 361, 1, "Banzinxana");
            AddMapBlip(washX, washY, washZ, 100, 3, "Ghasli Sayara");
            AddMapBlip(customX, customY, customZ, 72, 5, "Fitar & Custom");
            blipsCreated = true;
        }

        Ped player = invoke<Ped>(0xD80958FC74E988A6);
        Vector3 pPos = invoke<Vector3>(0x3FEF770D40960D5A, player, 1);

        DrawMarkerNative(1, dealerX, dealerY, dealerZ - 1.0f, 2.5f, 2.5f, 1.0f, 0, 255, 0, 120);
        DrawMarkerNative(1, gasX, gasY, gasZ - 1.0f, 3.5f, 3.5f, 1.0f, 255, 0, 0, 120);
        DrawMarkerNative(1, washX, washY, washZ - 1.0f, 3.5f, 3.5f, 1.0f, 0, 150, 255, 120);
        DrawMarkerNative(1, customX, customY, customZ - 1.0f, 3.5f, 3.5f, 1.0f, 255, 255, 0, 120);

        float distDealer = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, dealerX, dealerY, dealerZ, 1);
        if (distDealer < 2.5f && !inDealerMenu) {
            ShowHelp("Dagmai ~INPUT_CONTEXT~ dagra bo krdnaway Peshangay Sayara");
            if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                inDealerMenu = true;
                SpawnPreviewCar(shopCars[selectedCar].model);
            }
        }

        if (inDealerMenu) {
            char buf[200];
            sprintf(buf, "~g~[PESHANGA]~w~ %s | Nrx: ~g~$%d~w~\n~INPUT_FRONTEND_RIGHT~ Gorin | ~INPUT_CONTEXT~ Krin | ~INPUT_FRONTEND_CANCEL~ Daxstn", shopCars[selectedCar].name, shopCars[selectedCar].price);
            ShowHelp(buf);

            if (invoke<BOOL>(0x580417101DDB492F, 0, 175)) { selectedCar = (selectedCar + 1) % 5; SpawnPreviewCar(shopCars[selectedCar].model); }
            if (invoke<BOOL>(0x580417101DDB492F, 0, 174)) { selectedCar = (selectedCar + 4) % 5; SpawnPreviewCar(shopCars[selectedCar].model); }
            if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                int money = GetPlayerMoney();
                if (money >= shopCars[selectedCar].price) {
                    SetPlayerMoney(money - shopCars[selectedCar].price);
                    if (invoke<BOOL>(0x7239B21A38F536BA, previewVeh)) invoke<int>(0xEA386986E786A54F, &previewVeh);
                    Hash m = invoke<Hash>(0xD24D37CC275948CC, shopCars[selectedCar].model);
                    invoke<int>(0x963D27A58DF860AC, m);
                    while (!invoke<BOOL>(0x98A4EB5D89A0C952, m)) scriptWait(0);
                    Vehicle bought = invoke<Vehicle>(0xAF35D0D2583051B0, m, dealerX + 4.0f, dealerY, dealerZ, 0.0f, 1, 0);
                    invoke<int>(0xF75B0D629E1C063D, player, bought, -1);
                    currentTrackedVeh = bought;
                    currentFuel = 100.0f;
                    inDealerMenu = false;
                    ShowNotify("~g~Piroza! Sayaraket kri.");
                } else ShowNotify("~r~Paray tawawt niye!");
            }
            if (invoke<BOOL>(0x580417101DDB492F, 0, 177) || distDealer > 5.0f) {
                if (invoke<BOOL>(0x7239B21A38F536BA, previewVeh)) invoke<int>(0xEA386986E786A54F, &previewVeh);
                inDealerMenu = false;
            }
        }
        if (invoke<BOOL>(0x997ABD671D25CA0B, player, 0)) {
            Vehicle veh = invoke<Vehicle>(0x9A9112A0FE9A4713, player, 0);
            if (veh != currentTrackedVeh) { currentTrackedVeh = veh; currentFuel = 90.0f; }

            float speedKmh = invoke<float>(0xD5037BA82E12416F, veh) * 3.6f;
            if (invoke<BOOL>(0xAE31E7DF9B5B132E, veh) && speedKmh > 2.0f) {
                currentFuel -= (speedKmh * 0.00018f);
                if (currentFuel < 0.0f) currentFuel = 0.0f;
            }

            if (currentFuel <= 0.1f) {
                invoke<int>(0x2497C4717C8B881E, veh, 0, 1, 1);
                ShowSubtitle("~r~[!] Banzini sayaraka xlas bwa! Bcho bo Banzinxana.", 100);
            } else {
                float engHealth = invoke<float>(0xC45D23BAF168AAB8, veh);
                const char* engWarn = (engHealth < 650.0f) ? "  |  ~r~[!] CHECK ENGINE" : "";
                char hud[160];
                sprintf(hud, "~w~Xirayi: ~b~%d KM/H  ~w~|  Banzin: %s%d%%%s", (int)speedKmh, (currentFuel > 25.0f ? "~g~" : "~r~"), (int)currentFuel, engWarn);
                ShowSubtitle(hud, 50);
            }

            if (invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, gasX, gasY, gasZ, 1) < 4.5f) {
                ShowHelp("Dagmai ~INPUT_CONTEXT~ dagra bo prkrdnaway Banzin ($100)");
                if (invoke<BOOL>(0x580417101DDB492F, 0, 51) && GetPlayerMoney() >= 100) {
                    SetPlayerMoney(GetPlayerMoney() - 100);
                    currentFuel = 100.0f;
                    invoke<int>(0x2497C4717C8B881E, veh, 1, 1, 0);
                    ShowNotify("~g~Banzin pr krayawa (100%)!");
                }
            }

            if (invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, washX, washY, washZ, 1) < 4.5f) {
                ShowHelp("Dagmai ~INPUT_CONTEXT~ dagra bo shushtni sayara ($50)");
                if (invoke<BOOL>(0x580417101DDB492F, 0, 51) && GetPlayerMoney() >= 50) {
                    SetPlayerMoney(GetPlayerMoney() - 50);
                    invoke<int>(0x79D3B596FE44EE8B, veh, 0.0f);
                    ShowNotify("~b~Sayaraka ba tawawi shora!");
                }
            }

            if (invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, customX, customY, customZ, 1) < 4.5f) {
                ShowHelp("~y~[FITAR & CUSTOM]~w~\n~INPUT_CONTEXT~ Repair ($500) | ~INPUT_VEH_HEADLIGHT~ Turbo + Rang ($2000)");
                if (invoke<BOOL>(0x580417101DDB492F, 0, 51) && GetPlayerMoney() >= 500) {
                    SetPlayerMoney(GetPlayerMoney() - 500);
                    invoke<int>(0x115722B1B9C14C1C, veh);
                    invoke<int>(0x45F6D8EEF34ABEF1, veh, 1000.0f);
                    ShowNotify("~g~Sayaraka ba tawawi chak krayawa!");
                }
                if (invoke<BOOL>(0x580417101DDB492F, 0, 74) && GetPlayerMoney() >= 2000) {
                    SetPlayerMoney(GetPlayerMoney() - 2000);
                    invoke<int>(0x1F2AA07F00B3217A, veh, 0);
                    invoke<int>(0x2A1F4F37F95BAD08, veh, 18, 1);
                    invoke<int>(0x4F1D4BE3A7F24601, veh, invoke<int>(0xF2D2022A06D5B4D4, 0, 150), 0);
                    ShowNotify("~g~Turbo w Rangi nwe bo sayaraka danra!");
                }
            }

            if (!invoke<BOOL>(0x22AC59A870E6A669, veh, 0) && invoke<Ped>(0xBB40DD2270B65366, veh, -1) == player) {
                if (!inSellMenu && !offerSent) {
                    ShowHelp("Dagmai ~INPUT_VEH_HEADLIGHT~ dagra bo froshtni sayara ba Sakn");
                    if (invoke<BOOL>(0x580417101DDB492F, 0, 74)) inSellMenu = true;
                }
            }

            if (inSellMenu) {
                char sellBuf[200];
                sprintf(sellBuf, "~y~[FROSHTN]~w~ Nrx: ~g~$%d~w~ (Min: $%d | Max: $%d)\n~INPUT_FRONTEND_RIGHT~ +$5k | ~INPUT_FRONTEND_LEFT~ -$5k | ~INPUT_CONTEXT~ Nardn", sellPrice, minSellPrice, maxSellPrice);
                ShowHelp(sellBuf);

                if (invoke<BOOL>(0x580417101DDB492F, 0, 175) && sellPrice + 5000 <= maxSellPrice) sellPrice += 5000;
                if (invoke<BOOL>(0x580417101DDB492F, 0, 174) && sellPrice - 5000 >= minSellPrice) sellPrice -= 5000;
                if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                    inSellMenu = false; offerSent = true; offerTimer = 300;
                    ShowNotify("~y~[OFFER]~w~ Dawakari nirdra bo Sakn!");
                }
                if (invoke<BOOL>(0x580417101DDB492F, 0, 177)) inSellMenu = false;
            }

            if (offerSent) {
                if (invoke<BOOL>(0x22AC59A870E6A669, veh, 0)) {
                    offerSent = false; ShowNotify("~r~Sakn la sayaraka dabazi.");
                } else {
                    char accBuf[200];
                    sprintf(accBuf, "~y~[SAKN / KRIYAR]~w~ Dagmai ~INPUT_CONTEXT~ dagra bo ~g~[ACCEPT]~w~ krdni sayara ba $%d", sellPrice);
                    ShowHelp(accBuf);

                    if (invoke<BOOL>(0x580417101DDB492F, 0, 51)) {
                        offerSent = false;
                        SetPlayerMoney(GetPlayerMoney() + sellPrice);
                        Ped passenger = invoke<Ped>(0xBB40DD2270B65366, veh, 0);
                        invoke<int>(0xD3DBCE61A490BE02, player, veh, 0);
                        if (invoke<BOOL>(0x7239B21A38F536BA, passenger)) invoke<int>(0xF75B0D629E1C063D, passenger, veh, -1);
                        ShowNotify("~g~[ACCEPTED] Sayaraka ba sarkawtuyi frosra!");
                    }
                    offerTimer--;
                    if (offerTimer <= 0) { offerSent = false; ShowNotify("~r~Kati Accept tawaw bw."); }
                }
            }
        } else {
            inSellMenu = false; offerSent = false;
        }

        scriptWait(0);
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
