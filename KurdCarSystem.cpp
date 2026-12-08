#include "script.h"
#include "keyboard.h"
#include <cstdio>

Vector3 dealerPos = { -45.2f, -1097.3f, 26.4f };   // پێشانگای سەیارە
Vector3 gasPos    = { -70.2f, -1761.7f, 29.5f };   // بەنزینخانە
Vector3 washPos   = { 26.5f, -1391.9f, 29.3f };    // غەسل
Vector3 customPos = { -338.5f, -136.8f, 39.0f };   // فیتەر و تەعدیل

struct CarItem {
    char* name;
    char* model;
    int price;
};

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

void ShowNotify(char* text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(text);
    UI::_DRAW_NOTIFICATION(false, false);
}

void ShowHelp(char* text) {
    UI::_SET_TEXT_COMPONENT_FORMAT("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(text);
    UI::_DISPLAY_HELP_TEXT_FROM_STRING_LABEL(0, 0, 1, -1);
}

void ShowSubtitle(char* text, int duration) {
    UI::_SET_TEXT_ENTRY_2("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(text);
    UI::_DRAW_SUBTITLE_TIMED(duration, true);
}

int GetPlayerMoney() {
    Hash pHash = ENTITY::GET_ENTITY_MODEL(PLAYER::PLAYER_PED_ID());
    Hash stat = GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH");
    if (pHash == GAMEPLAY::GET_HASH_KEY("player_one")) stat = GAMEPLAY::GET_HASH_KEY("SP1_TOTAL_CASH");
    else if (pHash == GAMEPLAY::GET_HASH_KEY("player_two")) stat = GAMEPLAY::GET_HASH_KEY("SP2_TOTAL_CASH");
    int money = 0;
    STATS::STAT_GET_INT(stat, &money, -1);
    return money;
}

void SetPlayerMoney(int amount) {
    Hash pHash = ENTITY::GET_ENTITY_MODEL(PLAYER::PLAYER_PED_ID());
    Hash stat = GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH");
    if (pHash == GAMEPLAY::GET_HASH_KEY("player_one")) stat = GAMEPLAY::GET_HASH_KEY("SP1_TOTAL_CASH");
    else if (pHash == GAMEPLAY::GET_HASH_KEY("player_two")) stat = GAMEPLAY::GET_HASH_KEY("SP2_TOTAL_CASH");
    STATS::STAT_SET_INT(stat, amount, true);
}

void AddMapBlip(Vector3 pos, int sprite, int color, char* name) {
    Blip b = UI::ADD_BLIP_FOR_COORD(pos.x, pos.y, pos.z);
    UI::SET_BLIP_SPRITE(b, sprite);
    UI::SET_BLIP_COLOUR(b, color);
    UI::BEGIN_TEXT_COMMAND_SET_BLIP_NAME("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING(name);
    UI::END_TEXT_COMMAND_SET_BLIP_NAME(b);
}

void SpawnPreviewCar(char* modelName) {
    if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) VEHICLE::DELETE_VEHICLE(&previewVeh);
    Hash model = GAMEPLAY::GET_HASH_KEY(modelName);
    STREAMING::REQUEST_MODEL(model);
    while (!STREAMING::HAS_MODEL_LOADED(model)) WAIT(0);
    previewVeh = VEHICLE::CREATE_VEHICLE(model, dealerPos.x, dealerPos.y + 3.5f, dealerPos.z, 90.0f, false, false);
    ENTITY::FREEZE_ENTITY_POSITION(previewVeh, true);
    ENTITY::SET_ENTITY_INVINCIBLE(previewVeh, true);
    STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
}
void main() {
    while (true) {
        if (!blipsCreated) {
            AddMapBlip(dealerPos, 225, 2, "Peshangay Sayara");
            AddMapBlip(gasPos, 361, 1, "Banzinxana");
            AddMapBlip(washPos, 100, 3, "Ghasli Sayara");
            AddMapBlip(customPos, 72, 5, "Fitar & Custom");
            blipsCreated = true;
        }

        Ped player = PLAYER::PLAYER_PED_ID();
        Vector3 pPos = ENTITY::GET_ENTITY_COORDS(player, true);

        GRAPHICS::DRAW_MARKER(1, dealerPos.x, dealerPos.y, dealerPos.z - 1.0f, 0,0,0, 0,0,0, 2.5f,2.5f,1.0f, 0,255,0,120, false,true,2,false,nullptr,nullptr,false);
        GRAPHICS::DRAW_MARKER(1, gasPos.x, gasPos.y, gasPos.z - 1.0f, 0,0,0, 0,0,0, 3.5f,3.5f,1.0f, 255,0,0,120, false,true,2,false,nullptr,nullptr,false);
        GRAPHICS::DRAW_MARKER(1, washPos.x, washPos.y, washPos.z - 1.0f, 0,0,0, 0,0,0, 3.5f,3.5f,1.0f, 0,150,255,120, false,true,2,false,nullptr,nullptr,false);
        GRAPHICS::DRAW_MARKER(1, customPos.x, customPos.y, customPos.z - 1.0f, 0,0,0, 0,0,0, 3.5f,3.5f,1.0f, 255,255,0,120, false,true,2,false,nullptr,nullptr,false);

        float distDealer = GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(pPos.x, pPos.y, pPos.z, dealerPos.x, dealerPos.y, dealerPos.z, true);
        if (distDealer < 2.5f && !inDealerMenu) {
            ShowHelp("Dagmai ~INPUT_CONTEXT~ dagra bo krdnaway Peshangay Sayara");
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 51)) {
                inDealerMenu = true;
                SpawnPreviewCar(shopCars[selectedCar].model);
            }
        }

        if (inDealerMenu) {
            char buf[200];
            sprintf(buf, "~g~[PESHANGA]~w~ %s | Nrx: ~g~$%d~w~\n~INPUT_FRONTEND_RIGHT~ Gorin | ~INPUT_CONTEXT~ Krin | ~INPUT_FRONTEND_CANCEL~ Daxstn", shopCars[selectedCar].name, shopCars[selectedCar].price);
            ShowHelp(buf);

            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 175)) {
                selectedCar = (selectedCar + 1) % 5;
                SpawnPreviewCar(shopCars[selectedCar].model);
            }
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 174)) {
                selectedCar = (selectedCar + 4) % 5;
                SpawnPreviewCar(shopCars[selectedCar].model);
            }
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 51)) {
                int money = GetPlayerMoney();
                if (money >= shopCars[selectedCar].price) {
                    SetPlayerMoney(money - shopCars[selectedCar].price);
                    if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) VEHICLE::DELETE_VEHICLE(&previewVeh);
                    Hash m = GAMEPLAY::GET_HASH_KEY(shopCars[selectedCar].model);
                    STREAMING::REQUEST_MODEL(m);
                    while (!STREAMING::HAS_MODEL_LOADED(m)) WAIT(0);
                    Vehicle bought = VEHICLE::CREATE_VEHICLE(m, dealerPos.x + 4.0f, dealerPos.y, dealerPos.z, 0.0f, true, false);
                    PED::SET_PED_INTO_VEHICLE(player, bought, -1);
                    currentTrackedVeh = bought;
                    currentFuel = 100.0f;
                    inDealerMenu = false;
                    ShowNotify("~g~Piroza! Sayaraket kri.");
                } else {
                    ShowNotify("~r~Paray tawawt niye!");
                }
            }
            if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 177) || distDealer > 5.0f) {
                if (ENTITY::DOES_ENTITY_EXIST(previewVeh)) VEHICLE::DELETE_VEHICLE(&previewVeh);
                inDealerMenu = false;
            }
        }
        if (PED::IS_PED_IN_ANY_VEHICLE(player, false)) {
            Vehicle veh = PED::GET_VEHICLE_PED_IS_IN(player, false);
            if (veh != currentTrackedVeh) {
                currentTrackedVeh = veh;
                currentFuel = 90.0f;
            }

            float speedKmh = ENTITY::GET_ENTITY_SPEED(veh) * 3.6f;
            if (VEHICLE::GET_IS_VEHICLE_ENGINE_RUNNING(veh) && speedKmh > 2.0f) {
                currentFuel -= (speedKmh * 0.00018f);
                if (currentFuel < 0.0f) currentFuel = 0.0f;
            }

            if (currentFuel <= 0.1f) {
                VEHICLE::SET_VEHICLE_ENGINE_ON(veh, false, true, true);
                ShowSubtitle("~r~[!] Banzini sayaraka xlas bwa! Bcho bo Banzinxana.", 100);
            } else {
                float engHealth = VEHICLE::GET_VEHICLE_ENGINE_HEALTH(veh);
                char* engWarn = "";
                if (engHealth < 650.0f) {
                    engWarn = "  |  ~r~[!] CHECK ENGINE";
                    if (engHealth < 350.0f && (GAMEPLAY::GET_RANDOM_INT_IN_RANGE(0, 100) < 3)) {
                        VEHICLE::SET_VEHICLE_ENGINE_ON(veh, false, true, true);
                    }
                }
                char hud[160];
                sprintf(hud, "~w~Xirayi: ~b~%d KM/H  ~w~|  Banzin: %s%d%%%s", (int)speedKmh, (currentFuel > 25.0f ? "~g~" : "~r~"), (int)currentFuel, engWarn);
                ShowSubtitle(hud, 50);
            }

            if (GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(pPos.x, pPos.y, pPos.z, gasPos.x, gasPos.y, gasPos.z, true) < 4.5f) {
                ShowHelp("Dagmai ~INPUT_CONTEXT~ dagra bo prkrdnaway Banzin ($100)");
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 51) && GetPlayerMoney() >= 100) {
                    SetPlayerMoney(GetPlayerMoney() - 100);
                    currentFuel = 100.0f;
                    VEHICLE::SET_VEHICLE_ENGINE_ON(veh, true, true, false);
                    ShowNotify("~g~Banzin pr krayawa (100%)!");
                }
            }

            if (GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(pPos.x, pPos.y, pPos.z, washPos.x, washPos.y, washPos.z, true) < 4.5f) {
                ShowHelp("Dagmai ~INPUT_CONTEXT~ dagra bo shushtni sayara ($50)");
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 51) && GetPlayerMoney() >= 50) {
                    SetPlayerMoney(GetPlayerMoney() - 50);
                    VEHICLE::SET_VEHICLE_DIRT_LEVEL(veh, 0.0f);
                    ShowNotify("~b~Sayaraka ba tawawi shora!");
                }
            }

            if (GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(pPos.x, pPos.y, pPos.z, customPos.x, customPos.y, customPos.z, true) < 4.5f) {
                ShowHelp("~y~[FITAR & CUSTOM]~w~\n~INPUT_CONTEXT~ Repair ($500) | ~INPUT_VEH_HEADLIGHT~ Turbo + Rang ($2000)");
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 51) && GetPlayerMoney() >= 500) {
                    SetPlayerMoney(GetPlayerMoney() - 500);
                    VEHICLE::SET_VEHICLE_FIXED(veh);
                    VEHICLE::SET_VEHICLE_ENGINE_HEALTH(veh, 1000.0f);
                    ShowNotify("~g~Sayaraka ba tawawi chak krayawa!");
                }
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 74) && GetPlayerMoney() >= 2000) {
                    SetPlayerMoney(GetPlayerMoney() - 2000);
                    VEHICLE::SET_VEHICLE_MOD_KIT(veh, 0);
                    VEHICLE::TOGGLE_VEHICLE_MOD(veh, 18, true);
                    VEHICLE::SET_VEHICLE_COLOURS(veh, GAMEPLAY::GET_RANDOM_INT_IN_RANGE(0, 150), 0);
                    ShowNotify("~g~Turbo w Rangi nwe bo sayaraka danra!");
                }
            }

            if (!VEHICLE::IS_VEHICLE_SEAT_FREE(veh, 0) && VEHICLE::GET_PED_IN_VEHICLE_SEAT(veh, -1) == player) {
                if (!inSellMenu && !offerSent) {
                    ShowHelp("Dagmai ~INPUT_VEH_HEADLIGHT~ dagra bo froshtni sayara ba Sakn");
                    if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 74)) inSellMenu = true;
                }
            }

            if (inSellMenu) {
                char sellBuf[200];
                sprintf(sellBuf, "~y~[FROSHTN]~w~ Nrx: ~g~$%d~w~ (Min: $%d | Max: $%d)\n~INPUT_FRONTEND_RIGHT~ +$5k | ~INPUT_FRONTEND_LEFT~ -$5k | ~INPUT_CONTEXT~ Nardn", sellPrice, minSellPrice, maxSellPrice);
                ShowHelp(sellBuf);

                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 175) && sellPrice + 5000 <= maxSellPrice) sellPrice += 5000;
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 174) && sellPrice - 5000 >= minSellPrice) sellPrice -= 5000;
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 51)) {
                    inSellMenu = false;
                    offerSent = true;
                    offerTimer = 300;
                    ShowNotify("~y~[OFFER]~w~ Dawakari nirdra bo Sakn!");
                }
                if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 177)) inSellMenu = false;
            }

            if (offerSent) {
                if (VEHICLE::IS_VEHICLE_SEAT_FREE(veh, 0)) {
                    offerSent = false;
                    ShowNotify("~r~Sakn la sayaraka dabazi.");
                } else {
                    char accBuf[200];
                    sprintf(accBuf, "~y~[SAKN / KRIYAR]~w~ Dagmai ~INPUT_CONTEXT~ dagra bo ~g~[ACCEPT]~w~ krdni sayara ba $%d", sellPrice);
                    ShowHelp(accBuf);

                    if (CONTROLS::IS_CONTROL_JUST_PRESSED(0, 51)) {
                        offerSent = false;
                        SetPlayerMoney(GetPlayerMoney() + sellPrice);
                        Ped passenger = VEHICLE::GET_PED_IN_VEHICLE_SEAT(veh, 0);
                        AI::TASK_LEAVE_VEHICLE(player, veh, 0);
                        if (ENTITY::DOES_ENTITY_EXIST(passenger)) PED::SET_PED_INTO_VEHICLE(passenger, veh, -1);
                        ShowNotify("~g~[ACCEPTED] Sayaraka ba sarkawtuyi frosra!");
                    }
                    offerTimer--;
                    if (offerTimer <= 0) {
                        offerSent = false;
                        ShowNotify("~r~Kati Accept tawaw bw.");
                    }
                }
            }
        } else {
            inSellMenu = false;
            offerSent = false;
        }

        WAIT(0);
    }
}

void ScriptMain() {
    srand(GetTickCount());
    main();
}
