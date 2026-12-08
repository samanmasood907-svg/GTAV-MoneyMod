#include <windows.h>

// ناساندنی فەنکشنە بنەڕەتییەکانی ScriptHookV
extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(DWORD time);
extern "C" __declspec(dllimport) void nativeInit(UINT64 hash);
extern "C" __declspec(dllimport) void nativePush64(UINT64 val);
extern "C" __declspec(dllimport) PUINT64 nativeCall();

// گۆڕینی ژمارەی دەشەری (float) بۆ جۆری گونجاو لەگەڵ ScriptHookV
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

// کۆدی فەنکشنەکانی GTA V (Native Hashes)
const UINT64 HASH_GET_FIRST_BLIP_INFO_ID           = 0x1BEDE233E6CD2A1F;
const UINT64 HASH_GET_NEXT_BLIP_INFO_ID            = 0x14F96AA50D6FBEA7;
const UINT64 HASH_DOES_BLIP_EXIST                  = 0xA6DB27D19ECBB7DA;
const UINT64 HASH_SET_BLIP_DISPLAY                 = 0x9029B2F3DA924928;
const UINT64 HASH_PLAYER_PED_ID                    = 0xD80958FC74E988A6;
const UINT64 HASH_GET_ENTITY_COORDS                = 0x3FEF770D40960D5A;
const UINT64 HASH_SET_ENTITY_COORDS                = 0x06843DA7060A026B;
const UINT64 HASH_SET_ENTITY_HEADING               = 0x8E2530AA8ADA980E;
const UINT64 HASH_GET_DISTANCE_BETWEEN_COORDS      = 0xF1B760881820C952;
const UINT64 HASH_DRAW_MARKER                      = 0x28477EC23D892089;
const UINT64 HASH_SET_STATE_OF_CLOSEST_DOOR_OF_TYPE = 0xF82D8F1926A02C3D;

// فەنکشنەکانی نەخشە (Map Blips)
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

// فەنکشنەکانی یاریزان و دەرگا و بازنە (Player, Doors, Markers)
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

void SetEntityCoords(int entity, float x, float y, float z)
{
    nativeInit(HASH_SET_ENTITY_COORDS);
    nativePush64(entity);
    nativePush64(FloatToUInt64(x));
    nativePush64(FloatToUInt64(y));
    nativePush64(FloatToUInt64(z));
    nativePush64(0);
    nativePush64(0);
    nativePush64(0);
    nativePush64(1);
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
    nativePush64(FloatToUInt64(1.2f));
    nativePush64(FloatToUInt64(1.2f));
    nativePush64(FloatToUInt64(0.8f));
    nativePush64(255);
    nativePush64(0);
    nativePush64(0);
    nativePush64(180);
    nativePush64(0); nativePush64(0); nativePush64(2); nativePush64(0);
    nativePush64(0); nativePush64(0); nativePush64(0);
    nativeCall();
}

void UnlockDoor(int doorHash, float x, float y, float z)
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
}

void ScriptMain()
{
    int timer = 0;

    // لیستی هەموو دەرگاکانی ناوەوەی Mission Row و زیندانەکان
    int mrpdDoors[] = {
        631614199,   // دەرگای سەرەکی 1
        -131296141,  // دەرگای سەرەکی 2
        -1320876379, // دەرگای قاوشی زیندانەکان
        -1033001619, // دەرگای ژووری زیندانی 1
        -1156020871, // دەرگای ژووری زیندانی 2
        -1406685646, // دەرگای ژووری زیندانی 3
        749848321,   // دەرگای گەراج / دواوە
        185711165,   // دەرگای ڕاڕەو
        -2023754432, // دەرگای ژووری بەڕێوەبەر
        -1663022887, // دەرگای سەربان
        -1591004109, // دەرگای ژێرزەمین
        -543497392   // دەرگای لێکۆڵینەوە
    };

    while (true)
    {
        int player = PlayerPedId();
        float px, py, pz;
        GetEntityCoords(player, &px, &py, &pz);

        // ١. بەشی بنکەی پۆلیسی Mission Row (بازنە سوورەکان و کردنەوەی دەرگاکان)
        if (GetDistance(px, py, pz, 441.0f, -982.0f, 30.6f) < 100.0f)
        {
            // بازنە سوورەکەی دەرەوە (چوونە ژوورەوە)
            DrawRedMarker(434.7f, -981.9f, 29.7f);
            // بازنە سوورەکەی ناوەوە (هاتنە دەرەوە)
            DrawRedMarker(435.8f, -981.9f, 29.7f);

            // چوونە ناو بازنەکەی دەرەوە -> دەتباتە ژوورەوە
            if (GetDistance(px, py, pz, 434.7f, -981.9f, 30.6f) < 1.3f)
            {
                SetEntityCoords(player, 437.5f, -981.9f, 30.6f);
                SetEntityHeading(player, 270.0f);
            }

            // چوونە ناو بازنەکەی ناوەوە -> دەتهێنێتە دەرەوە
            if (GetDistance(px, py, pz, 435.8f, -981.9f, 30.6f) < 1.3f)
            {
                SetEntityCoords(player, 432.5f, -981.9f, 30.7f);
                SetEntityHeading(player, 90.0f);
            }

            // کردنەوەی هەموو دەرگاکانی ناوەوە و زیندانەکان
            for (int i = 0; i < 12; i++)
            {
                UnlockDoor(mrpdDoors[i], 441.0f, -982.0f, 30.6f);
            }
        }

        // ٢. بەشی پاککردنەوەی نەخشە لە میشنەکان (هەموو نیو چرکە جارێک)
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
