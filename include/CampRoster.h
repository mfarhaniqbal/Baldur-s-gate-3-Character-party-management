
#ifndef CAMP_ROSTER_H
#define CAMP_ROSTER_H

#include "Character.h"
#include <string>

constexpr int MAX_CAMP_SIZE = MAX_CHARACTERS - 1;

// Node Singly Linked List.
struct CampNode {
    Character* data;
    CampNode* next;
};

// Pengelola Camp Roster.
struct CampRoster {
    CampNode* head = nullptr;
    CampNode* tail = nullptr;
    int count = 0;
};

// Inisialisasi Camp Roster.
bool initializeCampRoster(CampRoster& camp);

// Operasi dasar Linked List.
bool insertCampCompanion(CampRoster& camp, Character* character);
bool deleteCampCompanion(CampRoster& camp, int characterID);

// Operasi pencarian.
Character* searchCampCompanion(CampRoster& camp, int characterID);
Character* searchCampCompanionByName(
    CampRoster& camp,
    const std::string& name
);

// Menampilkan isi Camp Roster.
void displayCampRoster(const CampRoster& camp);

// Validasi dan pembebasan node.
bool validateCampRoster(const CampRoster& camp);
void clearCampRoster(CampRoster& camp);

#endif
