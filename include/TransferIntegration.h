
#ifndef TRANSFER_INTEGRATION_H
#define TRANSFER_INTEGRATION_H

#include "ActiveParty.h"
#include "CampRoster.h"

// Memindahkan companion dari Active Party ke Camp.
bool moveCompanionToCamp(
    ActiveParty& party,
    CampRoster& camp,
    int characterID
);

// Mengundang companion dari Camp ke Active Party.
bool inviteCompanionToParty(
    CampRoster& camp,
    ActiveParty& party,
    int characterID
);

// Memvalidasi seluruh anggota Active Party dan Camp.
bool validatePartyCampIntegration(
    ActiveParty& party,
    CampRoster& camp
);

#endif
