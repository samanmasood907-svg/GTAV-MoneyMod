#include "inc\main.h"
#include "inc\natives.h"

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

            int blip = HUD::GET_FIRST_BLIP_INFO_ID(sprite);
            while (HUD::DOES_BLIP_EXIST(blip))
            {
                int currentBlip = blip;
                blip = HUD::GET_NEXT_BLIP_INFO_ID(sprite);
                HUD::SET_BLIP_DISPLAY(currentBlip, 0);
            }
        }
        WAIT(500);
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
