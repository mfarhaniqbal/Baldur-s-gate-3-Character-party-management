
#ifndef ACTIVE_PARTY_H
#define ACTIVE_PARTY_H

#include "Character.h"

constexpr int MAX_PARTY_SIZE = 4;

// Node Doubly Linked List.
struct PartyNode {
    Character* data;
    PartyNode* prev;
    PartyNode* next;
};


struct ActiveParty {
    PartyNode* head = nullptr;
    PartyNode* tail = nullptr;
    int count = 0;
};


bool initializeActiveParty(ActiveParty& party);


bool insertPartyMember(ActiveParty& party, Character* character);
bool deletePartyMember(ActiveParty& party, int characterID);
Character* searchPartyMember(ActiveParty& party, int characterID);


void displayActiveParty(const ActiveParty& party);
void displayPartyReverse(const ActiveParty& party);
bool reorderParty(ActiveParty& party, int characterID, int newPosition);


bool validateActiveParty(const ActiveParty& party);
void clearActiveParty(ActiveParty& party);

#endif
