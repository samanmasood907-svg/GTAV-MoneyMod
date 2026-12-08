#include <windows.h>
#include <stdio.h>

extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(DWORD time);
extern "C" __declspec(dllimport) void nativeInit(UINT64 hash);
extern "C" __declspec(dllimport) void nativePush64(UINT64 val);
extern "C" __declspec(dllimport) PUINT64 nativeCall();

UINT64 FloatToUInt64(float val)
{
    UINT64 res = 0;
    *(float*)&res = val;
    return res;
}

float UInt64ToFloat(UINT64 val)
{
    return *(float*)&val;
}

const UINT64 HASH_GET_FIRST_BLIP_INFO_ID           = 0x1BEDE233E6CD2A1F;
const UINT64 HASH_GET_NEXT_BLIP_INFO_ID            = 0x14F96AA50D6FBEA7;
const UINT64 HASH_DOES_BLIP_EXIST                  = 0xA6DB27D19ECBB7DA;
const UINT64 HASH_SET_BLIP_DISPLAY                 = 0x9029B2F3DA924928;
const UINT64 HASH_PLAYER_PED_ID                    = 0xD80958FC74E988A6;
const UINT64 HASH_GET_ENTITY_COORDS                = 0x3FEF770D40960D5A;
const UINT64 HASH_SET_ENTITY_COORDS                = 0x06843DA7060A026B;
const UINT64 HASH_SET_ENTITY_HEADING               = 0x8E2530AA8ADA980E;
const UINT64 HASH_GET_ENTITY_HEADING               = 0xE83D4F9BA2A38914;
const UINT64 HASH_GET_DISTANCE_BETWEEN_COORDS      = 0xF1B760881820C952;
const UINT64 HASH_DRAW_MARKER                      = 0x28477EC23D892089;
const UINT64 HASH_SET_STATE_OF_CLOSEST_DOOR_OF_TYPE = 0xF82D8F1926A02C3D;
const UINT64 HASH_DOOR_SYSTEM_SET_DOOR_STATE       = 0x6BAB9442830C7F53;
const UINT64 HASH_ADD_DOOR_TO_SYSTEM               = 0x6F8838D03D1DC226;
const UINT64 HASH_GET_HASH_KEY                     = 0xD24D37CC275948CC;
const UINT64 HASH_REQUEST_IPL                      = 0x41B4893843BBDB74;
const UINT64 HASH_GET_INTERIOR_AT_COORDS           = 0xB0F7F8663821D9C3;
const UINT64 HASH_PIN_INTERIOR_IN_MEMORY           = 0x2CA429C029CCF247;
const UINT64 HASH_REFRESH_INTERIOR                 = 0x41F37C3427C75AE0;
const UINT64 HASH_ON_ENTER_SP                      = 0xD7C10C4A637992C9;
const UINT64 HASH_GIVE_WEAPON_TO_PED               = 0xBF0FD6E56C964FCB;
const UINT64 HASH_SET_PED_ARMOUR                   = 0xCEA04D83135264CC;
const UINT64 HASH_SET_ENTITY_HEALTH                = 0x6B76DC1F3AE6E6A3;
const UINT64 HASH_DRAW_RECT                        = 0x3A618A217E5154F0;
const UINT64 HASH_SET_TEXT_FONT                    = 0x66E0276CC5F6B9DA;
const UINT64 HASH_SET_TEXT_SCALE                   = 0x07C837F9A01C34C9;
const UINT64 HASH_SET_TEXT_COLOUR                  = 0xBE6B23FFA53FB442;
const UINT64 HASH_BEGIN_TEXT_COMMAND_DISPLAY_TEXT  = 0x25FBB336DF1804CB;
const UINT64 HASH_ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME = 0x6C188BE134E074AA;
const UINT64 HASH_END_TEXT_COMMAND_DISPLAY_TEXT    = 0xCD015E5BB0D96A57;
const UINT64 HASH_IS_CONTROL_JUST_PRESSED          = 0x580417101DDB492F;
const UINT64 HASH_DISABLE_CONTROL_ACTION           = 0xFE99B66D079CF6BC;
const UINT64 HASH_GET_CLOSEST_OBJECT_OF_TYPE       = 0xE143FA2249364369;
const UINT64 HASH_FREEZE_ENTITY_POSITION           = 0x428CA6DBD1094446;
const UINT64 HASH_TASK_START_SCENARIO_AT_POSITION  = 0x142A02425FF02BD9;
const UINT64 HASH_CLEAR_PED_TASKS                  = 0xE1EF3C1216AFF2CD;

int GetHashKey(const char* str)
{
    nativeInit(HASH_GET_HASH_KEY);
    nativePush64((UINT64)str);
    return (int)*nativeCall();
}

void RequestIpl(const char* iplName)
{
    nativeInit(HASH_REQUEST_IPL);
    nativePush64((UINT64)iplName);
    nativeCall();
}
void LoadInteriorAtCoords(float x, float y, float z)
{
    nativeInit(HASH_GET_INTERIOR_AT_COORDS);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(FloatToUInt64(z));
    int interiorId = (int)*nativeCall();
    if (interiorId != 0)
    {
        nativeInit(HASH_PIN_INTERIOR_IN_MEMORY);
        nativePush64(interiorId);
        nativeCall();
        nativeInit(HASH_REFRESH_INTERIOR);
        nativePush64(interiorId);
        nativeCall();
    }
}

int GetFirstBlipInfoId(int blipSprite)
{
    nativeInit(HASH_GET_FIRST_BLIP_INFO_ID);
    nativePush64(blipSprite);
    return (int)*nativeCall();
}

int GetNextBlipInfoId(int blipSprite)
{
    nativeInit(HASH_GET_NEXT_BLIP_INFO_ID);
    nativePush64(blipSprite);
    return (int)*nativeCall();
}

bool DoesBlipExist(int blip)
{
    nativeInit(HASH_DOES_BLIP_EXIST);
    nativePush64(blip);
    return (*nativeCall()) != 0;
}

void SetBlipDisplay(int blip, int displayId)
{
    nativeInit(HASH_SET_BLIP_DISPLAY);
    nativePush64(blip);
    nativePush64(displayId);
    nativeCall();
}

int PlayerPedId()
{
    nativeInit(HASH_PLAYER_PED_ID);
    return (int)*nativeCall();
}

void GetEntityCoords(int entity, float* x, float* y, float* z)
{
    nativeInit(HASH_GET_ENTITY_COORDS);
    nativePush64(entity);
    nativePush64(1);
    PUINT64 res = nativeCall();
    *x = UInt64ToFloat(res[0]);
    *y = UInt64ToFloat(res[1]);
    *z = UInt64ToFloat(res[2]);
}

float GetEntityHeading(int entity)
{
    nativeInit(HASH_GET_ENTITY_HEADING);
    nativePush64(entity);
    return UInt64ToFloat(*nativeCall());
}

void SetEntityCoords(int entity, float x, float y, float z)
{
    nativeInit(HASH_SET_ENTITY_COORDS);
    nativePush64(entity);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(FloatToUInt64(z));
    nativePush64(0); nativePush64(0); nativePush64(0); nativePush64(1);
    nativeCall();
}

void SetEntityHeading(int entity, float heading)
{
    nativeInit(HASH_SET_ENTITY_HEADING);
    nativePush64(entity);
    nativePush64(FloatToUInt64(heading));
    nativeCall();
}
float GetDistance(float x1, float y1, float z1, float x2, float y2, float z2)
{
    nativeInit(HASH_GET_DISTANCE_BETWEEN_COORDS);
    nativePush64(FloatToUInt64(x1));
    nativePush64(FloatToUInt64(y1));
    nativePush64(FloatToUInt64(z1));
    nativePush64(FloatToUInt64(x2));
    nativePush64(FloatToUInt64(y2));
    nativePush64(FloatToUInt64(z2));
    nativePush64(1);
    return UInt64ToFloat(*nativeCall());
}

void DrawRedMarker(float x, float y, float z)
{
    nativeInit(HASH_DRAW_MARKER);
    nativePush64(1);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(FloatToUInt64(z));
    nativePush64(0); nativePush64(0); nativePush64(0);
    nativePush64(0); nativePush64(0); nativePush64(0);
    nativePush64(FloatToUInt64(1.1f));
    nativePush64(FloatToUInt64(1.1f));
    nativePush64(FloatToUInt64(0.8f));
    nativePush64(255); nativePush64(0); nativePush64(0); nativePush64(180);
    nativePush64(0); nativePush64(0); nativePush64(2); nativePush64(0);
    nativePush64(0); nativePush64(0); nativePush64(0);
    nativeCall();
}

void GiveWeapon(int ped, const char* weaponName, int ammo)
{
    nativeInit(HASH_GIVE_WEAPON_TO_PED);
    nativePush64(ped);
    nativePush64(GetHashKey(weaponName));
    nativePush64(ammo);
    nativePush64(0);
    nativePush64(1);
    nativeCall();
}

void DrawRect(float x, float y, float w, float h, int r, int g, int b, int a)
{
    nativeInit(HASH_DRAW_RECT);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(FloatToUInt64(w));
    nativePush64(FloatToUInt64(h));
    nativePush64(r); nativePush64(g); nativePush64(b); nativePush64(a);
    nativePush64(0);
    nativeCall();
}

void DrawText2D(const char* text, float x, float y, float scale, int r, int g, int b)
{
    nativeInit(HASH_SET_TEXT_FONT);
    nativePush64(0);
    nativeCall();
    nativeInit(HASH_SET_TEXT_SCALE);
    nativePush64(FloatToUInt64(scale));
    nativePush64(FloatToUInt64(scale));
    nativeCall();
    nativeInit(HASH_SET_TEXT_COLOUR);
    nativePush64(r); nativePush64(g); nativePush64(b); nativePush64(255);
    nativeCall();
    nativeInit(HASH_BEGIN_TEXT_COMMAND_DISPLAY_TEXT);
    nativePush64((UINT64)"STRING");
    nativeCall();
    nativeInit(HASH_ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME);
    nativePush64((UINT64)text);
    nativeCall();
    nativeInit(HASH_END_TEXT_COMMAND_DISPLAY_TEXT);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(0);
    nativeCall();
}

bool IsControlJustPressed(int control)
{
    nativeInit(HASH_IS_CONTROL_JUST_PRESSED);
    nativePush64(0);
    nativePush64(control);
    return (*nativeCall()) != 0;
}
void ForceUnlockDoor(int doorHash, float x, float y, float z)
{
    nativeInit(HASH_SET_STATE_OF_CLOSEST_DOOR_OF_TYPE);
    nativePush64(doorHash);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(FloatToUInt64(z));
    nativePush64(0);
    nativePush64(FloatToUInt64(0.0f));
    nativePush64(0);
    nativeCall();

    int sysHash = doorHash + (int)(x * 10) + (int)(y * 10);
    nativeInit(HASH_ADD_DOOR_TO_SYSTEM);
    nativePush64(sysHash);
    nativePush64(doorHash);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(FloatToUInt64(z));
    nativePush64(0); nativePush64(0); nativePush64(0);
    nativeCall();

    nativeInit(HASH_DOOR_SYSTEM_SET_DOOR_STATE);
    nativePush64(sysHash);
    nativePush64(0);
    nativePush64(0);
    nativePush64(1);
    nativeCall();

    nativeInit(HASH_GET_CLOSEST_OBJECT_OF_TYPE);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(FloatToUInt64(z));
    nativePush64(FloatToUInt64(2.5f));
    nativePush64(doorHash);
    nativePush64(0); nativePush64(0); nativePush64(1);
    int obj = (int)*nativeCall();
    if (obj != 0)
    {
        nativeInit(HASH_FREEZE_ENTITY_POSITION);
        nativePush64(obj);
        nativePush64(0);
        nativeCall();
    }
}

int FindNearestChair(float px, float py, float pz, float* outX, float* outY, float* outZ, float* outHeading)
{
    const char* chairModels[] = {
        "v_ilev_ph_bench", "v_corp_bk_chair3", "v_corp_offchair", "v_ilev_leath_chr",
        "prop_chair_01a", "prop_chair_01b", "prop_chair_02", "prop_chair_03",
        "prop_chair_04a", "prop_chair_04b", "prop_chair_05", "prop_chair_06",
        "prop_chair_07", "prop_chair_08", "prop_chair_09", "prop_chair_10",
        "prop_off_chair_01", "prop_off_chair_03", "prop_off_chair_04", "prop_off_chair_04b",
        "prop_off_chair_05", "v_club_officechair", "v_ret_gc_chair03", "hei_prop_heist_off_chair"
    };

    int count = sizeof(chairModels) / sizeof(chairModels[0]);
    for (int i = 0; i < count; i++)
    {
        int hash = GetHashKey(chairModels[i]);
        nativeInit(HASH_GET_CLOSEST_OBJECT_OF_TYPE);
        nativePush64(FloatToUInt64(px));
        nativePush64(FloatToUInt64(py));
        nativePush64(FloatToUInt64(pz));
        nativePush64(FloatToUInt64(1.4f));
        nativePush64(hash);
        nativePush64(0); nativePush64(0); nativePush64(1);
        int obj = (int)*nativeCall();

        if (obj != 0)
        {
            nativeInit(HASH_FREEZE_ENTITY_POSITION);
            nativePush64(obj);
            nativePush64(1);
            nativeCall();

            GetEntityCoords(obj, outX, outY, outZ);
            *outHeading = GetEntityHeading(obj);
            return obj;
        }
    }
    return 0;
}

struct DoorInfo {
    const char* modelName;
    float x, y, z;
};
void ScriptMain()
{
    int timer = 0;
    bool interiorLoaded = false;
    bool armoryMenuOpen = false;
    int selectedItem = 0;
    bool isSitting = false;
    int sitCooldown = 0;

    nativeInit(HASH_ON_ENTER_SP);
    nativeCall();
    RequestIpl("v_policehub");
    RequestIpl("rc12b_default");

    DoorInfo mrpdDoors[] = {
        {"v_ilev_ph_door01", 434.74f, -980.61f, 30.83f},
        {"v_ilev_ph_door002", 434.74f, -983.21f, 30.83f},
        {"v_ilev_ph_gendoor004", 449.69f, -986.46f, 30.68f},
        {"v_ilev_ph_gendoor002", 447.23f, -980.63f, 30.68f},
        {"v_ilev_ph_gendoor005", 443.97f, -989.03f, 30.68f},
        {"v_ilev_ph_gendoor005", 445.37f, -988.70f, 30.68f},
        {"v_ilev_ph_gendoor003", 452.62f, -982.84f, 30.68f},
        {"v_ilev_rc_door2", 450.10f, -985.73f, 30.83f},
        {"v_ilev_ph_cellgate", 461.80f, -994.40f, 25.06f},
        {"v_ilev_ph_cellgate", 461.80f, -997.65f, 25.06f},
        {"v_ilev_ph_cellgate", 461.80f, -1001.30f, 25.06f},
        {"v_ilev_ph_cellgate", 461.80f, -1004.50f, 25.06f},
        {"v_ilev_ph_gendoor006", 464.12f, -992.26f, 24.91f},
        {"v_ilev_ph_gendoor006", 463.47f, -1003.53f, 24.91f},
        {"v_ilev_ph_gendoor005", 453.08f, -983.18f, 30.68f},
        {"v_ilev_gtdoor", 464.36f, -984.67f, 43.83f}
    };

    int totalDoors = sizeof(mrpdDoors) / sizeof(mrpdDoors[0]);

    const char* armoryNames[] = {
        "1. Full Police Kit (Hamw Chakakan + Qalxan)",
        "2. Combat Pistol (Damanjay Police)",
        "3. Carbine Rifle (M4 Police)",
        "4. Pump Shotgun (Tapr)",
        "5. Stun Gun (Taser / Kahraba)",
        "6. Nightstick & Flashlight (Dar & Chra)",
        "7. Body Armor & Full Health (Qalxan + Xwen)"
    };
    int totalItems = 7;

    while (true)
    {
        int player = PlayerPedId();
        float px, py, pz;
        GetEntityCoords(player, &px, &py, &pz);

        if (sitCooldown > 0) sitCooldown--;

        if (!armoryMenuOpen)
        {
            if (!isSitting && sitCooldown == 0)
            {
                float cx, cy, cz, cheading;
                int chair = FindNearestChair(px, py, pz, &cx, &cy, &cz, &cheading);
                if (chair != 0)
                {
                    DrawRect(0.50f, 0.92f, 0.28f, 0.04f, 0, 0, 0, 160);
                    DrawText2D("Press [RB] to sit on chair", 0.39f, 0.905f, 0.38f, 255, 255, 255);

                    if (IsControlJustPressed(44))
                    {
                        float sitHeading = cheading + 180.0f;
                        if (sitHeading >= 360.0f) sitHeading -= 360.0f;

                        nativeInit(HASH_CLEAR_PED_TASKS);
                        nativePush64(player);
                        nativeCall();

                        nativeInit(HASH_TASK_START_SCENARIO_AT_POSITION);
                        nativePush64(player);
                        nativePush64((UINT64)"PROP_HUMAN_SEAT_CHAIR_MP_PLAYER");
                        nativePush64(FloatToUInt64(cx));
                        nativePush64(FloatToUInt64(cy));
                        nativePush64(FloatToUInt64(cz + 0.45f));
                        nativePush64(FloatToUInt64(sitHeading));
                        nativePush64(0); nativePush64(0); nativePush64(1);
                        nativeCall();
                        isSitting = true;
                        sitCooldown = 30;
                    }
                }
            }
            else if (isSitting)
            {
                DrawRect(0.50f, 0.92f, 0.30f, 0.04f, 0, 0, 0, 160);
                DrawText2D("Press [Jump] to stand up", 0.39f, 0.905f, 0.38f, 255, 220, 50);

                if (IsControlJustPressed(22))
                {
                    nativeInit(HASH_CLEAR_PED_TASKS);
                    nativePush64(player);
                    nativeCall();
                    isSitting = false;
                    sitCooldown = 40;
                }
            }
        }
        if (GetDistance(px, py, pz, 450.0f, -990.0f, 28.0f) < 100.0f)
        {
            if (!interiorLoaded)
            {
                RequestIpl("v_policehub");
                LoadInteriorAtCoords(445.0f, -985.0f, 30.6f);
                LoadInteriorAtCoords(460.0f, -995.0f, 24.9f);
                LoadInteriorAtCoords(450.0f, -985.0f, 35.0f);
                interiorLoaded = true;
            }

            DrawRedMarker(434.7f, -981.9f, 29.7f);
            DrawRedMarker(435.8f, -981.9f, 29.7f);

            if (GetDistance(px, py, pz, 434.7f, -981.9f, 30.6f) < 1.3f)
            {
                SetEntityCoords(player, 437.5f, -981.9f, 30.6f);
                SetEntityHeading(player, 270.0f);
            }

            if (GetDistance(px, py, pz, 435.8f, -981.9f, 30.6f) < 1.3f)
            {
                SetEntityCoords(player, 432.5f, -981.9f, 30.7f);
                SetEntityHeading(player, 90.0f);
            }

            DrawRedMarker(453.5f, -984.8f, 29.7f);
            if (GetDistance(px, py, pz, 453.5f, -984.8f, 30.6f) < 1.2f)
            {
                LoadInteriorAtCoords(460.0f, -995.0f, 24.9f);
                SetEntityCoords(player, 463.8f, -993.0f, 24.9f);
                SetEntityHeading(player, 180.0f);
            }

            DrawRedMarker(463.8f, -991.2f, 23.9f);
            if (GetDistance(px, py, pz, 463.8f, -991.2f, 24.9f) < 1.2f)
            {
                SetEntityCoords(player, 451.5f, -984.8f, 30.6f);
                SetEntityHeading(player, 90.0f);
            }

            for (int i = 0; i < totalDoors; i++)
            {
                int hash = GetHashKey(mrpdDoors[i].modelName);
                ForceUnlockDoor(hash, mrpdDoors[i].x, mrpdDoors[i].y, mrpdDoors[i].z);
            }

            float armoryX = 452.2f, armoryY = -980.1f, armoryZ = 29.7f;
            DrawRedMarker(armoryX, armoryY, armoryZ);

            if (GetDistance(px, py, pz, armoryX, armoryY, 30.6f) < 1.3f)
                armoryMenuOpen = true;
            else
                armoryMenuOpen = false;

            if (armoryMenuOpen)
            {
                nativeInit(HASH_DISABLE_CONTROL_ACTION); nativePush64(0); nativePush64(37); nativePush64(1); nativeCall();
                nativeInit(HASH_DISABLE_CONTROL_ACTION); nativePush64(0); nativePush64(44); nativePush64(1); nativeCall();

                DrawRect(0.22f, 0.35f, 0.36f, 0.42f, 15, 20, 35, 220);
                DrawRect(0.22f, 0.16f, 0.36f, 0.05f, 200, 20, 20, 255);
                DrawText2D("LSPD ARMORY - CHAKXANAY POLICE", 0.05f, 0.145f, 0.42f, 255, 255, 255);
                DrawText2D("Previous/Next: Halbzhardn | RB: Wargirtn", 0.05f, 0.52f, 0.32f, 200, 200, 200);

                for (int i = 0; i < totalItems; i++)
                {
                    float itemY = 0.20f + (i * 0.042f);
                    if (i == selectedItem)
                    {
                        DrawRect(0.22f, itemY + 0.015f, 0.35f, 0.038f, 255, 255, 255, 230);
                        DrawText2D(armoryNames[i], 0.05f, itemY, 0.36f, 0, 0, 0);
                    }
                    else
                    {
                        DrawText2D(armoryNames[i], 0.05f, itemY, 0.36f, 255, 255, 255);
                    }
                }

                if (IsControlJustPressed(187) || IsControlJustPressed(33) || IsControlJustPressed(175))
                {
                    selectedItem++;
                    if (selectedItem >= totalItems) selectedItem = 0;
                }

                if (IsControlJustPressed(188) || IsControlJustPressed(32) || IsControlJustPressed(174))
                {
                    selectedItem--;
                    if (selectedItem < 0) selectedItem = totalItems - 1;
                }

                if (IsControlJustPressed(44) || IsControlJustPressed(22))
                {
                    if (selectedItem == 0)
                    {
                        GiveWeapon(player, "WEAPON_COMBATPISTOL", 250);
                        GiveWeapon(player, "WEAPON_CARBINERIFLE", 500);
                        GiveWeapon(player, "WEAPON_PUMPSHOTGUN", 100);
                        GiveWeapon(player, "WEAPON_STUNGUN", 100);
                        GiveWeapon(player, "WEAPON_NIGHTSTICK", 1);
                        GiveWeapon(player, "WEAPON_FLASHLIGHT", 1);
                        nativeInit(HASH_SET_PED_ARMOUR); nativePush64(player); nativePush64(100); nativeCall();
                        nativeInit(HASH_SET_ENTITY_HEALTH); nativePush64(player); nativePush64(200); nativeCall();
                    }
                    else if (selectedItem == 1) GiveWeapon(player, "WEAPON_COMBATPISTOL", 250);
                    else if (selectedItem == 2) GiveWeapon(player, "WEAPON_CARBINERIFLE", 500);
                    else if (selectedItem == 3) GiveWeapon(player, "WEAPON_PUMPSHOTGUN", 100);
                    else if (selectedItem == 4) GiveWeapon(player, "WEAPON_STUNGUN", 100);
                    else if (selectedItem == 5)
                    {
                        GiveWeapon(player, "WEAPON_NIGHTSTICK", 1);
                        GiveWeapon(player, "WEAPON_FLASHLIGHT", 1);
                    }
                    else if (selectedItem == 6)
                    {
                        nativeInit(HASH_SET_PED_ARMOUR); nativePush64(player); nativePush64(100); nativeCall();
                        nativeInit(HASH_SET_ENTITY_HEALTH); nativePush64(player); nativePush64(200); nativeCall();
                    }
                }
            }
        }
        else
        {
            interiorLoaded = false;
        }

        timer++;
        if (timer >= 30)
        {
            timer = 0;
            for (int sprite = 1; sprite <= 850; sprite++)
            {
                if (sprite == 1 || sprite == 6 || sprite == 40 || sprite == 50 ||
                    sprite == 52 || sprite == 60 || sprite == 71 || sprite == 73 ||
                    sprite == 110 || sprite == 198 || sprite == 225 || sprite == 357)
                {
                    continue;
                }

                int blip = GetFirstBlipInfoId(sprite);
                while (DoesBlipExist(blip))
                {
                    int currentBlip = blip;
                    blip = GetNextBlipInfoId(sprite);
                    SetBlipDisplay(currentBlip, 0);
                }
            }
        }

        scriptWait(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved)
{
    switch (reason)
    {
    case DLL_PROCESS_ATTACH:
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        scriptUnregister(hInstance);
        break;
    }
    return TRUE;
}
