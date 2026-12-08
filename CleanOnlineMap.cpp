#include <windows.h>

// ناساندنی فەنکشنە بنەڕەتییەکانی ScriptHookV بەبێ پێویستبوون بە هیچ فایلێکی دەرەکی
typedef void(*PresentCallback)(void*);
extern "C" __declspec(dllimport) void scriptRegister(HMODULE module, void(*LP_SCRIPT_MAIN)());
extern "C" __declspec(dllimport) void scriptUnregister(HMODULE module);
extern "C" __declspec(dllimport) void scriptWait(DWORD time);
extern "C" __declspec(dllimport) void nativeInit(UINT64 hash);
extern "C" __declspec(dllimport) void nativePush64(UINT64 val);
extern "C" __declspec(dllimport) PUINT64 nativeCall();

// کۆدی فەنکشنەکانی نەخشەی GTA V (Native Hashes)
const UINT64 HASH_GET_FIRST_BLIP_INFO_ID = 0x1BEDE233E6CD2A1F;
const UINT64 HASH_GET_NEXT_BLIP_INFO_ID  = 0x14F96AA50D6FBEA7;
const UINT64 HASH_DOES_BLIP_EXIST        = 0xA6DB27D19ECBB7DA;
const UINT64 HASH_SET_BLIP_DISPLAY       = 0x9029B2F3DA924928;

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

void ScriptMain()
{
    while (true)
    {
        // سڕینەوەی هەموو نیشانەی میشن و چالاکییەکان لەسەر نەخشە
        for (int sprite = 1; sprite <= 850; sprite++)
        {
            // نەسڕینەوەی نیشانەی یاریزان، ماڵ، گەراج، پۆلیس و فرۆشگاکان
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
        scriptWait(500);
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
