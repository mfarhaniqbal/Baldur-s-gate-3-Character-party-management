
#include "../include/ActiveParty.h"
#include "../include/CharacterRegistry.h"

#include <iostream>
#include <iomanip>
#include <new>

using namespace std;

namespace {

    // Mencari node berdasarkan Character ID.
    PartyNode* findPartyNode(ActiveParty& party, int characterID) {
        PartyNode* current = party.head;

        while (current != nullptr) {
            if (current->data->characterID == characterID) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Mengambil node berdasarkan posisi (1-based).
    PartyNode* getNodeAtPosition(ActiveParty& party, int position) {
        if (position < 1 || position > party.count) {
            return nullptr;
        }

        PartyNode* current = party.head;

        for (int i = 1; i < position; i++) {
            current = current->next;
        }

        return current;
    }

}

// ==========================================
// INITIALIZE ACTIVE PARTY
// ==========================================

bool initializeActiveParty(ActiveParty& party) {

    clearActiveParty(party);

    // Party awal: Tav, Shadowheart, Gale, Laezel.
    const int initialPartyIDs[] = {1, 3, 4, 5};

    for (int id : initialPartyIDs) {

        Character* character = findCharacterByID(id);

        if (character == nullptr ||
            !insertPartyMember(party, character)) {

            clearActiveParty(party);
            return false;
        }
    }

    return true;
}

// ==========================================
// INSERT PARTY MEMBER
// ==========================================

bool insertPartyMember(ActiveParty& party, Character* character) {

    // Validasi pointer.
    if (character == nullptr) {
        return false;
    }

    // Memastikan karakter berasal dari Character Registry.
    if (findCharacterByID(character->characterID) != character) {
        return false;
    }

    // Memeriksa kapasitas party.
    if (party.count >= MAX_PARTY_SIZE) {
        return false;
    }

    // Mencegah karakter yang sama masuk dua kali.
    if (findPartyNode(party, character->characterID) != nullptr) {
        return false;
    }

    // Tav harus menjadi anggota pertama.
    if (character->isPlayer) {
        if (party.count != 0) {
            return false;
        }
    } else if (party.count == 0) {
        return false;
    }

    // Membuat node baru.
    PartyNode* newNode = new (nothrow) PartyNode{
        character,
        party.tail,
        nullptr
    };

    if (newNode == nullptr) {
        return false;
    }

    // Jika Linked List kosong.
    if (party.head == nullptr) {

        party.head = newNode;
        party.tail = newNode;

    } else {

        party.tail->next = newNode;
        party.tail = newNode;

    }

    party.count++;

    return true;
}

// ==========================================
// SEARCH PARTY MEMBER
// ==========================================

Character* searchPartyMember(ActiveParty& party, int characterID) {

    PartyNode* result = findPartyNode(party, characterID);

    if (result == nullptr) {
        return nullptr;
    }

    return result->data;
}

// ==========================================
// DELETE PARTY MEMBER
// ==========================================

bool deletePartyMember(ActiveParty& party, int characterID) {

    PartyNode* target = findPartyNode(party, characterID);

    // Karakter tidak ditemukan.
    if (target == nullptr) {
        return false;
    }

    // Tav tidak boleh dikeluarkan.
    if (target->data->isPlayer) {
        return false;
    }

    // Menghubungkan node sebelum target.
    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        party.head = target->next;
    }

    // Menghubungkan node setelah target.
    if (target->next != nullptr) {
        target->next->prev = target->prev;
    } else {
        party.tail = target->prev;
    }

    // Menghapus node.
    delete target;

    party.count--;

    return true;
}

// ==========================================
// DISPLAY ACTIVE PARTY
// ==========================================

void displayActiveParty(const ActiveParty& party) {

    cout << "\n========== ACTIVE PARTY ==========\n";

    if (party.head == nullptr) {
        cout << "Active Party is empty.\n";
        return;
    }

    cout << left
         << setw(8) << "Position"
         << setw(8) << "ID"
         << setw(18) << "Name"
         << setw(15) << "Class"
         << "Level\n";

    cout << "------------------------------------------------------\n";

    PartyNode* current = party.head;

    int position = 1;

    while (current != nullptr) {

        cout << left
             << setw(8) << position++
             << setw(8) << current->data->characterID
             << setw(18) << current->data->characterName
             << setw(15) << current->data->characterClass
             << current->data->characterLevel
             << '\n';

        current = current->next;
    }

    cout << "-----------------------------------------------\n";
    cout << "Total Members: " << party.count
         << "/" << MAX_PARTY_SIZE << '\n';

    cout << "===============================================\n";
}

// ==========================================
// DISPLAY PARTY REVERSE
// ==========================================

void displayPartyReverse(const ActiveParty& party) {

    cout << "\n========== ACTIVE PARTY (REVERSE) ==========\n";

    if (party.tail == nullptr) {
        cout << "Active Party is empty.\n";
        return;
    }

    PartyNode* current = party.tail;

    while (current != nullptr) {

        cout << current->data->characterName;

        if (current->prev != nullptr) {
            cout << " <- ";
        }

        current = current->prev;
    }

    cout << "\n============================================\n";
}

// ==========================================
// REORDER PARTY
// ==========================================

bool reorderParty(
    ActiveParty& party,
    int characterID,
    int newPosition
) {

    PartyNode* target = findPartyNode(party, characterID);

    // Karakter tidak ditemukan.
    if (target == nullptr) {
        return false;
    }

    // Tav harus tetap berada di posisi pertama.
    if (target->data->isPlayer) {
        return newPosition == 1;
    }

    // Posisi valid dimulai dari posisi 2.
    if (newPosition < 2 || newPosition > party.count) {
        return false;
    }

    // Mencari posisi saat ini.
    int currentPosition = 1;

    PartyNode* current = party.head;

    while (current != target) {
        current = current->next;
        currentPosition++;
    }

    // Tidak perlu memindahkan jika posisi sama.
    if (currentPosition == newPosition) {
        return true;
    }

    // Melepaskan node dari posisi lama.
    if (target->prev != nullptr) {
        target->prev->next = target->next;
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    }

    if (target == party.tail) {
        party.tail = target->prev;
    }

    party.count--;

    target->prev = nullptr;
    target->next = nullptr;

    // Memindahkan node ke posisi terakhir.
    if (newPosition == party.count + 1) {

        target->prev = party.tail;

        if (party.tail != nullptr) {
            party.tail->next = target;
        }

        party.tail = target;

    } else {

        // Memindahkan node sebelum node tujuan.
        PartyNode* nextNode = getNodeAtPosition(party, newPosition);

        target->next = nextNode;
        target->prev = nextNode->prev;

        if (nextNode->prev != nullptr) {
            nextNode->prev->next = target;
        } else {
            party.head = target;
        }

        nextNode->prev = target;
    }

    party.count++;

    return true;
}

// ==========================================
// VALIDATE ACTIVE PARTY
// ==========================================

bool validateActiveParty(const ActiveParty& party) {

    if (party.head == nullptr || party.tail == nullptr) {
        return false;
    }

    if (party.count < 1 || party.count > MAX_PARTY_SIZE) {
        return false;
    }

    if (party.head->prev != nullptr || party.tail->next != nullptr) {
        return false;
    }

    int forwardCount = 0;
    int playerCount = 0;

    PartyNode* previous = nullptr;

    // Pemeriksaan traversal maju.
    for (PartyNode* current = party.head;
         current != nullptr;
         current = current->next) {

        forwardCount++;

        if (forwardCount > party.count) {
            return false;
        }

        if (current->prev != previous || current->data == nullptr) {
            return false;
        }

        if (current->data->isPlayer) {
            playerCount++;

            if (current != party.head) {
                return false;
            }
        }

        // Pemeriksaan ID duplikat.
        for (PartyNode* other = current->next;
             other != nullptr;
             other = other->next) {

            if (current->data->characterID == other->data->characterID) {
                return false;
            }
        }

        previous = current;
    }

    if (forwardCount != party.count || previous != party.tail) {
        return false;
    }

    if (playerCount != 1) {
        return false;
    }

    // Pemeriksaan traversal mundur.
    int backwardCount = 0;

    PartyNode* next = nullptr;

    for (PartyNode* current = party.tail;
         current != nullptr;
         current = current->prev) {

        backwardCount++;

        if (backwardCount > party.count) {
            return false;
        }

        if (current->next != next) {
            return false;
        }

        next = current;
    }

    return backwardCount == party.count;
}

// ==========================================
// CLEAR ACTIVE PARTY
// ==========================================

void clearActiveParty(ActiveParty& party) {

    PartyNode* current = party.head;

    while (current != nullptr) {

        PartyNode* nextNode = current->next;

        // Hanya menghapus node.
        // Data Character tidak ikut dihapus.
        delete current;

        current = nextNode;
    }

    party.head = nullptr;
    party.tail = nullptr;
    party.count = 0;
}
