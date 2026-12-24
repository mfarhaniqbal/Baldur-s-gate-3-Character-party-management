
#include <iostream>
#include <string>
#include <sstream>

#include "../include/CharacterRegistry.h"
#include "../include/ActiveParty.h"
#include "../include/CampRoster.h"
#include "../include/TransferIntegration.h"
#include "../include/IllithidPower.h"
#include "../include/IllithidPowerManagement.h"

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
// CHARACTER SELECTION HELPER
// ==========================================

Character* findManagedCharacter(
    int characterID,
    ActiveParty& party,
    CampRoster& camp
) {

    Character* character = searchPartyMember(
        party,
        characterID
    );

    if (character != nullptr) {
        return character;
    }

    return searchCampCompanion(camp, characterID);
}

void displayManagedCharacters(
    ActiveParty& party,
    CampRoster& camp
) {

    cout << "\n========== CHARACTER SELECTION ==========\n";

    displayActiveParty(party);
    displayCampRoster(camp);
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
                    cout << "Level : " << result->characterLevel << '\n';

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
                    cout << "Level : " << result->characterLevel << '\n';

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

void activePartyMenu(ActiveParty& party, CampRoster& camp) {

    int choice;

    while (true) {

        cout << "\n";
        cout << "========================================\n";
        cout << "        ACTIVE PARTY MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. View Active Party\n";
        cout << "2. View Party in Reverse\n";
        cout << "3. Search Party Member\n";
        cout << "4. Invite Companion from Camp\n";
        cout << "5. Move Companion to Camp\n";
        cout << "6. Reorder Party\n";
        cout << "7. Validate Party & Camp Integration\n";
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
                    cout << "ID    : " << result->characterID << '\n';
                    cout << "Name  : " << result->characterName << '\n';
                    cout << "Class : " << result->characterClass << '\n';

                } else {

                    cout << "\nCharacter is not in Active Party.\n";
                }

                pauseScreen();
                break;
            }

            // INVITE COMPANION FROM CAMP
            case 4: {

                int id;

                if (!readInt("Enter Companion ID: ", id)) {
                    return;
                }

                Character* character = searchCampCompanion(camp, id);

                if (character == nullptr) {

                    cout << "Companion not found in Camp Roster.\n";

                } else {

                    string characterName = character->characterName;

                    if (inviteCompanionToParty(camp, party, id)) {

                        cout << characterName
                             << " successfully invited to Active Party.\n";

                    } else {

                        cout << "Failed to invite companion.\n";
                        cout << "Check party capacity or data consistency.\n";
                    }
                }

                pauseScreen();
                break;
            }

            // MOVE COMPANION TO CAMP
            case 5: {

                int id;

                if (!readInt("Enter Companion ID: ", id)) {
                    return;
                }

                Character* character = searchPartyMember(party, id);

                if (character == nullptr) {

                    cout << "Character not found in Active Party.\n";

                } else if (character->isPlayer) {

                    cout << "Tav cannot be moved to Camp.\n";

                } else {

                    string characterName = character->characterName;

                    if (moveCompanionToCamp(party, camp, id)) {

                        cout << characterName
                             << " successfully moved to Camp.\n";

                    } else {

                        cout << "Failed to move companion to Camp.\n";
                    }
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

                if (validatePartyCampIntegration(party, camp)) {

                    cout << "Party and Camp integration is valid.\n";

                } else {

                    cout << "Party and Camp integration validation failed.\n";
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

void campRosterMenu(CampRoster& camp, ActiveParty& party) {

    int choice;

    while (true) {

        cout << "\n";
        cout << "========================================\n";
        cout << "          CAMP ROSTER MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. View Camp Roster\n";
        cout << "2. Search Companion by ID\n";
        cout << "3. Search Companion by Name\n";
        cout << "4. Invite Companion to Active Party\n";
        cout << "5. Validate Camp Roster\n";
        cout << "6. Validate Party & Camp Integration\n";
        cout << "0. Back to Main Menu\n";
        cout << "========================================\n";

        if (!readInt("Choice: ", choice)) {
            return;
        }

        switch (choice) {

            case 1:

                displayCampRoster(camp);
                pauseScreen();
                break;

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

            case 4: {

                int id;

                if (!readInt("Enter Companion ID: ", id)) {
                    return;
                }

                Character* character = searchCampCompanion(camp, id);

                if (character == nullptr) {

                    cout << "Companion not found in Camp Roster.\n";

                } else {

                    string characterName = character->characterName;

                    if (inviteCompanionToParty(camp, party, id)) {

                        cout << characterName
                             << " successfully invited to Active Party.\n";

                    } else {

                        cout << "Failed to invite companion.\n";
                    }
                }

                pauseScreen();
                break;
            }

            case 5:

                if (validateCampRoster(camp)) {

                    cout << "Camp Roster validation successful.\n";

                } else {

                    cout << "Camp Roster validation failed.\n";
                }

                pauseScreen();
                break;

            case 6:

                if (validatePartyCampIntegration(party, camp)) {

                    cout << "Party and Camp integration is valid.\n";

                } else {

                    cout << "Party and Camp integration validation failed.\n";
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
// MODULE 4: ILLITHID POWER MANAGEMENT
// ==========================================

void illithidPowerMenu(
    PowerGraph& graph,
    TadpoleInventory& inventory,
    ActiveParty& party,
    CampRoster& camp
) {

    int choice;

    while (true) {

        cout << "\n";
        cout << "========================================\n";
        cout << "       ILLITHID POWER MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. View All Illithid Powers\n";
        cout << "2. Search Power by ID\n";
        cout << "3. Search Power by Name\n";
        cout << "4. View Power Dependencies\n";
        cout << "5. Traverse Power Graph (DFS)\n";
        cout << "6. View Character Powers\n";
        cout << "7. View Available Powers\n";
        cout << "8. Unlock Illithid Power\n";
        cout << "9. View Tadpole Inventory\n";
        cout << "10. Validate Power Graph\n";
        cout << "11. Validate Tadpole Inventory\n";
        cout << "0. Back to Main Menu\n";
        cout << "========================================\n";

        if (!readInt("Choice: ", choice)) {
            return;
        }

        switch (choice) {

            // VIEW ALL POWERS
            case 1:

                displayAllPowers(graph);
                pauseScreen();
                break;

            // SEARCH POWER BY ID
            case 2: {

                int id;

                if (!readInt("Enter Power ID: ", id)) {
                    return;
                }

                PowerVertex* result = findPowerByID(graph, id);

                if (result != nullptr) {

                    cout << "\nPower Found!\n";
                    cout << "ID       : " << result->powerID << '\n';
                    cout << "Name     : " << result->powerName << '\n';
                    cout << "Category : " << result->category << '\n';
                    cout << "Tier     : " << result->tier << '\n';

                } else {

                    cout << "\nPower not found.\n";
                }

                pauseScreen();
                break;
            }

            // SEARCH POWER BY NAME
            case 3: {

                string name;

                cout << "Enter Power Name: ";

                if (!getline(cin, name)) {
                    return;
                }

                PowerVertex* result = findPowerByName(graph, name);

                if (result != nullptr) {

                    cout << "\nPower Found!\n";
                    cout << "ID       : " << result->powerID << '\n';
                    cout << "Name     : " << result->powerName << '\n';
                    cout << "Category : " << result->category << '\n';
                    cout << "Tier     : " << result->tier << '\n';

                } else {

                    cout << "\nPower not found.\n";
                }

                pauseScreen();
                break;
            }

            // VIEW POWER DEPENDENCIES
            case 4: {

                int id;

                if (!readInt("Enter Power ID: ", id)) {
                    return;
                }

                displayPowerDependencies(graph, id);

                pauseScreen();
                break;
            }

            // GRAPH DFS
            case 5: {

                int id;

                if (!readInt("Enter Starting Power ID: ", id)) {
                    return;
                }

                displayPowerGraphDFS(graph, id);

                pauseScreen();
                break;
            }

            // VIEW CHARACTER POWERS
            case 6: {

                displayManagedCharacters(party, camp);

                int characterID;

                if (!readInt("Enter Character ID: ", characterID)) {
                    return;
                }

                Character* character = findManagedCharacter(
                    characterID,
                    party,
                    camp
                );

                if (character == nullptr) {

                    cout << "Character not found in Party or Camp.\n";

                } else {

                    displayCharacterPowers(*character, graph);
                }

                pauseScreen();
                break;
            }

            // VIEW AVAILABLE POWERS
            case 7: {

                displayManagedCharacters(party, camp);

                int characterID;

                if (!readInt("Enter Character ID: ", characterID)) {
                    return;
                }

                Character* character = findManagedCharacter(
                    characterID,
                    party,
                    camp
                );

                if (character == nullptr) {

                    cout << "Character not found in Party or Camp.\n";

                } else {

                    displayAvailablePowers(
                        *character,
                        graph,
                        inventory
                    );
                }

                pauseScreen();
                break;
            }

            // UNLOCK ILLITHID POWER
            case 8: {

                displayManagedCharacters(party, camp);

                int characterID;
                int powerID;

                if (!readInt("Enter Character ID: ", characterID)) {
                    return;
                }

                Character* character = findManagedCharacter(
                    characterID,
                    party,
                    camp
                );

                if (character == nullptr) {

                    cout << "Character not found in Party or Camp.\n";
                    pauseScreen();
                    break;
                }

                cout << "\nSelected Character: "
                     << character->characterName << '\n';

                if (!readInt("Enter Power ID to Unlock: ", powerID)) {
                    return;
                }

                PowerUnlockStatus status = checkPowerUnlock(
                    *character,
                    graph,
                    inventory,
                    powerID
                );

                if (status != PowerUnlockStatus::READY) {

                    cout << "\nUnlock Failed!\n";
                    cout << getPowerUnlockStatusMessage(status) << '\n';

                } else if (
                    unlockPower(
                        *character,
                        graph,
                        inventory,
                        powerID
                    )
                ) {

                    PowerVertex* power = findPowerByID(graph, powerID);

                    cout << "\n========================================\n";
                    cout << "       ILLITHID POWER UNLOCKED!\n";
                    cout << "========================================\n";
                    cout << "Character : " << character->characterName << '\n';

                    if (power != nullptr) {
                        cout << "Power     : " << power->powerName << '\n';
                    }

                    cout << "Tadpoles Remaining: "
                         << inventory.availableCount << '\n';

                    cout << "========================================\n";

                } else {

                    cout << "Power unlock failed.\n";
                }

                pauseScreen();
                break;
            }

            // VIEW TADPOLE INVENTORY
            case 9:

                displayTadpoleInventory(inventory);
                pauseScreen();
                break;

            // VALIDATE POWER GRAPH
            case 10:

                if (validatePowerGraph(graph)) {

                    cout << "Power Graph validation successful.\n";

                } else {

                    cout << "Power Graph validation failed.\n";
                }

                pauseScreen();
                break;

            // VALIDATE TADPOLE INVENTORY
            case 11:

                if (validateTadpoleInventory(inventory)) {

                    cout << "Tadpole Inventory validation successful.\n";

                } else {

                    cout << "Tadpole Inventory validation failed.\n";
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

    // ======================================
    // INITIALIZE CHARACTER REGISTRY
    // ======================================

    initializeCharacterRegistry();

    if (!validateCharacterRegistry()) {

        cout << "Character Registry initialization failed.\n";
        return 1;
    }

    // ======================================
    // INITIALIZE ACTIVE PARTY
    // ======================================

    ActiveParty party;

    if (!initializeActiveParty(party)) {

        cout << "Active Party initialization failed.\n";
        return 1;
    }

    // ======================================
    // INITIALIZE CAMP ROSTER
    // ======================================

    CampRoster camp;

    if (!initializeCampRoster(camp)) {

        cout << "Camp Roster initialization failed.\n";

        clearActiveParty(party);

        return 1;
    }

    // ======================================
    // INITIALIZE POWER GRAPH
    // ======================================

    PowerGraph powerGraph;

    if (!initializePowerGraph(powerGraph)) {

        cout << "Illithid Power Graph initialization failed.\n";

        clearActiveParty(party);
        clearCampRoster(camp);
        clearPowerGraph(powerGraph);

        return 1;
    }

    // ======================================
    // INITIALIZE TADPOLE INVENTORY
    // ======================================

    TadpoleInventory tadpoleInventory;

    initializeTadpoleInventory(tadpoleInventory);

    // ======================================
    // INITIAL VALIDATION
    // ======================================

    if (
        !validatePartyCampIntegration(party, camp) ||
        !validatePowerGraph(powerGraph) ||
        !validateTadpoleInventory(tadpoleInventory)
    ) {

        cout << "Application initialization validation failed.\n";

        clearActiveParty(party);
        clearCampRoster(camp);
        clearPowerGraph(powerGraph);

        return 1;
    }

    cout << "\nAll modules initialized successfully.\n";

    // ======================================
    // MAIN MENU LOOP
    // ======================================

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
        cout << "4. Illithid Power Management\n";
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

                activePartyMenu(party, camp);
                break;

            case 3:

                campRosterMenu(camp, party);
                break;

            case 4:

                illithidPowerMenu(
                    powerGraph,
                    tadpoleInventory,
                    party,
                    camp
                );

                break;

            case 0:

                running = false;
                break;

            default:

                cout << "Invalid module selection.\n";
                pauseScreen();
        }
    }

    // ======================================
    // MEMORY CLEANUP
    // ======================================

    cout << "\nCleaning up application resources...\n";

    clearActiveParty(party);
    clearCampRoster(camp);
    clearPowerGraph(powerGraph);

    cout << "All resources successfully released.\n";

    cout << "\nThank you for playing BG3 Party Management Simulator!\n";

    return 0;
}
