
#include "../include/IllithidPowerManagement.h"
#include "../include/CharacterRegistry.h"

#include <iostream>
#include <iomanip>

using namespace std;

namespace {

    // ======================================
    // FIND POWER (READ ONLY)
    // ======================================

    const PowerVertex* findPower(
        const PowerGraph& graph,
        int powerID
    ) {

        const PowerVertex* current = graph.head;

        while (current != nullptr) {

            if (current->powerID == powerID) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    // ======================================
    // VALIDATE CHARACTER
    // ======================================

    bool isRegisteredCharacter(const Character& character) {

        Character* registered =
            findCharacterByID(character.characterID);

        return registered == &character;
    }

    // ======================================
    // CHECK PREREQUISITES
    // ======================================

    bool checkPrerequisites(
        const Character& character,
        const PowerGraph& graph,
        int targetPowerID
    ) {

        bool groupExists[MAX_POWERS + 1]{};
        bool groupSatisfied[MAX_POWERS + 1]{};

        const PowerVertex* source = graph.head;

        // Mencari seluruh edge yang menuju power tujuan.
        while (source != nullptr) {

            PowerEdge* edge = source->firstEdge;

            while (edge != nullptr) {

                if (edge->targetPowerID == targetPowerID) {

                    int group = edge->conditionGroup;

                    if (group < 1 || group > MAX_POWERS) {
                        return false;
                    }

                    groupExists[group] = true;

                    int prerequisiteID = source->powerID;

                    // Salah satu prerequisite dalam
                    // kelompok yang sama terpenuhi.
                    if (
                        prerequisiteID >= 1 &&
                        prerequisiteID <= MAX_POWERS &&
                        character.unlockedPowers[prerequisiteID - 1]
                    ) {
                        groupSatisfied[group] = true;
                    }
                }

                edge = edge->next;
            }

            source = source->next;
        }

        // Setiap kelompok wajib memiliki minimal
        // satu prerequisite yang sudah terbuka.
        for (int group = 1; group <= MAX_POWERS; group++) {

            if (
                groupExists[group] &&
                !groupSatisfied[group]
            ) {
                return false;
            }
        }

        // Tidak memiliki edge masuk berarti
        // power merupakan Basic Power.
        return true;
    }

}

// ==========================================
// INITIALIZE TADPOLE INVENTORY
// ==========================================

void initializeTadpoleInventory(TadpoleInventory& inventory) {

    inventory.initialCount = INITIAL_TADPOLE_COUNT;
    inventory.availableCount = INITIAL_TADPOLE_COUNT;
    inventory.usedCount = 0;
}

// ==========================================
// VALIDATE TADPOLE INVENTORY
// ==========================================

bool validateTadpoleInventory(const TadpoleInventory& inventory) {

    if (
        inventory.initialCount < 0 ||
        inventory.availableCount < 0 ||
        inventory.usedCount < 0
    ) {
        return false;
    }

    // Seluruh resource harus dapat dipertanggungjawabkan.
    return (
        inventory.availableCount + inventory.usedCount
        == inventory.initialCount
    );
}

// ==========================================
// CHECK POWER UNLOCK
// ==========================================

PowerUnlockStatus checkPowerUnlock(
    const Character& character,
    const PowerGraph& graph,
    const TadpoleInventory& inventory,
    int powerID
) {

    // Memastikan karakter berasal dari Registry.
    if (!isRegisteredCharacter(character)) {
        return PowerUnlockStatus::INVALID_CHARACTER;
    }

    // Memastikan power tersedia dalam Graph.
    const PowerVertex* power = findPower(graph, powerID);

    if (power == nullptr) {
        return PowerUnlockStatus::POWER_NOT_FOUND;
    }

    // Memvalidasi Tadpole Inventory.
    if (!validateTadpoleInventory(inventory)) {
        return PowerUnlockStatus::INVALID_INVENTORY;
    }

    // Memeriksa apakah power sudah dibuka.
    if (character.unlockedPowers[powerID - 1]) {
        return PowerUnlockStatus::ALREADY_UNLOCKED;
    }

    // Memeriksa seluruh prerequisite.
    if (!checkPrerequisites(character, graph, powerID)) {
        return PowerUnlockStatus::PREREQUISITE_NOT_MET;
    }

    // Memastikan Tadpole tersedia.
    if (inventory.availableCount <= 0) {
        return PowerUnlockStatus::NO_TADPOLES;
    }

    return PowerUnlockStatus::READY;
}

// ==========================================
// CAN UNLOCK POWER
// ==========================================

bool canUnlockPower(
    const Character& character,
    const PowerGraph& graph,
    const TadpoleInventory& inventory,
    int powerID
) {

    return (
        checkPowerUnlock(
            character,
            graph,
            inventory,
            powerID
        ) == PowerUnlockStatus::READY
    );
}

// ==========================================
// UNLOCK POWER
// ==========================================

bool unlockPower(
    Character& character,
    const PowerGraph& graph,
    TadpoleInventory& inventory,
    int powerID
) {

    // Validasi seluruh persyaratan.
    if (
        !canUnlockPower(
            character,
            graph,
            inventory,
            powerID
        )
    ) {
        return false;
    }

    // Membuka kemampuan untuk karakter terpilih.
    character.unlockedPowers[powerID - 1] = true;

    // Mengurangi Tadpole bersama.
    inventory.availableCount--;

    // Mencatat jumlah Tadpole yang sudah digunakan.
    inventory.usedCount++;

    return validateTadpoleInventory(inventory);
}

// ==========================================
// DISPLAY CHARACTER POWERS
// ==========================================

void displayCharacterPowers(
    const Character& character,
    const PowerGraph& graph
) {

    if (!isRegisteredCharacter(character)) {
        cout << "Invalid character.\n";
        return;
    }

    cout << "\n========== CHARACTER ILLITHID POWERS ==========\n";

    cout << "Character: " << character.characterName << '\n';
    cout << "Class    : " << character.characterClass << '\n';

    cout << "---------------------------------------------------------\n";

    cout << left
         << setw(5) << "ID"
         << setw(32) << "Power Name"
         << "Status\n";

    cout << "---------------------------------------------------------\n";

    const PowerVertex* current = graph.head;

    while (current != nullptr) {

        int index = current->powerID - 1;

        cout << left
             << setw(5) << current->powerID
             << setw(32) << current->powerName
             << (
                 character.unlockedPowers[index]
                 ? "Unlocked"
                 : "Locked"
             )
             << '\n';

        current = current->next;
    }

    cout << "=========================================================\n";
}

// ==========================================
// DISPLAY AVAILABLE POWERS
// ==========================================

void displayAvailablePowers(
    const Character& character,
    const PowerGraph& graph,
    const TadpoleInventory& inventory
) {

    if (!isRegisteredCharacter(character)) {
        cout << "Invalid character.\n";
        return;
    }

    cout << "\n========== AVAILABLE ILLITHID POWERS ==========\n";

    cout << "Character: " << character.characterName << '\n';
    cout << "Available Tadpoles: " << inventory.availableCount << '\n';

    bool found = false;

    const PowerVertex* current = graph.head;

    while (current != nullptr) {

        if (
            canUnlockPower(
                character,
                graph,
                inventory,
                current->powerID
            )
        ) {

            cout << "[" << current->powerID << "] "
                 << current->powerName << '\n';

            found = true;
        }

        current = current->next;
    }

    if (!found) {
        cout << "No powers currently available to unlock.\n";
    }

    cout << "===============================================\n";
}

// ==========================================
// DISPLAY TADPOLE INVENTORY
// ==========================================

void displayTadpoleInventory(const TadpoleInventory& inventory) {

    cout << "\n========== TADPOLE INVENTORY ==========\n";

    cout << "Initial Tadpoles   : " << inventory.initialCount << '\n';
    cout << "Used Tadpoles      : " << inventory.usedCount << '\n';
    cout << "Available Tadpoles : " << inventory.availableCount << '\n';

    cout << "---------------------------------------\n";

    if (validateTadpoleInventory(inventory)) {
        cout << "Inventory Status: Valid\n";
    } else {
        cout << "Inventory Status: Invalid\n";
    }

    cout << "=======================================\n";
}

// ==========================================
// UNLOCK STATUS MESSAGE
// ==========================================

string getPowerUnlockStatusMessage(PowerUnlockStatus status) {

    switch (status) {

        case PowerUnlockStatus::READY:
            return "Power is ready to unlock.";

        case PowerUnlockStatus::INVALID_CHARACTER:
            return "Character is not registered.";

        case PowerUnlockStatus::POWER_NOT_FOUND:
            return "Illithid Power not found.";

        case PowerUnlockStatus::ALREADY_UNLOCKED:
            return "This character has already unlocked this power.";

        case PowerUnlockStatus::PREREQUISITE_NOT_MET:
            return "Required prerequisite powers have not been unlocked.";

        case PowerUnlockStatus::NO_TADPOLES:
            return "Insufficient Tadpoles. No resources available.";

        case PowerUnlockStatus::INVALID_INVENTORY:
            return "Tadpole inventory validation failed.";

        default:
            return "Unknown unlock status.";
    }
}
