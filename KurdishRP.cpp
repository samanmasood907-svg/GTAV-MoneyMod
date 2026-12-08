#include <windows.h>
#include <vector>
#include <string>
#include <cmath>
#include <cstdio>

typedef void(*PresentCallback)(void*);
extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(DWORD time);
extern "C" __declspec(dllimport) void nativeInit(UINT64 hash);
extern "C" __declspec(dllimport) void nativePush64(UINT64 val);
extern "C" __declspec(dllimport) PUINT64 nativeCall();

template <typename T>
T invoke(UINT64 hash) {
    nativeInit(hash);
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename P1>
T invoke(UINT64 hash, P1 p1) {
    nativeInit(hash);
    nativePush64(*(UINT64*)&p1);
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename P1, typename P2>
T invoke(UINT64 hash, P1 p1, P2 p2) {
    nativeInit(hash);
    nativePush64(*(UINT64*)&p1);
    nativePush64(*(UINT64*)&p2);
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename P1, typename P2, typename P3>
T invoke(UINT64 hash, P1 p1, P2 p2, P3 p3) {
    nativeInit(hash);
    nativePush64(*(UINT64*)&p1);
    nativePush64(*(UINT64*)&p2);
    nativePush64(*(UINT64*)&p3);
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename P1, typename P2, typename P3, typename P4>
T invoke(UINT64 hash, P1 p1, P2 p2, P3 p3, P4 p4) {
    nativeInit(hash);
    nativePush64(*(UINT64*)&p1);
    nativePush64(*(UINT64*)&p2);
    nativePush64(*(UINT64*)&p3);
    nativePush64(*(UINT64*)&p4);
    return *reinterpret_cast<T*>(nativeCall());
}

template <typename T, typename P1, typename P2, typename P3, typename P4, typename P5>
T invoke(UINT64 hash, P1 p1, P2 p2, P3 p3, P4 p4, P5 p5) {
    nativeInit(hash);
    nativePush64(*(UINT64*)&p1);
    nativePush64(*(UINT64*)&p2);
    nativePush64(*(UINT64*)&p3);
    nativePush64(*(UINT64*)&p4);
    nativePush64(*(UINT64*)&p5);
    return *reinterpret_cast<T*>(nativeCall());
}
template <typename T, typename P1, typename P2, typename P3, typename P4, typename P5, typename P6>
T invoke(UINT64 hash, P1 p1, P2 p2, P3 p3, P4 p4, P5 p5, P6 p6) {
    nativeInit(hash);
    nativePush64(*(UINT64*)&p1);
    nativePush64(*(UINT64*)&p2);
    nativePush64(*(UINT64*)&p3);
    nativePush64(*(UINT64*)&p4);
    nativePush64(*(UINT64*)&p5);
    nativePush64(*(UINT64*)&p6);
    return *reinterpret_cast<T*>(nativeCall());
}

struct Vector3 { float x, y, z; };

float GetDist(Vector3 a, Vector3 b) {
    return sqrtf((a.x - b.x)*(a.x - b.x) + (a.y - b.y)*(a.y - b.y) + (a.z - b.z)*(a.z - b.z));
}

int PlayerPed() { return invoke<int>(0xD80958FC74E988A6); }

Vector3 GetCoords(int ent) {
    nativeInit(0x3FEF770D40960D5A);
    nativePush64(ent);
    nativePush64(1);
    PUINT64 res = nativeCall();
    return { *(float*)&res[0], *(float*)&res[2], *(float*)&res[4] };
}

void SetCoords(int ent, float x, float y, float z) {
    nativeInit(0x06843DA7060A026B);
    nativePush64(ent);
    nativePush64(*(UINT64*)&x);
    nativePush64(*(UINT64*)&y);
    nativePush64(*(UINT64*)&z);
    nativePush64(0);
    nativePush64(0);
    nativePush64(0);
    nativePush64(1);
    nativeCall();
}

void DrawRect(float x, float y, float w, float h, int r, int g, int b, int a) {
    nativeInit(0x3A618A217E5154F0);
    nativePush64(*(UINT64*)&x);
    nativePush64(*(UINT64*)&y);
    nativePush64(*(UINT64*)&w);
    nativePush64(*(UINT64*)&h);
    nativePush64(r);
    nativePush64(g);
    nativePush64(b);
    nativePush64(a);
    nativeCall();
}

void DrawTextUI(const char* text, float x, float y, float scale, int r, int g, int b, bool center) {
    invoke<void>(0x66E0276CC5F6B9DA, 0);
    nativeInit(0x07C837F9A01C34C9);
    nativePush64(*(UINT64*)&scale);
    nativePush64(*(UINT64*)&scale);
    nativeCall();
    invoke<void>(0xBE6B23FFA53FB442, r, g, b, 255);
    invoke<void>(0xC02F4DBFB51D988B, center ? 1 : 0);
    invoke<void>(0x25FBB336DF1804CB, "STRING");
    invoke<void>(0x6C188BE134E074AA, text);
    nativeInit(0xCD015E5BB0D96A57);
    nativePush64(*(UINT64*)&x);
    nativePush64(*(UINT64*)&y);
    nativeCall();
}

void DrawSubtitle(const char* text) {
    invoke<void>(0xB87A37EEB7FAA67D, "STRING");
    invoke<void>(0x6C188BE134E074AA, text);
    invoke<void>(0x9D77056A530643F6, 100, 1);
}

void Notify(const char* msg) {
    invoke<void>(0x202709F4C58A0424, "STRING");
    invoke<void>(0x6C188BE134E074AA, msg);
    invoke<int>(0x2ED7843F8F801023, 0, 1);
}
void DrawMarker(float x, float y, float z, float scale, int r, int g, int b) {
    float zero = 0.0f;
    float h = 1.0f;
    nativeInit(0x28477EC23D892089);
    nativePush64(1);
    nativePush64(*(UINT64*)&x);
    nativePush64(*(UINT64*)&y);
    nativePush64(*(UINT64*)&z);
    nativePush64(*(UINT64*)&zero);
    nativePush64(*(UINT64*)&zero);
    nativePush64(*(UINT64*)&zero);
    nativePush64(*(UINT64*)&zero);
    nativePush64(*(UINT64*)&zero);
    nativePush64(*(UINT64*)&zero);
    nativePush64(*(UINT64*)&scale);
    nativePush64(*(UINT64*)&scale);
    nativePush64(*(UINT64*)&h);
    nativePush64(r);
    nativePush64(g);
    nativePush64(b);
    nativePush64(180);
    nativePush64(0);
    nativePush64(0);
    nativePush64(2);
    nativePush64(0);
    nativePush64(0);
    nativePush64(0);
    nativePush64(0);
    nativeCall();
}

UINT32 HashKey(const char* str) {
    return invoke<UINT32>(0xD24D37CC275948CC, str);
}

void AddMoney(int amount) {
    UINT32 statHash = HashKey("SP0_TOTAL_CASH");
    int currentCash = 0;
    nativeInit(0x767FBC2AC802EF3D);
    nativePush64(statHash);
    nativePush64((UINT64)&currentCash);
    nativePush64(-1);
    nativeCall();
    currentCash += amount;
    if (currentCash < 0) currentCash = 0;
    invoke<void>(0xB3271D7AB655B441, statHash, currentCash, 1);
}

void SpawnCar(const char* modelName, float x, float y, float z) {
    UINT32 hash = HashKey(modelName);
    invoke<void>(0x963D27A58DF860AC, hash);
    int tries = 0;
    while (!invoke<bool>(0x98A4EB5D89A0C952, hash) && tries < 60) {
        scriptWait(10);
        tries++;
    }
    if (invoke<bool>(0x98A4EB5D89A0C952, hash)) {
        float heading = invoke<float>(0xE83D4F9BA2A38914, PlayerPed());
        nativeInit(0xAF35D0D2583051B0);
        nativePush64(hash);
        nativePush64(*(UINT64*)&x);
        nativePush64(*(UINT64*)&y);
        nativePush64(*(UINT64*)&z);
        nativePush64(*(UINT64*)&heading);
        nativePush64(1);
        nativePush64(0);
        int veh = *(int*)nativeCall();
        invoke<void>(0xF75B0D629E1C063D, PlayerPed(), veh, -1);
        invoke<void>(0xE532F5D78798DAAB, hash);
    }
}

int GetClosestPedNear(Vector3 pos, float radius, int ignorePed) {
    int closest = 0;
    float minDist = radius;
    int handle = 0;
    nativeInit(0xFB0129616833443C);
    nativePush64((UINT64)&handle);
    int ped = *(int*)nativeCall();
    if (ped != 0) {
        do {
            if (ped != ignorePed && invoke<bool>(0x7239B21A38F536BA, ped)) {
                Vector3 c = GetCoords(ped);
                float d = GetDist(pos, c);
                if (d < minDist) {
                    minDist = d;
                    closest = ped;
                }
            }
            nativeInit(0xAB09B5484443BA9A);
            nativePush64(handle);
            nativePush64((UINT64)&ped);
        } while (*(bool*)nativeCall());
        invoke<void>(0x9615C2AD5AD23201, handle);
    }
    return closest;
}
int playerRole = 0; // 0: None, 1: Police, 2: Gang
int menuState = 1;  // 1: Role, 2: PoliceShop, 3: GangShop, 4: ActionMenu(R), 5: PoliceGarage, 6: CarDealer, 7: GasRepair
int selIdx = 0;
float fuel = 100.0f;
int cuffedPed = 0;
bool isCuffed = false;

Vector3 policeShop = { 454.6f, -1017.4f, 27.4f };
Vector3 gangShop = { 106.5f, -1941.2f, 19.8f };
Vector3 policeGarage = { 452.1f, -1018.5f, 27.4f };
Vector3 carDealer = { -43.8f, -1098.2f, 25.4f };
Vector3 gasStation = { 265.0f, -1261.0f, 28.2f };

bool KeyJustPressed(int vKey) {
    static bool keys[256] = { false };
    bool down = (GetAsyncKeyState(vKey) & 0x8000) != 0;
    if (down && !keys[vKey]) {
        keys[vKey] = true;
        return true;
    }
    if (!down) keys[vKey] = false;
    return false;
}

void ScriptMain() {
    scriptWait(1000);
    AddMoney(100000);

    int b1 = invoke<int>(0x5A039BB0BCA604B6, *(UINT64*)&carDealer.x, *(UINT64*)&carDealer.y, *(UINT64*)&carDealer.z);
    invoke<void>(0xDF735600A4696DAF, b1, 225);

    int b2 = invoke<int>(0x5A039BB0BCA604B6, *(UINT64*)&gasStation.x, *(UINT64*)&gasStation.y, *(UINT64*)&gasStation.z);
    invoke<void>(0xDF735600A4696DAF, b2, 361);

    while (true) {
        int ped = PlayerPed();
        Vector3 pPos = GetCoords(ped);

        if (isCuffed && cuffedPed != 0 && invoke<bool>(0x7239B21A38F536BA, cuffedPed)) {
            if (!invoke<bool>(0x997ABD671D25CA0B, cuffedPed, 0)) {
                Vector3 cPos = GetCoords(cuffedPed);
                if (GetDist(pPos, cPos) > 2.2f) {
                    float spd = 1.5f;
                    nativeInit(0xD76B57B44F1E6F8B);
                    nativePush64(cuffedPed);
                    nativePush64(*(UINT64*)&pPos.x);
                    nativePush64(*(UINT64*)&pPos.y);
                    nativePush64(*(UINT64*)&pPos.z);
                    nativePush64(*(UINT64*)&spd);
                    nativePush64(-1);
                    nativePush64(0);
                    nativePush64(0);
                    nativeCall();
                }
            }
        }

        DrawMarker(policeShop.x, policeShop.y, policeShop.z, 1.5f, 0, 100, 255);
        DrawMarker(gangShop.x, gangShop.y, gangShop.z, 1.5f, 0, 220, 50);
        DrawMarker(policeGarage.x, policeGarage.y, policeGarage.z, 2.5f, 255, 0, 0);
        DrawMarker(carDealer.x, carDealer.y, carDealer.z, 2.5f, 255, 220, 0);
        DrawMarker(gasStation.x, gasStation.y, gasStation.z, 3.0f, 255, 120, 0);
        if (menuState == 0) {
            if (GetDist(pPos, policeShop) < 1.6f) {
                if (playerRole == 1) {
                    DrawSubtitle("Dugmay ~y~A ~w~dagra bo Shoppingi Police");
                    if (KeyJustPressed('A')) { menuState = 2; selIdx = 0; }
                } else {
                    DrawSubtitle("~r~Am Shoppinga tanya bo Police a!");
                }
            }

            if (GetDist(pPos, gangShop) < 1.6f) {
                if (playerRole == 2) {
                    DrawSubtitle("Dugmay ~y~A ~w~dagra bo Shoppingi Gang");
                    if (KeyJustPressed('A')) { menuState = 3; selIdx = 0; }
                } else {
                    DrawSubtitle("~r~Am Shoppinga tanya bo Gang a!");
                }
            }

            if (GetDist(pPos, policeGarage) < 2.2f) {
                if (playerRole == 1) {
                    menuState = 5;
                    selIdx = 0;
                } else {
                    DrawSubtitle("~r~Am Garaga tanya bo Police a!");
                }
            }

            if (GetDist(pPos, carDealer) < 2.2f) {
                if (invoke<bool>(0x997ABD671D25CA0B, ped, 0)) {
                    DrawSubtitle("Dugmay ~y~A ~w~dagra bo froshtni sayara ba $15,000");
                    if (KeyJustPressed('A')) {
                        int veh = invoke<int>(0x9A9112A0FE9A4713, ped, 0);
                        invoke<void>(0xEA386986E786A54F, &veh);
                        AddMoney(15000);
                        Notify("~g~Sayaraka froshtra ba $15,000!");
                    }
                } else {
                    menuState = 6;
                    selIdx = 0;
                }
            }

            if (GetDist(pPos, gasStation) < 3.0f && invoke<bool>(0x997ABD671D25CA0B, ped, 0)) {
                menuState = 7;
                selIdx = 0;
            }

            if (KeyJustPressed('R') && (playerRole == 1 || playerRole == 2)) {
                menuState = 4;
                selIdx = 0;
            }
        }

        if (invoke<bool>(0x997ABD671D25CA0B, ped, 0)) {
            int veh = invoke<int>(0x9A9112A0FE9A4713, ped, 0);
            float speed = invoke<float>(0xD5037BA82E12416F, veh);
            if (speed > 1.0f && fuel > 0.0f) fuel -= 0.004f;
            if (fuel <= 0.0f) {
                fuel = 0.0f;
                invoke<void>(0x2497C4717C8B881E, veh, 0, 1, 1);
                DrawSubtitle("~r~Banzint namawa! Bro Banzinxana.");
            }

            float cx = 0.88f, cy = 0.84f;
            for (int a = 0; a < 360; a += 15) {
                float rad = a * 3.14159f / 180.0f;
                DrawRect(cx + cosf(rad) * 0.045f, cy + sinf(rad) * 0.08f, 0.012f, 0.022f, 20, 20, 20, 230);
            }
            DrawRect(cx, cy, 0.085f, 0.14f, 15, 15, 15, 210);

            float health = invoke<float>(0xF271147EB7B40F12, veh) / 10.0f;
            if (health < 0) health = 0;

            char fTxt[32];
            char hTxt[32];
            sprintf_s(fTxt, "Fuel: %d%%", (int)fuel);
            sprintf_s(hTxt, "Health: %d%%", (int)health);
            DrawTextUI(fTxt, cx, cy - 0.03f, 0.35f, fuel > 25 ? 50 : 255, fuel > 25 ? 255 : 50, 50, true);
            DrawTextUI(hTxt, cx, cy + 0.01f, 0.35f, 50, 200, 255, true);
        }
        if (menuState > 0) {
            std::vector<std::string> items;
            std::string title = "";

            if (menuState == 1) {
                title = "HALBZHARDNI BASH (A: Select)";
                items = { "Police (Polis)", "Gang (Chata)" };
            }
            else if (menuState == 2) {
                title = "POLICE SHOP (A: Select | X: Close)";
                items = { "Jli Polisy Asayi", "Jli Hezi Taybat (SWAT)", "Tawaw - Bo Bankay Polis" };
            }
            else if (menuState == 3) {
                title = "GANG SHOP (A: Select | X: Close)";
                items = { "Jli Gang Sawz (Grove)", "Jli Gang Mor (Ballas)", "Tawaw - Bo Bankay Gang" };
            }
            else if (menuState == 4) {
                title = (playerRole == 1) ? "LISTE POLICE (A: Select | X: Close)" : "LISTE GANG (A: Select | X: Close)";
                items = {
                    "^  Handcuff (Kalapcha / Grtn)",
                    "Robbery (Dzi / Pshknin)",
                    "Put to Car (Xstna naw sayara)",
                    "v  Out of Car (Henana darawa)"
                };
            }
            else if (menuState == 5) {
                title = "POLICE GARAGE (A: Spawn | X: Close)";
                items = {
                    "[CAR] Police Cruiser (Standard)",
                    "[CAR] Police Buffalo (Fast)",
                    "[CAR] Police Interceptor (Pursuit)",
                    "[CAR] Unmarked Police (Nahini)",
                    "[BIKE] Police Motorcycle",
                    "[SWAT] Police Riot Armored"
                };
            }
            else if (menuState == 6) {
                title = "CAR DEALERSHIP (A: Buy | X: Close)";
                items = {
                    "Progen T20 - $80,000",
                    "Pegassi Zentorno - $65,000",
                    "Karin Kuruma Armored - $45,000",
                    "Sultan RS Drift - $35,000",
                    "Vapid Dominator - $20,000",
                    "Pegassi Bati 801 Bike - $12,000"
                };
            }
            else if (menuState == 7) {
                title = "GAS & REPAIR (A: Select | X: Close)";
                items = {
                    "Prkrdni Banzin ($100)",
                    "Chak krdnaway Sayara ($250)",
                    "Custom Color ($500)"
                };
            }

            if (KeyJustPressed(VK_UP)) selIdx = (selIdx - 1 + (int)items.size()) % (int)items.size();
            if (KeyJustPressed(VK_DOWN)) selIdx = (selIdx + 1) % (int)items.size();
            if (KeyJustPressed('X') && menuState != 1) menuState = 0;

            if (KeyJustPressed('A')) {
                if (menuState == 1) {
                    if (selIdx == 0) {
                        playerRole = 1;
                        SetCoords(ped, 454.6f, -1017.4f, 28.4f);
                        menuState = 2;
                        selIdx = 0;
                    } else {
                        playerRole = 2;
                        SetCoords(ped, 106.5f, -1941.2f, 20.8f);
                        menuState = 3;
                        selIdx = 0;
                    }
                }
                else if (menuState == 2) {
                    if (selIdx == 0) {
                        invoke<void>(0x262B14F48D29DE80, ped, 11, 55, 0, 0);
                        invoke<void>(0x262B14F48D29DE80, ped, 4, 35, 0, 0);
                        Notify("~b~Jli Polist poshi!");
                    } else if (selIdx == 1) {
                        invoke<void>(0x262B14F48D29DE80, ped, 11, 53, 0, 0);
                        invoke<void>(0x262B14F48D29DE80, ped, 4, 33, 0, 0);
                        Notify("~b~Jli SWAT poshi!");
                    } else {
                        menuState = 0;
                        float bx = 441.2f, by = -981.9f, bz = 30.6f;
                        int b = invoke<int>(0x5A039BB0BCA604B6, *(UINT64*)&bx, *(UINT64*)&by, *(UINT64*)&bz);
                        invoke<void>(0x03D7FB09E75D6B7E, b, 3);
                        invoke<void>(0x4F7D8A9BFB0B43E9, b, 1);
                        Notify("~b~Shweni Police Station la map dyarikra!");
                    }
                }
                else if (menuState == 3) {
                    if (selIdx == 0) {
                        invoke<void>(0x262B14F48D29DE80, ped, 11, 14, 0, 0);
                        invoke<void>(0x262B14F48D29DE80, ped, 4, 7, 0, 0);
                        Notify("~g~Jli Gang Sawzt poshi!");
                    } else if (selIdx == 1) {
                        invoke<void>(0x262B14F48D29DE80, ped, 11, 14, 2, 0);
                        invoke<void>(0x262B14F48D29DE80, ped, 4, 7, 2, 0);
                        Notify("~p~Jli Gang Mort poshi!");
                    } else {
                        menuState = 0;
                        float bx = 85.4f, by = -1959.5f, bz = 20.7f;
                        int b = invoke<int>(0x5A039BB0BCA604B6, *(UINT64*)&bx, *(UINT64*)&by, *(UINT64*)&bz);
                        invoke<void>(0x03D7FB09E75D6B7E, b, 2);
                        invoke<void>(0x4F7D8A9BFB0B43E9, b, 1);
                        Notify("~g~Shweni Gang Base la map dyarikra!");
                    }
                }
                else if (menuState == 4) {
                    int target = (cuffedPed != 0 && invoke<bool>(0x7239B21A38F536BA, cuffedPed)) ? cuffedPed : GetClosestPedNear(pPos, 3.5f, ped);
                    if (target == 0) {
                        Notify("~r~Hich kasek la nzikt niya!");
                    } else {
                        if (selIdx == 0) {
                            isCuffed = !isCuffed;
                            cuffedPed = isCuffed ? target : 0;
                            invoke<void>(0xE1EF3C1216AFF2CD, target);
                            invoke<void>(0x8B3B71C80A29A4BB, target, isCuffed);
                            Notify(isCuffed ? "~y~Kalapcha kra!" : "~g~Kalapcha krayawa!");
                        } else if (selIdx == 1) {
                            AddMoney(950);
                            Notify("~g~Robbery: $950 dola wargrt!");
                        } else if (selIdx == 2) {
                            int veh = invoke<int>(0xF75CD622806185DA, *(UINT64*)&pPos.x, *(UINT64*)&pPos.y, *(UINT64*)&pPos.z, 6.0f, 0, 70);
                            if (veh != 0) {
                                invoke<void>(0xF75B0D629E1C063D, target, veh, 2);
                                Notify("~b~Xraya naw sayara.");
                            } else {
                                Notify("~r~Sayara la nzikt niya!");
                            }
                        } else if (selIdx == 3) {
                            if (invoke<bool>(0x997ABD671D25CA0B, target, 0)) {
                                int veh = invoke<int>(0x9A9112A0FE9A4713, target, 0);
                                invoke<void>(0xD3DBCE61A490BE02, target, veh, 0);
                                Notify("~y~Henraya darawa la sayara.");
                            }
                        }
                    }
                    menuState = 0;
                }
                else if (menuState == 5) {
                    const char* pCars[6] = { "police", "police2", "police3", "police4", "policeb", "riot" };
                    SpawnCar(pCars[selIdx], 452.1f, -1013.5f, 28.4f);
                    fuel = 100.0f;
                    menuState = 0;
                }
                else if (menuState == 6) {
                    const char* dCars[6] = { "t20", "zentorno", "kuruma", "sultanrs", "dominator", "bati" };
                    int prices[6] = { 80000, 65000, 45000, 35000, 20000, 12000 };
                    AddMoney(-prices[selIdx]);
                    SpawnCar(dCars[selIdx], -43.8f, -1093.0f, 26.4f);
                    fuel = 100.0f;
                    Notify("~g~Sayaraka krra!");
                    menuState = 0;
                }
                else if (menuState == 7) {
                    int veh = invoke<int>(0x9A9112A0FE9A4713, ped, 0);
                    if (selIdx == 0) {
                        fuel = 100.0f;
                        AddMoney(-100);
                        invoke<void>(0x2497C4717C8B881E, veh, 1, 1, 0);
                        Notify("~g~Banzin prkrayawa!");
                    } else if (selIdx == 1) {
                        AddMoney(-250);
                        invoke<void>(0x115722B1B9C14C1C, veh);
                        Notify("~g~Sayaraka chak krayawa!");
                    } else if (selIdx == 2) {
                        AddMoney(-500);
                        invoke<void>(0x4F1D4BE3A7F24601, veh, rand() % 150, rand() % 150);
                        Notify("~b~Rangi sayara gordra!");
                    }
                    menuState = 0;
                }
            }

            float mx = 0.5f, my = 0.22f;
            float mw = (menuState == 5 || menuState == 6) ? 0.58f : 0.44f;
            float mh = 0.058f;

            DrawRect(mx, my, mw, mh, 180, 0, 0, 240);
            DrawTextUI(title.c_str(), mx, my - 0.015f, 0.42f, 255, 255, 255, true);

            for (int i = 0; i < (int)items.size(); i++) {
                float iy = my + ((i + 1) * mh);
                if (i == selIdx) {
                    DrawRect(mx, iy, mw, mh, 0, 125, 225, 240);
                } else {
                    DrawRect(mx, iy, mw, mh, 25, 25, 25, 215);
                }
                DrawTextUI(items[i].c_str(), mx, iy - 0.015f, 0.4f, 255, 255, 255, true);
            }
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
