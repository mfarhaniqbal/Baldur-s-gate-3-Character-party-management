
#include "../include/CharacterRegistry.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>

using namespace std;

namespace {
    // Array penyimpanan seluruh karakter.
    Character characterRegistry[MAX_CHARACTERS];

    bool registryInitialized = false;

    // Membuat nama menjadi lowercase untuk pencarian.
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

    // Membuat satu data Character.
    Character createCharacter(
        int id,
        const string& name,
        const string& characterClass,
        int level,
        bool isPlayer
    ) {
        Character character{};

        character.characterID = id;
        character.characterName = name;
        character.characterClass = characterClass;
        character.characterLevel = level;
        character.isPlayer = isPlayer;

        // Semua Illithid Powers dimulai dalam keadaan locked.
        for (int i = 0; i < MAX_POWERS; i++) {
            character.unlockedPowers[i] = false;
        }

        return character;
    }
}

// Menginisialisasi seluruh karakter.
void initializeCharacterRegistry() {
    characterRegistry[0] = createCharacter(
        1, "Tav", "Custom", 1, true
    );

    characterRegistry[1] = createCharacter(
        2, "Astarion", "Rogue", 1, false
    );

    characterRegistry[2] = createCharacter(
        3, "Shadowheart", "Cleric", 1, false
    );

    characterRegistry[3] = createCharacter(
        4, "Gale", "Wizard", 1, false
    );

    characterRegistry[4] = createCharacter(
        5, "Laezel", "Fighter", 1, false
    );

    characterRegistry[5] = createCharacter(
        6, "Wyll", "Warlock", 1, false
    );

    characterRegistry[6] = createCharacter(
        7, "Karlach", "Barbarian", 1, false
    );

    registryInitialized = true;
}

// Menampilkan seluruh karakter.
void displayAllCharacters() {
    if (!registryInitialized) {
        cout << "Character Registry belum diinisialisasi.\n";
        return;
    }

    cout << "\n========== CHARACTER REGISTRY ==========\n";

    cout << left
         << setw(8) << "ID"
         << setw(18) << "Name"
         << setw(15) << "Class"
         << setw(8) << "Level"
         << "Type\n";

    cout << "----------------------------------------"
         << "----------\n";

    for (int i = 0; i < MAX_CHARACTERS; i++) {
        cout << left
             << setw(8) << characterRegistry[i].characterID
             << setw(18) << characterRegistry[i].characterName
             << setw(15) << characterRegistry[i].characterClass
             << setw(8) << characterRegistry[i].characterLevel
             << (characterRegistry[i].isPlayer ? "Player" : "Companion")
             << '\n';
    }

    cout << "========================================\n";
}

// Mencari karakter berdasarkan ID.
Character* findCharacterByID(int id) {
    if (!registryInitialized) {
        return nullptr;
    }

    for (int i = 0; i < MAX_CHARACTERS; i++) {
        if (characterRegistry[i].characterID == id) {
            return &characterRegistry[i];
        }
    }

    return nullptr;
}

// Mencari karakter berdasarkan nama.
Character* findCharacterByName(const string& name) {
    if (!registryInitialized) {
        return nullptr;
    }

    string targetName = normalizeName(name);

    for (int i = 0; i < MAX_CHARACTERS; i++) {
        if (normalizeName(characterRegistry[i].characterName) == targetName) {
            return &characterRegistry[i];
        }
    }

    return nullptr;
}

// Mengembalikan jumlah karakter.
int getCharacterCount() {
    if (!registryInitialized) {
        return 0;
    }

    return MAX_CHARACTERS;
}

// Memeriksa konsistensi data Character Registry.
bool validateCharacterRegistry() {
    if (!registryInitialized) {
        return false;
    }

    int playerCount = 0;

    for (int i = 0; i < MAX_CHARACTERS; i++) {
        const Character& current = characterRegistry[i];

        if (
            current.characterID <= 0 ||
            current.characterName.empty() ||
            current.characterClass.empty() ||
            current.characterLevel <= 0
        ) {
            return false;
        }

        if (current.isPlayer) {
            playerCount++;
        }

        // Memeriksa ID dan nama duplikat.
        for (int j = i + 1; j < MAX_CHARACTERS; j++) {
            if (current.characterID == characterRegistry[j].characterID) {
                return false;
            }

            if (
                normalizeName(current.characterName) ==
                normalizeName(characterRegistry[j].characterName)
            ) {
                return false;
            }
        }
    }

    return playerCount == 1;
}
