#pragma once

#include <vector>

struct Node{
    // eindeutige ID, mit welcher die Node erkannt werden kann
    int id = -1;

    // Position in der Fläche durch x und z
    double x = 0.0;
    double z = 0.0;

    // Randbedingungen (Fest- & Loslager)
    bool fixed_x = false;
    bool fixed_z = false;

    // Externe Kräfte
    double fx = 0.0;
    double fz = 0.0;

    // wurde der Punkt bereits wegoptimiert / nicht angelegt:
    bool active = false;

    // gespeicherte Dehnungsenergie (für die Optimierung relevant):
    double energy = 0.0;
};

struct Spring{
    // Knotenpunkte welche durch die Feder verbunden werden
    int node_a = -1;
    int node_b = -1;

    // Federsteifigkeit:
    double k = 1.0;

    // Länge der Feder:
    double length = 1.0;

    // wurde die Feder bereits wegoptimiert / nicht angelegt:
    bool active = false;

    // gespeicherte Dehnungsenergie (für die Optimierung relevant):
    double energy = 0.0;
};

struct TopMesh{
    std::vector<Node> nodes;
    std::vector<Spring> springs;
};

void create_springs(TopMesh& mesh, int amount_nodes_x, int amount_nodes_z);

void test_case_create_mesh();
