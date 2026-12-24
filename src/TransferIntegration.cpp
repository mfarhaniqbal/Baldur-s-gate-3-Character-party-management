
#include "../include/TransferIntegration.h"
#include "../include/CharacterRegistry.h"

using namespace std;

// ==========================================
// MOVE COMPANION TO CAMP
// ==========================================

bool moveCompanionToCamp(
    ActiveParty& party,
    CampRoster& camp,
    int characterID
) {

    // Memastikan kedua struktur data valid.
    if (
        !validateActiveParty(party) ||
        !validateCampRoster(camp)
    ) {
        return false;
    }

    // Mencari karakter di Active Party.
    Character* character = searchPartyMember(
        party,
        characterID
    );

    if (character == nullptr) {
        return false;
    }

    // Tav tidak boleh dipindahkan ke Camp.
    if (character->isPlayer) {
        return false;
    }

    // Mencegah duplikasi di Camp.
    if (searchCampCompanion(camp, characterID) != nullptr) {
        return false;
    }

    // Memeriksa kapasitas Camp.
    if (camp.count >= MAX_CAMP_SIZE) {
        return false;
    }

    // STEP 1:
    // Insert karakter ke Camp terlebih dahulu.
    // Jika alokasi node gagal, Active Party tidak berubah.

    if (!insertCampCompanion(camp, character)) {
        return false;
    }

    // STEP 2:
    // Setelah insert berhasil, hapus karakter dari Active Party.

    if (!deletePartyMember(party, characterID)) {

        // Rollback jika penghapusan sumber gagal.
        deleteCampCompanion(camp, characterID);

        return false;
    }

    // Memastikan kondisi kedua struktur tetap valid.
    return validatePartyCampIntegration(party, camp);
}

// ==========================================
// INVITE COMPANION TO PARTY
// ==========================================

bool inviteCompanionToParty(
    CampRoster& camp,
    ActiveParty& party,
    int characterID
) {

    // Memastikan kedua struktur data valid.
    if (
        !validateCampRoster(camp) ||
        !validateActiveParty(party)
    ) {
        return false;
    }

    // Mencari karakter di Camp.
    Character* character = searchCampCompanion(
        camp,
        characterID
    );

    if (character == nullptr) {
        return false;
    }

    // Tav tidak diproses sebagai companion.
    if (character->isPlayer) {
        return false;
    }

    // Mencegah duplikasi di Active Party.
    if (searchPartyMember(party, characterID) != nullptr) {
        return false;
    }

    // Memeriksa kapasitas Active Party.
    if (party.count >= MAX_PARTY_SIZE) {
        return false;
    }

    // STEP 1:
    // Insert karakter ke Active Party terlebih dahulu.

    if (!insertPartyMember(party, character)) {
        return false;
    }

    // STEP 2:
    // Setelah insert berhasil, hapus karakter dari Camp.

    if (!deleteCampCompanion(camp, characterID)) {

        // Rollback jika penghapusan sumber gagal.
        deletePartyMember(party, characterID);

        return false;
    }

    // Memastikan kedua struktur tetap valid.
    return validatePartyCampIntegration(party, camp);
}

// ==========================================
// VALIDATE PARTY & CAMP INTEGRATION
// ==========================================

bool validatePartyCampIntegration(
    ActiveParty& party,
    CampRoster& camp
) {

    // Memastikan masing-masing Linked List valid.
    if (
        !validateActiveParty(party) ||
        !validateCampRoster(camp)
    ) {
        return false;
    }

    int totalCharacters = getCharacterCount();

    // Jumlah anggota kedua struktur harus sama
    // dengan jumlah karakter dalam Registry.
    if (party.count + camp.count != totalCharacters) {
        return false;
    }

    // Memeriksa setiap karakter dalam Registry.
    // ID karakter saat ini menggunakan urutan 1 sampai 7.
    for (int id = 1; id <= totalCharacters; id++) {

        Character* character = findCharacterByID(id);

        if (character == nullptr) {
            return false;
        }

        bool inParty = (
            searchPartyMember(party, id) != nullptr
        );

        bool inCamp = (
            searchCampCompanion(camp, id) != nullptr
        );

        // Tav wajib berada di Active Party.
        if (character->isPlayer) {

            if (!inParty || inCamp) {
                return false;
            }

        } else {

            // Setiap companion harus berada tepat
            // pada salah satu struktur data.
            // Tidak boleh berada di keduanya
            // atau tidak berada di keduanya.

            if (inParty == inCamp) {
                return false;
            }
        }
    }

    return true;
}
