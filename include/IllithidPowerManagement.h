
#ifndef ILLITHID_POWER_MANAGEMENT_H
#define ILLITHID_POWER_MANAGEMENT_H

#include "Character.h"
#include "IllithidPower.h"

#include <string>

constexpr int INITIAL_TADPOLE_COUNT = 5;

// Penyimpanan Tadpole bersama seluruh karakter.
struct TadpoleInventory {
    int initialCount = INITIAL_TADPOLE_COUNT;
    int availableCount = INITIAL_TADPOLE_COUNT;
    int usedCount = 0;
};

// Hasil pemeriksaan proses unlock.
enum class PowerUnlockStatus {
    READY,
    INVALID_CHARACTER,
    POWER_NOT_FOUND,
    ALREADY_UNLOCKED,
    PREREQUISITE_NOT_MET,
    NO_TADPOLES,
    INVALID_INVENTORY
};

// Inisialisasi inventory.
void initializeTadpoleInventory(TadpoleInventory& inventory);

// Validasi inventory.
bool validateTadpoleInventory(const TadpoleInventory& inventory);

// Pemeriksaan prerequisite dan resource.
PowerUnlockStatus checkPowerUnlock(
    const Character& character,
    const PowerGraph& graph,
    const TadpoleInventory& inventory,
    int powerID
);

// Pemeriksaan sederhana.
bool canUnlockPower(
    const Character& character,
    const PowerGraph& graph,
    const TadpoleInventory& inventory,
    int powerID
);

// Proses pembukaan kemampuan.
bool unlockPower(
    Character& character,
    const PowerGraph& graph,
    TadpoleInventory& inventory,
    int powerID
);

// Menampilkan status kemampuan karakter.
void displayCharacterPowers(
    const Character& character,
    const PowerGraph& graph
);

// Menampilkan kemampuan yang dapat dibuka.
void displayAvailablePowers(
    const Character& character,
    const PowerGraph& graph,
    const TadpoleInventory& inventory
);

// Menampilkan inventory Tadpole.
void displayTadpoleInventory(const TadpoleInventory& inventory);

// Pesan hasil pemeriksaan unlock.
std::string getPowerUnlockStatusMessage(PowerUnlockStatus status);

#endif
