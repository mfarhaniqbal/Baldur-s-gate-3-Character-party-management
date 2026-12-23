#include <iostream>
#include "../include/CharacterRegistry.h"

int main() {
    std::cout << "========================================\n";
    std::cout << " BG3 PARTY MANAGEMENT SIMULATOR\n";
    std::cout << " Module 1: Character Registry\n";
    std::cout << "========================================\n";

    // Inisialisasi seluruh karakter.
    initializeCharacterRegistry();

    // Validasi data.
    if (!validateCharacterRegistry()) {
        std::cout << "\nCharacter Registry validation failed!\n";
        return 1;
    }

    std::cout << "\nCharacter Registry berhasil diinisialisasi.\n";
    std::cout << "Total Character: " << getCharacterCount() << '\n';

    // Menampilkan seluruh karakter.
    displayAllCharacters();

    // Pengujian pencarian berdasarkan ID.
    std::cout << "\n========== SEARCH BY ID ==========\n";

    Character* resultID = findCharacterByID(2);

    if (resultID != nullptr) {
        std::cout << "Character Found!\n";
        std::cout << "ID    : " << resultID->characterID << '\n';
        std::cout << "Name  : " << resultID->characterName << '\n';
        std::cout << "Class : " << resultID->characterClass << '\n';
    } else {
        std::cout << "Character not found.\n";
    }

    // Pengujian pencarian berdasarkan nama.
    std::cout << "\n========== SEARCH BY NAME ==========\n";

    Character* resultName = findCharacterByName("shadowheart");

    if (resultName != nullptr) {
        std::cout << "Character Found!\n";
        std::cout << "ID    : " << resultName->characterID << '\n';
        std::cout << "Name  : " << resultName->characterName << '\n';
        std::cout << "Class : " << resultName->characterClass << '\n';
    } else {
        std::cout << "Character not found.\n";
    }

    std::cout << "\nCharacter Registry ready.\n";

    return 0;
}
