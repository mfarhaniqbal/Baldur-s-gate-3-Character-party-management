
#include "../include/IllithidPower.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <new>

using namespace std;

namespace {

    // ======================================
    // PRIVATE HELPER FUNCTIONS
    // ======================================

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

    // Mencari vertex secara read-only.
    const PowerVertex* findVertex(
        const PowerGraph& graph,
        int powerID
    ) {

        PowerVertex* current = graph.head;

        while (current != nullptr) {

            if (current->powerID == powerID) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Memeriksa apakah terdapat jalur dari source ke destination.
    bool hasPath(
        const PowerGraph& graph,
        int currentID,
        int destinationID,
        bool visited[MAX_POWERS]
    ) {

        if (currentID == destinationID) {
            return true;
        }

        if (currentID < 1 || currentID > MAX_POWERS) {
            return false;
        }

        int index = currentID - 1;

        if (visited[index]) {
            return false;
        }

        visited[index] = true;

        const PowerVertex* current = findVertex(graph, currentID);

        if (current == nullptr) {
            return false;
        }

        PowerEdge* edge = current->firstEdge;

        while (edge != nullptr) {

            if (hasPath(
                graph,
                edge->targetPowerID,
                destinationID,
                visited
            )) {
                return true;
            }

            edge = edge->next;
        }

        return false;
    }

    // DFS untuk mendeteksi cycle.
    bool detectCycleDFS(
        const PowerGraph& graph,
        int powerID,
        bool visited[MAX_POWERS],
        bool recursionStack[MAX_POWERS]
    ) {

        int index = powerID - 1;

        if (recursionStack[index]) {
            return true;
        }

        if (visited[index]) {
            return false;
        }

        visited[index] = true;
        recursionStack[index] = true;

        const PowerVertex* current = findVertex(graph, powerID);

        if (current == nullptr) {
            return false;
        }

        PowerEdge* edge = current->firstEdge;

        while (edge != nullptr) {

            if (detectCycleDFS(
                graph,
                edge->targetPowerID,
                visited,
                recursionStack
            )) {
                return true;
            }

            edge = edge->next;
        }

        recursionStack[index] = false;

        return false;
    }

    // Menampilkan nama tier.
    string getTierName(int tier) {

        switch (tier) {

            case 1:
                return "Basic";

            case 2:
                return "Intermediate";

            case 3:
                return "Advanced";

            default:
                return "Unknown";
        }
    }

    // DFS untuk menampilkan jalur dependency.
    void dfsVisit(
        const PowerGraph& graph,
        const PowerVertex* current,
        bool visited[MAX_POWERS]
    ) {

        if (current == nullptr) {
            return;
        }

        int index = current->powerID - 1;

        if (visited[index]) {
            return;
        }

        visited[index] = true;

        cout << "- [" << current->powerID << "] "
             << current->powerName << '\n';

        PowerEdge* edge = current->firstEdge;

        while (edge != nullptr) {

            const PowerVertex* target =
                findVertex(graph, edge->targetPowerID);

            dfsVisit(graph, target, visited);

            edge = edge->next;
        }
    }

}

// ==========================================
// INSERT POWER VERTEX
// ==========================================

bool insertPowerVertex(
    PowerGraph& graph,
    int powerID,
    const string& powerName,
    const string& category,
    int tier
) {

    // Validasi atribut.
    if (
        powerID < 1 ||
        powerID > MAX_POWERS ||
        powerName.empty() ||
        category.empty() ||
        tier < 1 ||
        tier > 3
    ) {
        return false;
    }

    // Memeriksa kapasitas.
    if (graph.vertexCount >= MAX_POWERS) {
        return false;
    }

    // Mencegah ID duplikat.
    if (findVertex(graph, powerID) != nullptr) {
        return false;
    }

    // Alokasi vertex baru.
    PowerVertex* newVertex = new (nothrow) PowerVertex{
        powerID,
        powerName,
        category,
        tier,
        nullptr,
        nullptr
    };

    if (newVertex == nullptr) {
        return false;
    }

    // Insert pada akhir daftar vertex.
    if (graph.head == nullptr) {

        graph.head = newVertex;
        graph.tail = newVertex;

    } else {

        graph.tail->next = newVertex;
        graph.tail = newVertex;

    }

    graph.vertexCount++;

    return true;
}

// ==========================================
// INSERT POWER EDGE
// ==========================================

bool insertPowerEdge(
    PowerGraph& graph,
    int sourcePowerID,
    int targetPowerID,
    int conditionGroup
) {

    PowerVertex* source = findPowerByID(graph, sourcePowerID);
    PowerVertex* target = findPowerByID(graph, targetPowerID);

    // Kedua vertex harus tersedia.
    if (source == nullptr || target == nullptr) {
        return false;
    }

    // Memeriksa ID dan kelompok.
    if (
        conditionGroup < 1 ||
        conditionGroup > MAX_POWERS
    ) {
        return false;
    }

    // Mencegah self-loop.
    if (sourcePowerID == targetPowerID) {
        return false;
    }

    // Mencegah edge duplikat.
    PowerEdge* current = source->firstEdge;

    while (current != nullptr) {

        if (current->targetPowerID == targetPowerID) {
            return false;
        }

        current = current->next;
    }

    // Mencegah terbentuknya cycle.
    // Jika target sudah memiliki jalur menuju source,
    // penambahan source -> target akan membentuk cycle.

    bool visited[MAX_POWERS]{};

    if (
        hasPath(
            graph,
            targetPowerID,
            sourcePowerID,
            visited
        )
    ) {
        return false;
    }

    // Alokasi edge baru.
    PowerEdge* newEdge = new (nothrow) PowerEdge{
        targetPowerID,
        conditionGroup,
        source->firstEdge
    };

    if (newEdge == nullptr) {
        return false;
    }

    source->firstEdge = newEdge;

    return true;
}

// ==========================================
// SEARCH POWER BY ID
// ==========================================

PowerVertex* findPowerByID(PowerGraph& graph, int powerID) {

    PowerVertex* current = graph.head;

    while (current != nullptr) {

        if (current->powerID == powerID) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// ==========================================
// SEARCH POWER BY NAME
// ==========================================

PowerVertex* findPowerByName(
    PowerGraph& graph,
    const string& name
) {

    string targetName = normalizeName(name);

    PowerVertex* current = graph.head;

    while (current != nullptr) {

        if (
            normalizeName(current->powerName) == targetName
        ) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// ==========================================
// INITIALIZE POWER GRAPH
// ==========================================

bool initializePowerGraph(PowerGraph& graph) {

    clearPowerGraph(graph);

    struct PowerDefinition {
        int id;
        const char* name;
        const char* category;
        int tier;
    };

    // 12 kemampuan yang digunakan dalam simulasi.
    const PowerDefinition powers[] = {

        {1, "Psionic Overload", "Offense", 1},

        {2, "Favourable Beginnings", "Utility", 1},

        {3, "Force Tunnel", "Mobility", 1},

        {4, "Concentrated Blast", "Offense", 1},

        {5, "Transfuse Health", "Support", 1},

        {6, "Ability Drain", "Offense", 2},

        {7, "Luck of the Far Realms", "Offense", 2},

        {8, "Repulsor", "Mobility", 2},

        {9, "Psionic Backlash", "Defense", 2},

        {10, "Shield of Thralls", "Defense", 2},

        {11, "Illithid Expertise", "Utility", 3},

        {12, "Fracture Psyche", "Control", 3}
    };

    // Memasukkan seluruh vertex.
    for (const PowerDefinition& power : powers) {

        if (!insertPowerVertex(
            graph,
            power.id,
            power.name,
            power.category,
            power.tier
        )) {

            clearPowerGraph(graph);
            return false;
        }
    }

    struct Dependency {
        int sourceID;
        int targetID;
        int groupID;
    };

    // Hubungan prerequisite.
    const Dependency dependencies[] = {

        // Psionic Overload -> Ability Drain
        {1, 6, 1},

        // Favourable Beginnings -> Luck of the Far Realms
        {2, 7, 1},

        // Force Tunnel -> Repulsor
        {3, 8, 1},

        // Concentrated Blast -> Psionic Backlash
        {4, 9, 1},

        // Transfuse Health -> Shield of Thralls
        {5, 10, 1},

        // Luck of the Far Realms -> Illithid Expertise
        {7, 11, 1},

        // Ability Drain -> Fracture Psyche
        {6, 12, 1},

        // Illithid Expertise -> Fracture Psyche
        {11, 12, 1}
    };

    // Memasukkan seluruh edge.
    for (const Dependency& dependency : dependencies) {

        if (!insertPowerEdge(
            graph,
            dependency.sourceID,
            dependency.targetID,
            dependency.groupID
        )) {

            clearPowerGraph(graph);
            return false;
        }
    }

    return validatePowerGraph(graph);
}

// ==========================================
// DISPLAY ALL POWERS
// ==========================================

void displayAllPowers(const PowerGraph& graph) {

    cout << "\n========== ILLITHID POWERS ==========\n";

    if (graph.head == nullptr) {
        cout << "Power Graph is empty.\n";
        return;
    }

    cout << left
         << setw(5) << "ID"
         << setw(30) << "Power Name"
         << setw(15) << "Category"
         << "Tier\n";

    cout << "------------------------------------------------------\n";

    const PowerVertex* current = graph.head;

    while (current != nullptr) {

        cout << left
             << setw(5) << current->powerID
             << setw(30) << current->powerName
             << setw(15) << current->category
             << getTierName(current->tier)
             << '\n';

        current = current->next;
    }

    cout << "------------------------------------------------------\n";
    cout << "Total Powers: " << graph.vertexCount << '\n';
    cout << "=====================================\n";
}

// ==========================================
// DISPLAY POWER DEPENDENCIES
// ==========================================

void displayPowerDependencies(
    const PowerGraph& graph,
    int targetPowerID
) {

    const PowerVertex* target =
        findVertex(graph, targetPowerID);

    if (target == nullptr) {
        cout << "Power not found.\n";
        return;
    }

    cout << "\n========== POWER DEPENDENCIES ==========\n";
    cout << "Power: " << target->powerName << '\n';

    bool groupExists[MAX_POWERS + 1]{};

    // Mencari semua kelompok prerequisite.
    const PowerVertex* source = graph.head;

    while (source != nullptr) {

        PowerEdge* edge = source->firstEdge;

        while (edge != nullptr) {

            if (edge->targetPowerID == targetPowerID) {
                groupExists[edge->conditionGroup] = true;
            }

            edge = edge->next;
        }

        source = source->next;
    }

    bool hasPrerequisite = false;

    for (int group = 1; group <= MAX_POWERS; group++) {

        if (groupExists[group]) {
            hasPrerequisite = true;
            break;
        }
    }

    if (!hasPrerequisite) {

        cout << "Prerequisite: None (Basic Power)\n";

    } else {

        cout << "Prerequisite Groups:\n";

        for (int group = 1; group <= MAX_POWERS; group++) {

            if (!groupExists[group]) {
                continue;
            }

            cout << "Group " << group << ": ";

            bool first = true;

            source = graph.head;

            while (source != nullptr) {

                PowerEdge* edge = source->firstEdge;

                while (edge != nullptr) {

                    if (
                        edge->targetPowerID == targetPowerID &&
                        edge->conditionGroup == group
                    ) {

                        if (!first) {
                            cout << " OR ";
                        }

                        cout << source->powerName;

                        first = false;
                    }

                    edge = edge->next;
                }

                source = source->next;
            }

            cout << '\n';
        }

        cout << "\nLogic:\n";
        cout << "- OR: Salah satu prerequisite dalam satu group.\n";
        cout << "- AND: Seluruh prerequisite group harus terpenuhi.\n";
    }

    cout << "========================================\n";
}

// ==========================================
// DISPLAY GRAPH USING DFS
// ==========================================

void displayPowerGraphDFS(
    const PowerGraph& graph,
    int startPowerID
) {

    const PowerVertex* start =
        findVertex(graph, startPowerID);

    if (start == nullptr) {

        cout << "Starting power not found.\n";
        return;
    }

    bool visited[MAX_POWERS]{};

    cout << "\n========== POWER GRAPH DFS ==========\n";
    cout << "Starting Point: " << start->powerName << '\n';

    dfsVisit(graph, start, visited);

    cout << "=====================================\n";
}

// ==========================================
// VALIDATE POWER GRAPH
// ==========================================

bool validatePowerGraph(const PowerGraph& graph) {

    int actualCount = 0;

    const PowerVertex* current = graph.head;

    const PowerVertex* lastVertex = nullptr;

    // Memeriksa seluruh vertex.
    while (current != nullptr) {

        actualCount++;

        if (actualCount > MAX_POWERS) {
            return false;
        }

        if (
            current->powerID < 1 ||
            current->powerID > MAX_POWERS ||
            current->powerName.empty() ||
            current->category.empty() ||
            current->tier < 1 ||
            current->tier > 3
        ) {
            return false;
        }

        // Memeriksa ID duplikat.
        const PowerVertex* otherVertex = current->next;

        while (otherVertex != nullptr) {

            if (current->powerID == otherVertex->powerID) {
                return false;
            }

            otherVertex = otherVertex->next;
        }

        // Memeriksa seluruh edge.
        PowerEdge* edge = current->firstEdge;

        while (edge != nullptr) {

            if (
                edge->targetPowerID < 1 ||
                edge->targetPowerID > MAX_POWERS ||
                edge->conditionGroup < 1 ||
                edge->conditionGroup > MAX_POWERS ||
                edge->targetPowerID == current->powerID
            ) {
                return false;
            }

            if (findVertex(graph, edge->targetPowerID) == nullptr) {
                return false;
            }

            // Memeriksa edge duplikat.
            PowerEdge* otherEdge = edge->next;

            while (otherEdge != nullptr) {

                if (edge->targetPowerID == otherEdge->targetPowerID) {
                    return false;
                }

                otherEdge = otherEdge->next;
            }

            edge = edge->next;
        }

        lastVertex = current;
        current = current->next;
    }

    // Memeriksa jumlah vertex.
    if (actualCount != graph.vertexCount) {
        return false;
    }

    if (
        (graph.head == nullptr) !=
        (graph.tail == nullptr)
    ) {
        return false;
    }

    if (lastVertex != graph.tail) {
        return false;
    }

    if (graph.tail != nullptr && graph.tail->next != nullptr) {
        return false;
    }

    // Memeriksa cycle pada Graph.
    bool visited[MAX_POWERS]{};
    bool recursionStack[MAX_POWERS]{};

    current = graph.head;

    while (current != nullptr) {

        if (!visited[current->powerID - 1]) {

            if (detectCycleDFS(
                graph,
                current->powerID,
                visited,
                recursionStack
            )) {
                return false;
            }
        }

        current = current->next;
    }

    return true;
}

// ==========================================
// CLEAR POWER GRAPH
// ==========================================

void clearPowerGraph(PowerGraph& graph) {

    PowerVertex* currentVertex = graph.head;

    while (currentVertex != nullptr) {

        PowerVertex* nextVertex = currentVertex->next;

        // Menghapus seluruh edge pada vertex.
        PowerEdge* currentEdge = currentVertex->firstEdge;

        while (currentEdge != nullptr) {

            PowerEdge* nextEdge = currentEdge->next;

            delete currentEdge;

            currentEdge = nextEdge;
        }

        // Menghapus vertex.
        delete currentVertex;

        currentVertex = nextVertex;
    }

    graph.head = nullptr;
    graph.tail = nullptr;
    graph.vertexCount = 0;
}
