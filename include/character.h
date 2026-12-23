#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>

constexpr int MAX_CHARACTERS = 7;
constexpr int MAX_POWERS = 12;

struct Character {
    int characterID;
    std::string characterName;
    std::string characterClass;
    int characterLevel;
    bool isPlayer;

    // Status unlock Illithid Powers setiap karakter.
    // false = locked, true = unlocked.
    bool unlockedPowers[MAX_POWERS]{};
};

#endif
