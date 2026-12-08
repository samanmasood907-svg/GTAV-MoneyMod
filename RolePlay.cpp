#include "script.h"
#include "keyboard.h"
#include <string>
#include <vector>

// Neshanadani nusin la sar shasha (UI)
void DrawMenuText(std::string text, float x, float y, bool selected) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_SCALE(0.45f, 0.45f);
    if (selected) {
        UI::SET_TEXT_COLOUR(255, 215, 0, 255); // Rangi Zard bo halbzhardn
    } else {
        UI::SET_TEXT_COLOUR(255, 255, 255, 255); // Rangi Spi
    }
    UI::SET_TEXT_OUTLINE();
    UI::_SET_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text.c_str());
    UI::_DRAW_TEXT(x, y);
}

// Rasmi chwar ghoshey pashema (Background)
void DrawMenuRect(float x, float y, float width, float height) {
    GRAPHICS::DRAW_RECT(x, y, width, height, 0, 0, 0, 190);
}

// Gorini Model u Jlw Barg u Chak
void SetCharacterRole(std::string modelName, std::vector<Hash> weapons, bool isSuit = false) {
    Hash model = GAMEPLAY::GET_HASH_KEY((char*)modelName.c_str());
    if (STREAMING::IS_MODEL_IN_CDIMAGE(model) && STREAMING::IS_MODEL_VALID(model)) {
        STREAMING::REQUEST_MODEL(model);
        while (!STREAMING::HAS_MODEL_LOADED(model)) WAIT(0);

        PLAYER::SET_PLAYER_MODEL(PLAYER::PLAYER_ID(), model);
        Ped playerPed = PLAYER::PLAYER_PED_ID();

        // Jlw bargi shik (Qat u Jakat bo Gang)
        if (isSuit) {
            PED::SET_PED_COMPONENT_VARIATION(playerPed, 3, 1, 0, 0);  // Dast
            PED::SET_PED_COMPONENT_VARIATION(playerPed, 4, 10, 0, 0); // Pantol
            PED::SET_PED_COMPONENT_VARIATION(playerPed, 6, 10, 0, 0); // Pelaw
            PED::SET_PED_COMPONENT_VARIATION(playerPed, 11, 10, 0, 0);// Jakat u Qat
        } else {
            PED::SET_PED_DEFAULT_COMPONENT_VARIATION(playerPed);
        }

        // Pakkrdnaway chaki kon u pedani chaki nwe
        WEAPON::REMOVE_ALL_PED_WEAPONS(playerPed, true);
        for (Hash weapon : weapons) {
            WEAPON::GIVE_DELAYED_WEAPON_TO_PED(playerPed, weapon, 500, false);
        }

        STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
    }
}

void main() {
    bool menuOpen = true; // Har ka yari dasti pekrd yaksar listaka dakretawa
    int currentMenu = 0;  // 0 = Main, 1 = Police, 2 = Gang
    int selectedIndex = 0;

    std::vector<std::string> mainMenu = { "1. Police", "2. Gang", "3. Civil" };
    std::vector<std::string> policeMenu = { "Barewbari Police (Chief)", "Jegri Police (Deputy)", "Afsari Police (Officer)" };
    std::vector<std::string> gangMenu = { "Saroki Gang (Boss)", "Jegri Sarok (Underboss)", "Bodyguard" };

    while (true) {
        // Krdnawa yan daxstni list ba dugmey F4
        if (IsKeyJustUp(VK_F4)) {
            menuOpen = !menuOpen;
            currentMenu = 0;
            selectedIndex = 0;
        }

        if (menuOpen) {
            // Ragrtni kontrolakani yari bo away ba A u X karaktraka najwlet katik listaka krawaia
            CONTROLS::DISABLE_CONTROL_ACTION(0, 201, true); // Select
            CONTROLS::DISABLE_CONTROL_ACTION(0, 202, true); // Cancel

            std::vector<std::string> activeList;
            std::string title = "";

            if (currentMenu == 0) {
                activeList = mainMenu;
                title = "=== HALBZHARDNI ROLE ===";
            } else if (currentMenu == 1) {
                activeList = policeMenu;
                title = "=== BASHI POLICE ===";
            } else if (currentMenu == 2) {
                activeList = gangMenu;
                title = "=== BASHI GANG ===";
            }

            // Keshaani pashema w nusinakan
            DrawMenuRect(0.18f, 0.25f, 0.28f, 0.32f);
            DrawMenuText(title, 0.06f, 0.11f, true);

            for (size_t i = 0; i < activeList.size(); i++) {
                std::string prefix = (i == selectedIndex) ? "-> " : "   ";
                DrawMenuText(prefix + activeList[i], 0.06f, 0.17f + (i * 0.045f), (i == selectedIndex));
            }

            // Neshanadani rênmayi dugmakan la xwaraway listaka
            DrawMenuText("[Up/Down] Jwlan | [A] Halbzhardn | [X] Garanawa", 0.06f, 0.36f, false);

            // Kontrolkrdni list ba Tirakani Sarawa w Xwarawa (Up / Down) yan D-Pad
            if (IsKeyJustUp(VK_DOWN) || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 187)) {
                selectedIndex = (selectedIndex + 1) % activeList.size();
            }
            if (IsKeyJustUp(VK_UP) || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 188)) {
                selectedIndex = (selectedIndex - 1 + activeList.size()) % activeList.size();
            }

            // Dugmey X bo Garanawa (Back) yan B/Circle la sar Controller
            if (IsKeyJustUp(0x58) || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 202)) { // 0x58 = Dugmey X
                if (currentMenu != 0) {
                    currentMenu = 0;
                    selectedIndex = 0;
                } else {
                    menuOpen = false; // Daxstni list agar la listi sarakida bit
                }
            }

            // Dugmey A bo Halbzhardn (Select) yan A/Cross la sar Controller
            if (IsKeyJustUp(0x41) || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(2, 201)) { // 0x41 = Dugmey A
                if (currentMenu == 0) {
                    if (selectedIndex == 0) { currentMenu = 1; selectedIndex = 0; }      // Police
                    else if (selectedIndex == 1) { currentMenu = 2; selectedIndex = 0; } // Gang
                    else if (selectedIndex == 2) { // Civil
                        SetCharacterRole("a_m_y_business_02", {}, false);
                        menuOpen = false;
                    }
                }
                else if (currentMenu == 1) { // Halbzhardnakani Police
                    if (selectedIndex == 0) { // Barewbari Police
                        SetCharacterRole("s_m_y_cop_01", { 0x1B06D571, 0x83BF0278, 0x678B81B1 });
                        menuOpen = false;
                    } else if (selectedIndex == 1) { // Jegri Police
                        SetCharacterRole("s_m_y_hwaycop_01", { 0x1B06D571, 0x2BE6766B, 0x678B81B1 });
                        menuOpen = false;
                    } else if (selectedIndex == 2) { // Afsari Police
                        SetCharacterRole("s_m_y_sheriff_01", { 0x1B06D571, 0x678B81B1 });
                        menuOpen = false;
                    }
                }
                else if (currentMenu == 2) { // Halbzhardnakani Gang
                    if (selectedIndex == 0) { // Saroki Gang
                        SetCharacterRole("ig_bankman", { 0x99AEEB3B, 0xBFEFFF6D, 0x05FC3C11 }, true);
                        menuOpen = false;
                    } else if (selectedIndex == 1) { // Jegri Sarok
                        SetCharacterRole("g_m_m_armboss_01", { 0x1B06D571, 0x13532244 }, true);
                        menuOpen = false;
                    } else if (selectedIndex == 2) { // Bodyguard
                        SetCharacterRole("s_m_m_highsec_01", { 0x1B06D571, 0x1D073A89 }, true);
                        menuOpen = false;
                    }
                }
            }
        }
        WAIT(0);
    }
}

void ScriptMain() {
    srand(GetTickCount());
    main();
}
