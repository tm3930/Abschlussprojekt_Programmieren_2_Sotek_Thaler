#include "mesh.h"
#include <cmath>
#include <iostream>

void create_springs(TopMesh& mesh, int amount_nodes_x, int amount_nodes_z){ 
    mesh.springs.clear();
    
    int amount_springs_horizontal = (amount_nodes_x - 1) *  amount_nodes_z;
    int amount_springs_vertical = amount_nodes_x * (amount_nodes_z - 1);
    int amount_springs_diagonal = (amount_nodes_x -1) * (amount_nodes_z - 1);
    mesh.springs.resize(amount_springs_horizontal + amount_springs_vertical + amount_springs_diagonal * 2);


    auto create_spring = [&mesh](int a, int b) -> Spring {
        const Node& n_a = mesh.nodes[a];
        const Node& n_b = mesh.nodes[b];

        double dx = n_b.x - n_a.x;
        double dz = n_b.z - n_a.z;
        double L = std::sqrt(dx * dx + dz * dz);
                
        Spring s;
        s.node_a = n_a.id;
        s.node_b = n_b.id;
        s.length = L;
        s.k = (L > 0.0) ? (1.0 / L) : 0.0;
        s.active = n_a.active && n_b.active && (L > 0.0);
        return s;
    };

        
    for(int z = 0; z < amount_nodes_z; z++){
        for(int x = 0; x < amount_nodes_x; x++){

            int pos = z * amount_nodes_x + x;
            bool last_row = (z == amount_nodes_z - 1); // true wenn es die letzte Reihe ist
            bool last_column = (x == amount_nodes_x - 1); // true wenn es die letzte Spalte ist

            // erstellen der horizontalen Federn:
            if(!last_column){
                mesh.springs[pos - z] = create_spring(pos, pos + 1);
            }

            // erstellen der vertikalen Federn:
            if(!last_row){
                mesh.springs[pos + amount_springs_horizontal] = create_spring(pos, pos + amount_nodes_x);
            }

            // erstellen der diagonalen Federn nach rechts unten:
            if(!last_column && !last_row){
                mesh.springs[pos - z + amount_springs_horizontal + amount_springs_vertical] = create_spring(pos, pos + amount_nodes_x + 1);
            }

            // erstellen der diagonalen Federn nach links unten:
            if(!last_row && x > 0){
                mesh.springs[pos - 1 - z + amount_springs_horizontal + amount_springs_vertical + amount_springs_diagonal] = create_spring(pos, pos + amount_nodes_x -1);
            };
        };
    }; 
};

void test_case_create_mesh(){
    TopMesh mesh;

    // erstellt ein Rechteck mit folgenden Maßen:
    int length_x = 10;
    int length_z = 3;

    mesh.nodes.reserve(length_x * length_z);

    for (int z = 0; z < length_z; z++){
        for (int x = 0; x < length_x; x++){
            Node n;
            n.id = z*length_x + x;
            n.x = x;
            n.z = z;
            n.active = true;

            mesh.nodes.push_back(n);
        };
    };

    create_springs(mesh, length_x, length_z);

    std::cout << "Nodes:   " << mesh.nodes.size() << " (erwartet: 30)\n";
    std::cout << "Springs: " << mesh.springs.size() << " (erwartet: 83)\n";

};