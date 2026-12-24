
#include <iostream>
#include <string>
#include <sstream>

#include "../include/CharacterRegistry.h"
#include "../include/ActiveParty.h"
#include "../include/CampRoster.h"

using namespace std;

// ==========================================
// INPUT HELPER
// ==========================================

bool readInt(const string& prompt, int& value) {

    string input;

    while (true) {

        cout << prompt;

        if (!getline(cin, input)) {
            return false;
        }

        stringstream ss(input);
        char extra;

        if (ss >> value && !(ss >> extra)) {
            return true;
        }

        cout << "Invalid input. Please enter a number.\n";
    }
}

void pauseScreen() {

    cout << "\nPress Enter to continue...";

    string input;
    getline(cin, input);
}

// ==========================================
// MODULE 1: CHARACTER REGISTRY
// ==========================================

void characterRegistryMenu() {

    int choice;

    while (true) {

        cout << "\n";
        cout << "========================================\n";
        cout << "         CHARACTER REGISTRY\n";
        cout << "========================================\n";
        cout << "1. View All Characters\n";
        cout << "2. Search Character by ID\n";
        cout << "3. Search Character by Name\n";
        cout << "0. Back to Main Menu\n";
        cout << "========================================\n";

        if (!readInt("Choice: ", choice)) {
            return;
        }

        switch (choice) {

            case 1:

                displayAllCharacters();
                pauseScreen();
                break;

            case 2: {

                int id;

                if (!readInt("Enter Character ID: ", id)) {
                    return;
                }

                Character* result = findCharacterByID(id);

                if (result != nullptr) {

                    cout << "\nCharacter Found!\n";
                    cout << "ID    : " << result->characterID << '\n';
                    cout << "Name  : " << result->characterName << '\n';
                    cout << "Class : " << result->characterClass << '\n';

                } else {

                    cout << "\nCharacter not found.\n";
                }

                pauseScreen();
                break;
            }

            case 3: {

                string name;

                cout << "Enter Character Name: ";

                if (!getline(cin, name)) {
                    return;
                }

                Character* result = findCharacterByName(name);

                if (result != nullptr) {

                    cout << "\nCharacter Found!\n";
                    cout << "ID    : " << result->characterID << '\n';
                    cout << "Name  : " << result->characterName << '\n';
                    cout << "Class : " << result->characterClass << '\n';

                } else {

                    cout << "\nCharacter not found.\n";
                }

                pauseScreen();
                break;
            }

            case 0:
                return;

            default:

                cout << "Invalid menu choice.\n";
                pauseScreen();
        }
    }
}

// ==========================================
// MODULE 2: ACTIVE PARTY MANAGEMENT
// ==========================================

void activePartyMenu(ActiveParty& party) {

    int choice;

    while (true) {

        cout << "\n";
        cout << "========================================\n";
        cout << "        ACTIVE PARTY MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. View Active Party\n";
        cout << "2. View Party in Reverse\n";
        cout << "3. Search Party Member\n";
        cout << "4. Add Party Member\n";
        cout << "5. Remove Party Member\n";
        cout << "6. Reorder Party\n";
        cout << "7. Validate Active Party\n";
        cout << "0. Back to Main Menu\n";
        cout << "========================================\n";

        if (!readInt("Choice: ", choice)) {
            return;
        }

        switch (choice) {

            case 1:

                displayActiveParty(party);
                pauseScreen();
                break;

            case 2:

                displayPartyReverse(party);
                pauseScreen();
                break;

            case 3: {

                int id;

                if (!readInt("Enter Character ID: ", id)) {
                    return;
                }

                Character* result = searchPartyMember(party, id);

                if (result != nullptr) {

                    cout << "\nCharacter Found in Active Party!\n";
                    cout << "Name  : " << result->characterName << '\n';
                    cout << "Class : " << result->characterClass << '\n';

                } else {

                    cout << "\nCharacter is not in Active Party.\n";
                }

                pauseScreen();
                break;
            }

            case 4: {

                int id;

                if (!readInt("Enter Character ID: ", id)) {
                    return;
                }

                Character* character = findCharacterByID(id);

                if (character == nullptr) {

                    cout << "Character does not exist.\n";

                } else if (searchPartyMember(party, id) != nullptr) {

                    cout << "Character is already in Active Party.\n";

                } else if (character->isPlayer) {

                    cout << "Tav is already a permanent party member.\n";

                } else if (party.count >= MAX_PARTY_SIZE) {

                    cout << "Party is full. Maximum capacity is 4.\n";

                } else if (insertPartyMember(party, character)) {

                    cout << character->characterName
                         << " successfully added to Active Party.\n";

                } else {

                    cout << "Failed to add character.\n";
                }

                pauseScreen();
                break;
            }

            case 5: {

                int id;

                if (!readInt("Enter Character ID: ", id)) {
                    return;
                }

                if (deletePartyMember(party, id)) {

                    cout << "Character successfully removed from Active Party.\n";

                } else {

                    cout << "Failed to remove character.\n";
                    cout << "Check Character ID or party restrictions.\n";
                }

                pauseScreen();
                break;
            }

            case 6: {

                int id;
                int position;

                if (!readInt("Enter Character ID: ", id)) {
                    return;
                }

                if (!readInt("Enter New Position: ", position)) {
                    return;
                }

                if (reorderParty(party, id, position)) {

                    cout << "Party position successfully updated.\n";

                } else {

                    cout << "Failed to reorder party.\n";
                }

                pauseScreen();
                break;
            }

            case 7:

                if (validateActiveParty(party)) {
                    cout << "Active Party validation successful.\n";
                } else {
                    cout << "Active Party validation failed.\n";
                }

                pauseScreen();
                break;

            case 0:
                return;

            default:

                cout << "Invalid menu choice.\n";
                pauseScreen();
        }
    }
}

// ==========================================
// MODULE 3: CAMP ROSTER MANAGEMENT
// ==========================================

void campRosterMenu(CampRoster& camp) {

    int choice;

    while (true) {

        cout << "\n";
        cout << "========================================\n";
        cout << "          CAMP ROSTER MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. View Camp Roster\n";
        cout << "2. Search Companion by ID\n";
        cout << "3. Search Companion by Name\n";
        cout << "4. Add Companion to Camp\n";
        cout << "5. Remove Companion from Camp\n";
        cout << "6. Validate Camp Roster\n";
        cout << "0. Back to Main Menu\n";
        cout << "========================================\n";

        if (!readInt("Choice: ", choice)) {
            return;
        }

        switch (choice) {

            // VIEW CAMP ROSTER
            case 1:

                displayCampRoster(camp);
                pauseScreen();
                break;

            // SEARCH BY ID
            case 2: {

                int id;

                if (!readInt("Enter Character ID: ", id)) {
                    return;
                }

                Character* result = searchCampCompanion(camp, id);

                if (result != nullptr) {

                    cout << "\nCompanion Found!\n";
                    cout << "ID    : " << result->characterID << '\n';
                    cout << "Name  : " << result->characterName << '\n';
                    cout << "Class : " << result->characterClass << '\n';
                    cout << "Level : " << result->characterLevel << '\n';

                } else {

                    cout << "\nCompanion not found in Camp Roster.\n";
                }

                pauseScreen();
                break;
            }

            // SEARCH BY NAME
            case 3: {

                string name;

                cout << "Enter Companion Name: ";

                if (!getline(cin, name)) {
                    return;
                }

                Character* result =
                    searchCampCompanionByName(camp, name);

                if (result != nullptr) {

                    cout << "\nCompanion Found!\n";
                    cout << "ID    : " << result->characterID << '\n';
                    cout << "Name  : " << result->characterName << '\n';
                    cout << "Class : " << result->characterClass << '\n';

                } else {

                    cout << "\nCompanion not found in Camp Roster.\n";
                }

                pauseScreen();
                break;
            }

            // ADD COMPANION
            case 4: {

                int id;

                if (!readInt("Enter Character ID: ", id)) {
                    return;
                }

                Character* character = findCharacterByID(id);

                if (character == nullptr) {

                    cout << "Character does not exist.\n";

                } else if (
                    searchCampCompanion(camp, id) != nullptr
                ) {

                    cout << "Companion is already in Camp Roster.\n";

                } else if (character->isPlayer) {

                    cout << "Tav cannot be added to Camp Roster.\n";

                } else if (camp.count >= MAX_CAMP_SIZE) {

                    cout << "Camp Roster is full.\n";

                } else if (insertCampCompanion(camp, character)) {

                    cout << character->characterName
                         << " successfully added to Camp Roster.\n";

                } else {

                    cout << "Failed to add companion.\n";
                }

                pauseScreen();
                break;
            }

            // REMOVE COMPANION
            case 5: {

                int id;

                if (!readInt("Enter Character ID: ", id)) {
                    return;
                }

                if (deleteCampCompanion(camp, id)) {

                    cout << "Companion successfully removed from Camp Roster.\n";

                } else {

                    cout << "Failed to remove companion.\n";
                    cout << "Check Character ID.\n";
                }

                pauseScreen();
                break;
            }

            // VALIDATE CAMP ROSTER
            case 6:

                if (validateCampRoster(camp)) {
                    cout << "Camp Roster validation successful.\n";
                } else {
                    cout << "Camp Roster validation failed.\n";
                }

                pauseScreen();
                break;

            case 0:
                return;

            default:

                cout << "Invalid menu choice.\n";
                pauseScreen();
        }
    }
}

// ==========================================
// MAIN MENU
// ==========================================

int main() {

    // Initialize Character Registry.
    initializeCharacterRegistry();

    if (!validateCharacterRegistry()) {
        cout << "Character Registry initialization failed.\n";
        return 1;
    }

    // Initialize Active Party.
    ActiveParty party;

    if (!initializeActiveParty(party)) {
        cout << "Active Party initialization failed.\n";
        return 1;
    }

    // Initialize Camp Roster.
    CampRoster camp;

    if (!initializeCampRoster(camp)) {
        cout << "Camp Roster initialization failed.\n";
        clearActiveParty(party);
        return 1;
    }

    int choice;
    bool running = true;

    while (running) {

        cout << "\n";
        cout << "========================================\n";
        cout << "         BALDUR'S GATE III\n";
        cout << "      PARTY MANAGEMENT SIMULATOR\n";
        cout << "========================================\n";
        cout << "1. Character Registry\n";
        cout << "2. Active Party Management\n";
        cout << "3. Camp Roster Management\n";
        cout << "4. Illithid Power Management [Planned]\n";
        cout << "0. Exit Application\n";
        cout << "========================================\n";

        if (!readInt("Select Module: ", choice)) {
            break;
        }

        switch (choice) {

            case 1:
                characterRegistryMenu();
                break;

            case 2:
                activePartyMenu(party);
                break;

            case 3:
                campRosterMenu(camp);
                break;

            case 4:

                cout << "\nIllithid Power module is not implemented yet.\n";
                pauseScreen();
                break;

            case 0:
                running = false;
                break;

            default:

                cout << "Invalid module selection.\n";
                pauseScreen();
        }
    }

    // Cleanup seluruh Linked List.
    clearActiveParty(party);
    clearCampRoster(camp);

    cout << "\nThank you for playing BG3 Party Management Simulator!\n";

    return 0;
}
