
#ifndef ILLITHID_POWER_H
#define ILLITHID_POWER_H

#include "Character.h"
#include <string>

// Edge untuk hubungan antar-power.
struct PowerEdge {
    int targetPowerID;
    int conditionGroup;
    PowerEdge* next;
};

// Vertex untuk setiap Illithid Power.
struct PowerVertex {
    int powerID;
    std::string powerName;
    std::string category;
    int tier;

    PowerEdge* firstEdge;
    PowerVertex* next;
};

// Graph menggunakan Adjacency List.
struct PowerGraph {
    PowerVertex* head = nullptr;
    PowerVertex* tail = nullptr;
    int vertexCount = 0;
};

// Inisialisasi Graph.
bool initializePowerGraph(PowerGraph& graph);

// Operasi primitif Graph.
bool insertPowerVertex(
    PowerGraph& graph,
    int powerID,
    const std::string& powerName,
    const std::string& category,
    int tier
);

bool insertPowerEdge(
    PowerGraph& graph,
    int sourcePowerID,
    int targetPowerID,
    int conditionGroup
);

// Operasi pencarian.
PowerVertex* findPowerByID(PowerGraph& graph, int powerID);

PowerVertex* findPowerByName(
    PowerGraph& graph,
    const std::string& name
);

// Traversal dan visualisasi.
void displayAllPowers(const PowerGraph& graph);

void displayPowerDependencies(
    const PowerGraph& graph,
    int targetPowerID
);

void displayPowerGraphDFS(
    const PowerGraph& graph,
    int startPowerID
);

// Validasi dan cleanup.
bool validatePowerGraph(const PowerGraph& graph);
void clearPowerGraph(PowerGraph& graph);

#endif
