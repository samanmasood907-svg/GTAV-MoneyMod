#include <windows.h>
#include <vector>
#include <string>
#include <cstdio>
#include <cmath>
#include <fstream>

typedef unsigned long long UINT64;
typedef unsigned int Hash;
typedef int Entity;
typedef int Ped;
typedef int Vehicle;
typedef int Blip;

extern "C" {
    __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
    __declspec(dllimport) void scriptUnregister(HMODULE module);
    __declspec(dllimport) void scriptWait(DWORD time);
    __declspec(dllimport) void nativeInit(UINT64 hash);
    __declspec(dllimport) void nativePush64(UINT64 val);
    __declspec(dllimport) PUINT64 nativeCall();
}

template <typename T> inline void pushArg(T val) { UINT64 v = 0; *(T*)&v = val; nativePush64(v); }
template <typename R, typename... Args> inline R invoke(UINT64 hash, Args... args) {
    nativeInit(hash); int d[] = { 0, ((void)pushArg(args), 0)... }; (void)d; return *(R*)nativeCall();
}
template <typename... Args> inline void invokeVoid(UINT64 hash, Args... args) {
    nativeInit(hash); int d[] = { 0, ((void)pushArg(args), 0)... }; (void)d; nativeCall();
}

struct Vector3 { float x, y, z; };
struct CarItem { std::string name; std::string model; int price; };
enum Team { TEAM_NONE = 0, TEAM_POLICE = 1, TEAM_GANG = 2, TEAM_CIVILIAN = 3 };
enum MenuState { MENU_NONE = 0, MENU_TEAM_SELECT, MENU_ACTION_R, MENU_POLICE_GARAGE, MENU_CLOTHING, MENU_POLICE_WEAPONS, MENU_CAR_DEALER, MENU_CUSTOM_REPAIR };

Team currentTeam = TEAM_NONE; bool teamSelected = false;
MenuState activeMenu = MENU_TEAM_SELECT; int menuIndex = 0;
Ped cuffedPed = 0; bool isPedCuffed = false;
float currentFuel = 100.0f; int playerMoney = 500000;
Vehicle previewVeh = 0; int lastPreviewIndex = -1;
int navDelay = 0; int savedOutfit = 0; int saveTimer = 0;

Vector3 policeStationPos = { 425.1f, -979.5f, 30.7f };
Vector3 policeGaragePos  = { 452.0f, -1018.0f, 28.4f };
Vector3 policeShopPos    = { 441.2f, -981.9f, 30.6f };
Vector3 policeWeaponPos  = { 444.5f, -981.9f, 30.6f };
Vector3 gangBasePos      = { 105.0f, -1940.0f, 20.8f };
Vector3 gangShopPos      = { 75.4f, -1392.8f, 29.3f };
Vector3 carDealerPos     = { -45.0f, -1098.0f, 26.4f };
Vector3 gasStationPos    = { -70.0f, -1761.0f, 29.5f };
Vector3 repairCustomPos  = { -338.0f, -136.0f, 39.0f };

std::vector<CarItem> policeCars = { {"Police Cruiser","police",0}, {"Police Buffalo","police2",0}, {"Interceptor","police3",0}, {"Sheriff","sheriff",0}, {"SWAT Riot","riot",0}, {"Police Bike","policeb",0} };
std::vector<CarItem> dealerCars = { {"Zentorno","zentorno",150000}, {"Adder","adder",200000}, {"Kuruma","kuruma",85000}, {"Sultan RS","sultanrs",95000}, {"G-Class","dubsta2",120000}, {"Turismo R","turismor",180000} };
Ped PLAYER_PED_ID() { return invoke<Ped>(0xD80958FC74E988A6); }
Vector3 GET_ENTITY_COORDS(Entity e, bool alive) { return invoke<Vector3>(0x3FEF770D40960D5A, e, alive); }
void SET_ENTITY_COORDS(Entity e, float x, float y, float z, bool xA, bool yA, bool zA, bool clear) { invokeVoid(0x06843DA7060A026B, e, x, y, z, xA, yA, zA, clear); }
bool DOES_ENTITY_EXIST(Entity e) { return invoke<bool>(0x7239B21A38F536BA, e); }
float GET_ENTITY_SPEED(Entity e) { return invoke<float>(0xD5037BA82E12416F, e); }
bool IS_PED_IN_ANY_VEHICLE(Ped p, bool atGetIn) { return invoke<bool>(0x997ABD671D25CA0B, p, atGetIn); }
Vehicle GET_VEHICLE_PED_IS_IN(Ped p, bool last) { return invoke<Vehicle>(0x9A9112A0FE9A4713, p, last); }
void SET_PED_INTO_VEHICLE(Ped p, Vehicle v, int seat) { invokeVoid(0xF75B0D629E1C063D, p, v, seat); }
void SET_PED_COMPONENT_VARIATION(Ped p, int comp, int draw, int tex, int pal) { invokeVoid(0x262B14F48D29DE80, p, comp, draw, tex, pal); }
bool IS_CONTROL_JUST_PRESSED(int pad, int ctrl) { return invoke<bool>(0x580417101DDB492F, pad, ctrl); }
void DRAW_RECT(float x, float y, float w, float h, int r, int g, int b, int a) { invokeVoid(0x3A618A217E5154F0, x, y, w, h, r, g, b, a, false); }
void DRAW_MARKER(int type, float x, float y, float z, float dx, float dy, float dz, float rx, float ry, float rz, float sx, float sy, float sz, int r, int g, int b, int a, bool bob, bool face, int p19, bool rot, const char* dict, const char* name, bool drawOnEnts) {
    invokeVoid(0x28477EC23D892089, type, x, y, z, dx, dy, dz, rx, ry, rz, sx, sy, sz, r, g, b, a, bob, face, p19, rot, dict, name, drawOnEnts);
}
void SET_NEW_WAYPOINT(float x, float y) { invokeVoid(0xFE43368D2AA4F2FC, x, y); }
void REMOVE_ALL_PED_WEAPONS(Ped p) { invokeVoid(0xF25DF915FA38C5F3, p, true); }
void GIVE_WEAPON_TO_PED(Ped p, const char* weaponName, int ammo) {
    Hash wHash = invoke<Hash>(0xD24D37CC275948CC, weaponName);
    invokeVoid(0xBF0FD6E56C964FCB, p, wHash, ammo, false, true);
}

bool IsConfirmPressed() { return IS_CONTROL_JUST_PRESSED(0, 18) || IS_CONTROL_JUST_PRESSED(0, 201) || (GetAsyncKeyState('A') & 1) || (GetAsyncKeyState(VK_RETURN) & 1); }
bool IsClosePressed()   { return IS_CONTROL_JUST_PRESSED(0, 22) || IS_CONTROL_JUST_PRESSED(0, 177) || (GetAsyncKeyState('X') & 1) || (GetAsyncKeyState(VK_BACK) & 1); }
bool IsMenuRPressed()   { return IS_CONTROL_JUST_PRESSED(0, 44) || IS_CONTROL_JUST_PRESSED(0, 45) || (GetAsyncKeyState('R') & 1); }

void ShowNotification(const char* text) {
    invokeVoid(0x202709F4C58A0424, "STRING"); invokeVoid(0x6C188BE134E074AA, text); invokeVoid(0x2ED7843F8F801023, false, false);
}

void DrawText2D(const char* text, float x, float y, float scale, int r, int g, int b, int a, bool center = false) {
    invokeVoid(0x66E0276CC5F6B9DA, 4); invokeVoid(0x038C1F517D7FDCF8, 0); invokeVoid(0x07C837F9A01C34C9, scale, scale);
    invokeVoid(0xBE6B23FFA53FB442, r, g, b, a); invokeVoid(0x1CA3E9EAC9D93E5E); invokeVoid(0x2513DFB0FB8400FE);
    invokeVoid(0xC02F4DBFB51D988B, center); invokeVoid(0x25FBB336DF1804CB, "STRING");
    invokeVoid(0x6C188BE134E074AA, text); invokeVoid(0xCD015E5BB0D96A57, x, y);
}

void CreateMapBlip(Vector3 pos, int sprite, int color, const char* name) {
    Blip blip = invoke<Blip>(0x5A039BB0BCA604B6, pos.x, pos.y, pos.z);
    invokeVoid(0xDF735600A4696DAF, blip, sprite); invokeVoid(0x03D7FB09E75D6B7E, blip, color);
    invokeVoid(0xBE8BE4FE60E27B72, blip, true); invokeVoid(0xF9113A30DE5C6670, "STRING");
    invokeVoid(0x6C188BE134E074AA, name); invokeVoid(0xBC38B49BCB83BC9B, blip);
}

float GetDistance(Vector3 a, Vector3 b) {
    float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return std::sqrt(dx*dx + dy*dy + dz*dz);
}

void SavePlayerData(Vector3 pos) {
    std::ofstream file("KurdRPSave.txt");
    if (file.is_open()) {
        file << (int)currentTeam << " " << savedOutfit << " " << playerMoney << " " << pos.x << " " << pos.y << " " << pos.z;
        file.close();
    }
}

bool LoadPlayerData(Ped playerPed) {
    std::ifstream file("KurdRPSave.txt");
    int t = 0; float x = 0, y = 0, z = 0;
    if (file.is_open() && (file >> t >> savedOutfit >> playerMoney >> x >> y >> z)) {
        file.close();
        if (t >= 1 && t <= 3) {
            currentTeam = (Team)t; teamSelected = true; activeMenu = MENU_NONE;
            SET_ENTITY_COORDS(playerPed, x, y, z, false, false, false, true);
            if (currentTeam == TEAM_POLICE) {
                SET_PED_COMPONENT_VARIATION(playerPed, 11, (savedOutfit==0)?55:(savedOutfit==1?53:48), 0, 0);
                SET_PED_COMPONENT_VARIATION(playerPed, 4, (savedOutfit==1)?33:35, 0, 0);
            } else if (currentTeam == TEAM_GANG) {
                SET_PED_COMPONENT_VARIATION(playerPed, 11, (savedOutfit==0)?14:(savedOutfit==1?29:7), 0, 0);
                SET_PED_COMPONENT_VARIATION(playerPed, 4, (savedOutfit==0)?7:(savedOutfit==1?24:5), 0, 0);
                GIVE_WEAPON_TO_PED(playerPed, "WEAPON_ASSAULTRIFLE", 250);
                GIVE_WEAPON_TO_PED(playerPed, "WEAPON_MICROSMG", 200);
                GIVE_WEAPON_TO_PED(playerPed, "WEAPON_PISTOL", 100);
            } else { REMOVE_ALL_PED_WEAPONS(playerPed); }
            return true;
        }
    }
    return false;
}
void ClearPreviewVehicle() {
    if (previewVeh != 0 && DOES_ENTITY_EXIST(previewVeh)) {
        invokeVoid(0xEA386986E786A54F, &previewVeh);
        previewVeh = 0; lastPreviewIndex = -1;
    }
}

void UpdatePreviewVehicle(const char* modelName, Vector3 pos, float heading) {
    Hash model = invoke<Hash>(0xD24D37CC275948CC, modelName);
    if (invoke<bool>(0x35B9E0803292B641, model)) {
        invokeVoid(0x963D27A58DF860AC, model);
        while (!invoke<bool>(0x98A4EB5D89A0C952, model)) scriptWait(0);
        ClearPreviewVehicle();
        previewVeh = invoke<Vehicle>(0xAF35D0D2583051B0, model, pos.x, pos.y + 3.5f, pos.z, heading, false, false, false);
        invokeVoid(0x428CA6DBD1094446, previewVeh, true);
        invokeVoid(0x44A0870B7E92D7C0, previewVeh, 220, false);
        invokeVoid(0xE532F5D78798DAAB, model);
    }
}

void SpawnFinalVehicle(const char* modelName, Vector3 pos, float heading) {
    ClearPreviewVehicle();
    Hash model = invoke<Hash>(0xD24D37CC275948CC, modelName);
    if (invoke<bool>(0x35B9E0803292B641, model)) {
        invokeVoid(0x963D27A58DF860AC, model);
        while (!invoke<bool>(0x98A4EB5D89A0C952, model)) scriptWait(0);
        Vehicle veh = invoke<Vehicle>(0xAF35D0D2583051B0, model, pos.x, pos.y, pos.z, heading, true, false, false);
        SET_PED_INTO_VEHICLE(PLAYER_PED_ID(), veh, -1);
        invokeVoid(0xE532F5D78798DAAB, model);
        currentFuel = 100.0f;
    }
}

void HandleMenuNavigation(int maxItems) {
    if (navDelay > 0) navDelay--;
    float stickY = invoke<float>(0xEC3C9B8D5327B563, 0, 33);

    if (IS_CONTROL_JUST_PRESSED(0, 172) || (GetAsyncKeyState('K') & 1) || (GetAsyncKeyState(VK_UP) & 1) || (stickY < -0.5f && navDelay == 0)) {
        menuIndex = (menuIndex - 1 + maxItems) % maxItems;
        navDelay = 12;
    }
    if (IS_CONTROL_JUST_PRESSED(0, 173) || (GetAsyncKeyState('P') & 1) || (GetAsyncKeyState(VK_DOWN) & 1) || (stickY > 0.5f && navDelay == 0)) {
        menuIndex = (menuIndex + 1) % maxItems;
        navDelay = 12;
    }
    if (IsClosePressed() && activeMenu != MENU_TEAM_SELECT) {
        ClearPreviewVehicle(); activeMenu = MENU_NONE; menuIndex = 0;
    }
}

void DrawMenuBox(const char* title, const std::vector<std::string>& items, bool large = false) {
    float width = large ? 0.52f : 0.34f, x = large ? 0.50f : 0.22f, y = large ? 0.20f : 0.25f;
    float itemHeight = large ? 0.052f : 0.045f, fontScale = large ? 0.46f : 0.40f;
    DRAW_RECT(x, y, width, itemHeight + 0.01f, 180, 20, 20, 240);
    DrawText2D(title, x, y - 0.018f, fontScale + 0.04f, 255, 255, 255, 255, true);
    for (size_t i = 0; i < items.size(); i++) {
        float itemY = y + ((i + 1) * itemHeight);
        if ((int)i == menuIndex) {
            DRAW_RECT(x, itemY, width, itemHeight, 255, 255, 255, 235);
            DrawText2D(("> " + items[i] + " <").c_str(), x, itemY - 0.016f, fontScale, 0, 0, 0, 255, true);
        } else {
            DRAW_RECT(x, itemY, width, itemHeight, 15, 15, 20, 215);
            DrawText2D(items[i].c_str(), x, itemY - 0.016f, fontScale, 255, 255, 255, 255, true);
        }
    }
    float footerY = y + ((items.size() + 1) * itemHeight);
    DRAW_RECT(x, footerY, width, 0.040f, 10, 10, 10, 240);
    DrawText2D("[Stick / K / P] Jula | [A] Dagrtn | [X] Ladan", x, footerY - 0.014f, 0.34f, 255, 220, 50, 255, true);
}
Ped GetClosestPed(float radius) {
    Ped playerPed = PLAYER_PED_ID(); Vector3 pPos = GET_ENTITY_COORDS(playerPed, true);
    int peds[22]; peds[0] = 10;
    int count = invoke<int>(0x23F8F5FC7E8C4A6B, playerPed, peds, -1);
    Ped closest = 0; float minDist = radius;
    for (int i = 0; i < count; i++) {
        Ped target = peds[i * 2 + 2];
        if (DOES_ENTITY_EXIST(target) && !invoke<bool>(0x3317DEDB88C95038, target, true)) {
            float d = GetDistance(pPos, GET_ENTITY_COORDS(target, true));
            if (d < minDist) { minDist = d; closest = target; }
        }
    }
    return closest;
}

void UpdateTeamAndShops(Ped playerPed, Vector3 pPos, bool& blipsCreated) {
    if (!teamSelected) {
        activeMenu = MENU_TEAM_SELECT;
        std::vector<std::string> teams = {
            "1. POLICE (Bnka w Jli Police)",
            "2. GANG (Bnka w Jli Gang)",
            "3. HAWLATI ASAYI (Be Chak / Civilian)"
        };
        HandleMenuNavigation(3);
        DrawMenuBox("KAM ROLE HALDABZHERIT?", teams, true);
        if (IsConfirmPressed()) {
            teamSelected = true; activeMenu = MENU_NONE;
            REMOVE_ALL_PED_WEAPONS(playerPed);
            if (menuIndex == 0) {
                currentTeam = TEAM_POLICE;
                SET_ENTITY_COORDS(playerPed, policeShopPos.x, policeShopPos.y, policeShopPos.z, false, false, false, true);
                ShowNotification("~b~To Police halbzhard! Jli police bposha.");
            } else if (menuIndex == 1) {
                currentTeam = TEAM_GANG;
                SET_ENTITY_COORDS(playerPed, gangShopPos.x, gangShopPos.y, gangShopPos.z, false, false, false, true);
                ShowNotification("~r~To Gang halbzhard! Jli gang bposha.");
            } else {
                currentTeam = TEAM_CIVILIAN;
                ShowNotification("~g~To Hawlati Asayi halbzhard!");
            }
            SavePlayerData(GET_ENTITY_COORDS(playerPed, true));
            menuIndex = 0;
            if (!blipsCreated) {
                CreateMapBlip(carDealerPos, 225, 2, "Peshangay Sayara"); CreateMapBlip(gasStationPos, 361, 1, "Benzinxana"); CreateMapBlip(repairCustomPos, 72, 5, "Chakkrdnawa w Custom");
                if (currentTeam == TEAM_POLICE) { CreateMapBlip(policeStationPos, 60, 3, "Bnkay Police"); CreateMapBlip(policeShopPos, 73, 3, "Shopi Jli Police"); }
                else if (currentTeam == TEAM_GANG) { CreateMapBlip(gangBasePos, 84, 1, "Bnkay Gang"); CreateMapBlip(gangShopPos, 73, 1, "Shopi Jli Gang"); }
                blipsCreated = true;
            }
        }
        return;
    }

    if (currentTeam == TEAM_CIVILIAN) return;

    Vector3 myShop = (currentTeam == TEAM_POLICE) ? policeShopPos : gangShopPos;
    DRAW_MARKER(1, myShop.x, myShop.y, myShop.z - 1.0f, 0, 0, 0, 0, 0, 0, 2.0f, 2.0f, 1.0f, (currentTeam == TEAM_POLICE)?0:255, 100, (currentTeam == TEAM_POLICE)?255:0, 160, false, true, 2, false, nullptr, nullptr, false);
    if (GetDistance(pPos, myShop) < 1.6f && activeMenu == MENU_NONE) { activeMenu = MENU_CLOTHING; menuIndex = 0; }
    if (activeMenu == MENU_CLOTHING) {
        std::vector<std::string> clothes = (currentTeam == TEAM_POLICE) ? std::vector<std::string>{"Jli Rasmi LSPD", "Jli SWAT", "Jli Traffic"} : std::vector<std::string>{"Jli Gang (Green)", "Jli Mafia", "Jli Street Gang"};
        HandleMenuNavigation(3); DrawMenuBox("SHOPPINGI JLUBARG", clothes);
        if (IsConfirmPressed()) {
            savedOutfit = menuIndex;
            if (currentTeam == TEAM_POLICE) {
                SET_PED_COMPONENT_VARIATION(playerPed, 11, (menuIndex==0)?55:(menuIndex==1?53:48), 0, 0); SET_PED_COMPONENT_VARIATION(playerPed, 4, (menuIndex==1)?33:35, 0, 0);
                SET_NEW_WAYPOINT(policeStationPos.x, policeStationPos.y); ShowNotification("~b~Jli Police poshra! Baznay tanisht bo chak bakar bhena.");
            } else {
                SET_PED_COMPONENT_VARIATION(playerPed, 11, (menuIndex==0)?14:(menuIndex==1?29:7), 0, 0); SET_PED_COMPONENT_VARIATION(playerPed, 4, (menuIndex==0)?7:(menuIndex==1?24:5), 0, 0);
                GIVE_WEAPON_TO_PED(playerPed, "WEAPON_ASSAULTRIFLE", 250);
                GIVE_WEAPON_TO_PED(playerPed, "WEAPON_MICROSMG", 200);
                GIVE_WEAPON_TO_PED(playerPed, "WEAPON_PISTOL", 100);
                GIVE_WEAPON_TO_PED(playerPed, "WEAPON_KNIFE", 1);
                SET_NEW_WAYPOINT(gangBasePos.x, gangBasePos.y); ShowNotification("~g~Jli Gang poshra w chaki gangt pedrawa!");
            }
            SavePlayerData(pPos);
            activeMenu = MENU_NONE;
        }
    }

    if (currentTeam == TEAM_POLICE) {
        DRAW_MARKER(1, policeWeaponPos.x, policeWeaponPos.y, policeWeaponPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 1.8f, 1.8f, 1.0f, 0, 180, 255, 180, false, true, 2, false, nullptr, nullptr, false);
        if (GetDistance(pPos, policeWeaponPos) < 1.5f && activeMenu == MENU_NONE) { activeMenu = MENU_POLICE_WEAPONS; menuIndex = 0; }
        if (activeMenu == MENU_POLICE_WEAPONS) {
            std::vector<std::string> wOpts = { "Hamw Chakakani Police (Full Kit)", "Carbine Rifle (M4)", "Pump Shotgun", "Tazer & Nightstick" };
            HandleMenuNavigation(4); DrawMenuBox("CHAKAKANI POLICE (ARMORY)", wOpts);
            if (IsConfirmPressed()) {
                if (menuIndex == 0) {
                    GIVE_WEAPON_TO_PED(playerPed, "WEAPON_CARBINERIFLE", 300); GIVE_WEAPON_TO_PED(playerPed, "WEAPON_PUMPSHOTGUN", 100);
                    GIVE_WEAPON_TO_PED(playerPed, "WEAPON_COMBATPISTOL", 150); GIVE_WEAPON_TO_PED(playerPed, "WEAPON_STUNGUN", 1);
                    GIVE_WEAPON_TO_PED(playerPed, "WEAPON_NIGHTSTICK", 1); ShowNotification("~b~Hamw chakeki policet wargrt!");
                } else if (menuIndex == 1) GIVE_WEAPON_TO_PED(playerPed, "WEAPON_CARBINERIFLE", 300);
                else if (menuIndex == 2) GIVE_WEAPON_TO_PED(playerPed, "WEAPON_PUMPSHOTGUN", 100);
                else if (menuIndex == 3) { GIVE_WEAPON_TO_PED(playerPed, "WEAPON_STUNGUN", 1); GIVE_WEAPON_TO_PED(playerPed, "WEAPON_NIGHTSTICK", 1); }
                activeMenu = MENU_NONE;
            }
        }
    }

    if (IsMenuRPressed() && activeMenu == MENU_NONE) { activeMenu = MENU_ACTION_R; menuIndex = 0; }
    if (activeMenu == MENU_ACTION_R) {
        std::vector<std::string> rOpts = { "ROBBERY (Dzi krdn)", "Handcuff (Kalapcha)", "Put to car (Naw sayara)", "Take out of car (Darawa)" };
        HandleMenuNavigation(4); DrawMenuBox((currentTeam == TEAM_POLICE) ? "LISTI POLICE (R)" : "LISTI GANG (R)", rOpts);
        if (IsConfirmPressed()) {
            Ped target = isPedCuffed ? cuffedPed : GetClosestPed(3.5f);
            if (target != 0 && DOES_ENTITY_EXIST(target)) {
                if (menuIndex == 0) { playerMoney += 5000; SavePlayerData(pPos); ShowNotification("~g~Robbery sarkawtw bw! +$5,000"); }
                else if (menuIndex == 1) {
                    isPedCuffed = !isPedCuffed; cuffedPed = isPedCuffed ? target : 0; invokeVoid(0xDF1AF8B5D56542FA, target, isPedCuffed);
                    if (isPedCuffed) { invokeVoid(0xF2EAB31979A7F910, target, -1, playerPed, -1, false); ShowNotification("~g~Kalapcha kra!"); }
                    else { invokeVoid(0xAAA34F8A7CB32098, target); ShowNotification("~y~Kalapchaka krayawa."); }
                } else if (menuIndex == 2) {
                    Vehicle nearVeh = invoke<Vehicle>(0xF73EB622C4F1689B, pPos.x, pPos.y, pPos.z, 6.0f, 0, 70);
                    if (DOES_ENTITY_EXIST(nearVeh)) { SET_PED_INTO_VEHICLE(target, nearVeh, 2); ShowNotification("~g~Xraya naw sayaraka!"); }
                } else if (menuIndex == 3 && IS_PED_IN_ANY_VEHICLE(target, false)) { invokeVoid(0xD3DBCE61A490BE02, target, 0, 0); ShowNotification("~y~Henraya darawa!"); }
            } else ShowNotification("~r~Hich kasik la nzikt niya!");
            activeMenu = MENU_NONE;
        }
    }
}
void UpdateVehiclesAndGauge(Ped playerPed, Vector3 pPos) {
    if (currentTeam == TEAM_POLICE) {
        DRAW_MARKER(1, policeGaragePos.x, policeGaragePos.y, policeGaragePos.z - 1.0f, 0, 0, 0, 0, 0, 0, 3.8f, 3.8f, 1.2f, 255, 0, 0, 180, false, true, 2, false, nullptr, nullptr, false);
        if (GetDistance(pPos, policeGaragePos) < 2.8f && activeMenu == MENU_NONE) { activeMenu = MENU_POLICE_GARAGE; menuIndex = 0; lastPreviewIndex = -1; }
    }
    if (activeMenu == MENU_POLICE_GARAGE) {
        if (menuIndex != lastPreviewIndex) { UpdatePreviewVehicle(policeCars[menuIndex].model.c_str(), policeGaragePos, 90.0f); lastPreviewIndex = menuIndex; }
        std::vector<std::string> names; for (const auto& c : policeCars) names.push_back(c.name);
        HandleMenuNavigation((int)names.size()); DrawMenuBox("GARAGE SAYARAKANI POLICE", names, true);
        if (IsConfirmPressed()) { SpawnFinalVehicle(policeCars[menuIndex].model.c_str(), policeGaragePos, 90.0f); activeMenu = MENU_NONE; }
    }

    DRAW_MARKER(1, carDealerPos.x, carDealerPos.y, carDealerPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 3.5f, 3.5f, 1.2f, 0, 255, 0, 160, false, true, 2, false, nullptr, nullptr, false);
    if (GetDistance(pPos, carDealerPos) < 2.5f && activeMenu == MENU_NONE) { activeMenu = MENU_CAR_DEALER; menuIndex = 0; lastPreviewIndex = -1; }
    if (activeMenu == MENU_CAR_DEALER) {
        if (menuIndex < (int)dealerCars.size() && menuIndex != lastPreviewIndex) { UpdatePreviewVehicle(dealerCars[menuIndex].model.c_str(), carDealerPos, 160.0f); lastPreviewIndex = menuIndex; }
        else if (menuIndex >= (int)dealerCars.size()) ClearPreviewVehicle();
        std::vector<std::string> list; for (const auto& c : dealerCars) list.push_back(c.name + " [$" + std::to_string(c.price) + "]");
        list.push_back(">> FROSHTNI SAYARA (+$50,000) <<");
        HandleMenuNavigation((int)list.size()); char tBuf[64]; std::sprintf(tBuf, "PESHANGAY SAYARA ($%d)", playerMoney); DrawMenuBox(tBuf, list, true);
        if (IsConfirmPressed()) {
            if (menuIndex < (int)dealerCars.size() && playerMoney >= dealerCars[menuIndex].price) { playerMoney -= dealerCars[menuIndex].price; SpawnFinalVehicle(dealerCars[menuIndex].model.c_str(), carDealerPos, 160.0f); SavePlayerData(pPos); }
            else if (menuIndex >= (int)dealerCars.size() && IS_PED_IN_ANY_VEHICLE(playerPed, false)) { Vehicle v = GET_VEHICLE_PED_IS_IN(playerPed, false); invokeVoid(0xEA386986E786A54F, &v); playerMoney += 50000; SavePlayerData(pPos); }
            ClearPreviewVehicle(); activeMenu = MENU_NONE;
        }
    }

    DRAW_MARKER(1, gasStationPos.x, gasStationPos.y, gasStationPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 4.0f, 4.0f, 1.0f, 255, 165, 0, 160, false, true, 2, false, nullptr, nullptr, false);
    if (GetDistance(pPos, gasStationPos) < 3.5f && IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
        DrawText2D("Press [A] to Refuel ($50)", 0.5f, 0.80f, 0.45f, 255, 200, 0, 255, true);
        if (IsConfirmPressed()) { currentFuel = 100.0f; playerMoney -= 50; invokeVoid(0x2497C4717C8B881E, GET_VEHICLE_PED_IS_IN(playerPed, false), true, true, false); ShowNotification("~g~Benzin pr krayawa!"); }
    }

    DRAW_MARKER(1, repairCustomPos.x, repairCustomPos.y, repairCustomPos.z - 1.0f, 0, 0, 0, 0, 0, 0, 4.0f, 4.0f, 1.0f, 0, 200, 255, 160, false, true, 2, false, nullptr, nullptr, false);
    if (GetDistance(pPos, repairCustomPos) < 3.5f && IS_PED_IN_ANY_VEHICLE(playerPed, false) && activeMenu == MENU_NONE) { activeMenu = MENU_CUSTOM_REPAIR; menuIndex = 0; }
    if (activeMenu == MENU_CUSTOM_REPAIR) {
        std::vector<std::string> opts = { "Full Repair", "Rang: Rash", "Rang: Soor", "Full Turbo" };
        HandleMenuNavigation(4); DrawMenuBox("CHAKKRDNAWA W CUSTOM", opts);
        if (IsConfirmPressed()) {
            Vehicle veh = GET_VEHICLE_PED_IS_IN(playerPed, false);
            if (menuIndex == 0) { invokeVoid(0x115722B1B9C14C1C, veh); invokeVoid(0x953DA1E1B12C0491, veh); }
            else if (menuIndex == 1) invokeVoid(0x4F1D4BE3A7F24601, veh, 12, 12);
            else if (menuIndex == 2) invokeVoid(0x4F1D4BE3A7F24601, veh, 120, 120);
            else if (menuIndex == 3) { invokeVoid(0x1F2AA07F00B3217A, veh, 0); invokeVoid(0x2A1F4F37F95BAD08, veh, 18, true); }
            activeMenu = MENU_NONE;
        }
    }

    if (IS_PED_IN_ANY_VEHICLE(playerPed, false)) {
        Vehicle veh = GET_VEHICLE_PED_IS_IN(playerPed, false);
        float speed = GET_ENTITY_SPEED(veh) * 3.6f;
        float health = invoke<float>(0xC45D23BAF168AAB8, veh);
        int dmg = (int)((1000.0f - (health < 0 ? 0 : health)) / 10.0f); if (dmg < 0) dmg = 0;
        if (speed > 1.0f) { currentFuel -= (speed * 0.00012f); if (currentFuel <= 0.0f) { currentFuel = 0.0f; invokeVoid(0x2497C4717C8B881E, veh, false, true, true); } }
        float gx = 0.88f, gy = 0.80f; DRAW_RECT(gx, gy, 0.13f, 0.19f, 10, 10, 15, 220);
        char s1[32], s2[32], s3[32]; std::sprintf(s1, "%.0f KM/H", speed); std::sprintf(s2, "FUEL: %.0f%%", currentFuel); std::sprintf(s3, "DAMAGE: %d%%", dmg);
        DrawText2D(s1, gx, gy - 0.070f, 0.48f, 255, 255, 255, 255, true);
        DrawText2D(s2, gx, gy - 0.015f, 0.40f, (currentFuel < 20.0f)?255:50, (currentFuel < 20.0f)?50:255, 50, 255, true);
        DrawText2D(s3, gx, gy + 0.035f, 0.40f, 255, (dmg > 50)?50:210, 50, 255, true);
    }
}

void ScriptMain() {
    bool blipsCreated = false;
    bool saveChecked = false;

    while (true) {
        Ped playerPed = PLAYER_PED_ID();
        Vector3 pPos = GET_ENTITY_COORDS(playerPed, true);

        if (!saveChecked) {
            scriptWait(1500);
            playerPed = PLAYER_PED_ID();
            if (LoadPlayerData(playerPed)) {
                ShowNotification("~g~Baxerbeitawa! Data w shwenakat garayawa.");
                CreateMapBlip(carDealerPos, 225, 2, "Peshangay Sayara");
                CreateMapBlip(gasStationPos, 361, 1, "Benzinxana");
                CreateMapBlip(repairCustomPos, 72, 5, "Chakkrdnawa w Custom");
                if (currentTeam == TEAM_POLICE) { CreateMapBlip(policeStationPos, 60, 3, "Bnkay Police"); CreateMapBlip(policeShopPos, 73, 3, "Shopi Jli Police"); }
                else if (currentTeam == TEAM_GANG) { CreateMapBlip(gangBasePos, 84, 1, "Bnkay Gang"); CreateMapBlip(gangShopPos, 73, 1, "Shopi Jli Gang"); }
                blipsCreated = true;
            }
            saveChecked = true;
            continue;
        }

        UpdateTeamAndShops(playerPed, pPos, blipsCreated);
        if (teamSelected) {
            UpdateVehiclesAndGauge(playerPed, pPos);
            saveTimer++;
            if (saveTimer >= 300) {
                SavePlayerData(pPos);
                saveTimer = 0;
            }
        }
        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_ATTACH) scriptRegister(hInstance, ScriptMain);
    else if (reason == DLL_PROCESS_DETACH) scriptUnregister(hInstance);
    return TRUE;
}
