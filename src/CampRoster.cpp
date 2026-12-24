
#include "../include/CampRoster.h"
#include "../include/CharacterRegistry.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <new>

using namespace std;

namespace {

    // Mengubah nama menjadi lowercase.
    string normalizeName(const string& name) {
        string result = name;

        transform(
            result.begin(),
            result.end(),
            result.begin(),
            [](unsigned char c) {
                return static_cast<char>(tolower(c));
            }
        );

        return result;
    }

    // Mencari node berdasarkan Character ID.
    CampNode* findCampNode(CampRoster& camp, int characterID) {

        CampNode* current = camp.head;

        while (current != nullptr) {

            if (current->data->characterID == characterID) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

}

// ==========================================
// INITIALIZE CAMP ROSTER
// ==========================================

bool initializeCampRoster(CampRoster& camp) {

    clearCampRoster(camp);

    // Companion awal yang berada di Camp.
    const int initialCampIDs[] = {2, 6, 7};

    for (int id : initialCampIDs) {

        Character* character = findCharacterByID(id);

        if (
            character == nullptr ||
            !insertCampCompanion(camp, character)
        ) {
            clearCampRoster(camp);
            return false;
        }
    }

    return true;
}

// ==========================================
// INSERT CAMP COMPANION
// ==========================================

bool insertCampCompanion(CampRoster& camp, Character* character) {

    // Validasi pointer.
    if (character == nullptr) {
        return false;
    }

    // Memastikan karakter berasal dari Character Registry.
    if (findCharacterByID(character->characterID) != character) {
        return false;
    }

    // Tav tidak boleh berada di Camp Roster.
    if (character->isPlayer) {
        return false;
    }

    // Memeriksa kapasitas Camp Roster.
    if (camp.count >= MAX_CAMP_SIZE) {
        return false;
    }

    // Mencegah karakter duplikat.
    if (findCampNode(camp, character->characterID) != nullptr) {
        return false;
    }

    // Membuat node baru.
    CampNode* newNode = new (nothrow) CampNode{
        character,
        nullptr
    };

    if (newNode == nullptr) {
        return false;
    }

    // Jika Linked List kosong.
    if (camp.head == nullptr) {

        camp.head = newNode;
        camp.tail = newNode;

    } else {

        camp.tail->next = newNode;
        camp.tail = newNode;

    }

    camp.count++;

    return true;
}

// ==========================================
// SEARCH CAMP COMPANION BY ID
// ==========================================

Character* searchCampCompanion(
    CampRoster& camp,
    int characterID
) {

    CampNode* result = findCampNode(camp, characterID);

    if (result == nullptr) {
        return nullptr;
    }

    return result->data;
}

// ==========================================
// SEARCH CAMP COMPANION BY NAME
// ==========================================

Character* searchCampCompanionByName(
    CampRoster& camp,
    const string& name
) {

    string targetName = normalizeName(name);

    CampNode* current = camp.head;

    while (current != nullptr) {

        if (
            normalizeName(current->data->characterName)
            == targetName
        ) {
            return current->data;
        }

        current = current->next;
    }

    return nullptr;
}

// ==========================================
// DELETE CAMP COMPANION
// ==========================================

bool deleteCampCompanion(
    CampRoster& camp,
    int characterID
) {

    CampNode* current = camp.head;
    CampNode* previous = nullptr;

    // Mencari node yang akan dihapus.
    while (current != nullptr) {

        if (current->data->characterID == characterID) {
            break;
        }

        previous = current;
        current = current->next;
    }

    // Karakter tidak ditemukan.
    if (current == nullptr) {
        return false;
    }

    // Jika node yang dihapus adalah head.
    if (previous == nullptr) {

        camp.head = current->next;

    } else {

        previous->next = current->next;

    }

    // Jika node yang dihapus adalah tail.
    if (current == camp.tail) {
        camp.tail = previous;
    }

    // Membebaskan node, bukan data Character.
    delete current;

    camp.count--;

    // Jika Camp Roster menjadi kosong.
    if (camp.count == 0) {
        camp.head = nullptr;
        camp.tail = nullptr;
    }

    return true;
}

// ==========================================
// DISPLAY CAMP ROSTER
// ==========================================

void displayCampRoster(const CampRoster& camp) {

    cout << "\n========== CAMP ROSTER ==========\n";

    if (camp.head == nullptr) {
        cout << "Camp Roster is empty.\n";
        cout << "================================\n";
        return;
    }

    cout << left
         << setw(8) << "ID"
         << setw(18) << "Name"
         << setw(15) << "Class"
         << setw(8) << "Level"
         << "Status\n";

    cout << "------------------------------------------------\n";

    CampNode* current = camp.head;

    int position = 1;

    while (current != nullptr) {

        cout << left
             << setw(8) << current->data->characterID
             << setw(18) << current->data->characterName
             << setw(15) << current->data->characterClass
             << setw(8) << current->data->characterLevel
             << "Camp #" << position
             << '\n';

        current = current->next;
        position++;
    }

    cout << "------------------------------------------------\n";
    cout << "Total Companions: " << camp.count
         << "/" << MAX_CAMP_SIZE << '\n';

    cout << "================================\n";
}

// ==========================================
// VALIDATE CAMP ROSTER
// ==========================================

bool validateCampRoster(const CampRoster& camp) {

    // Memeriksa kondisi kosong.
    if (camp.head == nullptr || camp.tail == nullptr) {
        return (
            camp.head == nullptr &&
            camp.tail == nullptr &&
            camp.count == 0
        );
    }

    // Memeriksa kapasitas.
    if (
        camp.count < 1 ||
        camp.count > MAX_CAMP_SIZE
    ) {
        return false;
    }

    // Floyd's Cycle Detection.
    // Memastikan Linked List tidak memiliki cycle.

    CampNode* slow = camp.head;
    CampNode* fast = camp.head;

    while (fast != nullptr && fast->next != nullptr) {

        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            return false;
        }
    }

    int actualCount = 0;

    CampNode* lastNode = nullptr;

    CampNode* current = camp.head;

    while (current != nullptr) {

        actualCount++;

        if (actualCount > camp.count) {
            return false;
        }

        // Memeriksa pointer Character.
        if (current->data == nullptr) {
            return false;
        }

        // Memastikan karakter berasal dari Registry.
        if (
            findCharacterByID(current->data->characterID)
            != current->data
        ) {
            return false;
        }

        // Tav tidak boleh berada di Camp.
        if (current->data->isPlayer) {
            return false;
        }

        // Memeriksa duplikasi Character ID.
        CampNode* other = current->next;

        while (other != nullptr) {

            if (
                current->data->characterID ==
                other->data->characterID
            ) {
                return false;
            }

            other = other->next;
        }

        lastNode = current;
        current = current->next;
    }

    // Memeriksa jumlah node dan tail.
    if (actualCount != camp.count) {
        return false;
    }

    if (lastNode != camp.tail) {
        return false;
    }

    // Tail harus menunjuk ke NULL.
    if (camp.tail->next != nullptr) {
        return false;
    }

    return true;
}

// ==========================================
// CLEAR CAMP ROSTER
// ==========================================

void clearCampRoster(CampRoster& camp) {

    CampNode* current = camp.head;

    while (current != nullptr) {

        CampNode* nextNode = current->next;

        // Membebaskan node Linked List.
        delete current;

        current = nextNode;
    }

    camp.head = nullptr;
    camp.tail = nullptr;
    camp.count = 0;
}
