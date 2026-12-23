
#include <iostream>
#include "../include/CharacterRegistry.h"

using namespace std;

int main() {
    cout << "========================================\n";
    cout << " BG3 PARTY MANAGEMENT SIMULATOR\n";
    cout << " Module 1: Character Registry\n";
    cout << "========================================\n";

    // Inisialisasi seluruh karakter.
    initializeCharacterRegistry();

    // Validasi data.
    if (!validateCharacterRegistry()) {
        cout << "\nCharacter Registry validation failed!\n";
        return 1;
    }

    cout << "\nCharacter Registry berhasil diinisialisasi.\n";
    cout << "Total Character: " << getCharacterCount() << '\n';

    // Menampilkan seluruh karakter.
    displayAllCharacters();

    // Pengujian pencarian berdasarkan ID.
    cout << "\n========== SEARCH BY ID ==========\n";

    Character* resultID = findCharacterByID(2);

    if (resultID != nullptr) {
        cout << "Character Found!\n";
        cout << "ID    : " << resultID->characterID << '\n';
        cout << "Name  : " << resultID->characterName << '\n';
        cout << "Class : " << resultID->characterClass << '\n';
    } else {
        cout << "Character not found.\n";
    }

    // Pengujian pencarian berdasarkan nama.
    cout << "\n========== SEARCH BY NAME ==========\n";

    Character* resultName = findCharacterByName("shadowheart");

    if (resultName != nullptr) {
        cout << "Character Found!\n";
        cout << "ID    : " << resultName->characterID << '\n';
        cout << "Name  : " << resultName->characterName << '\n';
        cout << "Class : " << resultName->characterClass << '\n';
    } else {
        cout << "Character not found.\n";
    }

    cout << "\nCharacter Registry ready.\n";

    return 0;
}
