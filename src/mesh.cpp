#include "mesh.h"
#include <iostream>

void create_springs(Mesh& mesh, int amount_nodes_x, int amount_nodes_z){ 
    mesh.springs.clear();
    
    int amount_springs_horizontal = (amount_nodes_x - 1) *  amount_nodes_z;
    int amount_springs_vertical = amount_nodes_x * (amount_nodes_z - 1);
    int amount_springs_diagonal = (amount_nodes_x -1) * (amount_nodes_z - 1);
    mesh.springs.resize(amount_springs_horizontal + amount_springs_vertical + amount_springs_diagonal * 2);

    auto create_spring = [&mesh](int node_a, int node_b, bool active) -> Spring {
        Spring s;
        s.node_a = node_a;
        s.node_b = node_b;
        s.active = active;
        return s;
    };

        
    for(int z = 0; z < amount_nodes_z; z++){
        for(int x = 0; x < amount_nodes_x; x++){

            int pos = z * amount_nodes_x + x;
            bool last_row = z == (amount_nodes_z - 1); // true wenn es die letzte Reihe ist
            bool last_column = x == (amount_nodes_x - 1); // true wenn es die letzte Spalte ist

            int id_pos = mesh.nodes[pos].id;
            int id_next = -1, id_down = -1, id_diagonal_right = -1, id_diagonal_left = -1;
            if(!last_column) id_next = mesh.nodes[pos + 1].id;
            if(!last_row) id_down = mesh.nodes[pos + amount_nodes_x].id;
            if(!last_column && !last_row) id_diagonal_right = mesh.nodes[pos + amount_nodes_x + 1].id;
            if(x > 0 && !last_row) id_diagonal_left = mesh.nodes[pos + amount_nodes_x - 1].id;

            // erstellen der Springs wenn der Knoten nicht aktiv ist
            if(!mesh.nodes[pos].active){
                if(!last_column) mesh.springs[pos - z] = create_spring(id_pos, id_next, false);
                if(!last_row) mesh.springs[pos + amount_springs_horizontal] = create_spring(id_pos, id_down, false);
                if(!last_column && !last_row){
                    mesh.springs[pos - z + amount_springs_horizontal + amount_springs_vertical] =  create_spring(id_pos, id_diagonal_right, false);
                };
                if(!last_row && x > 0){
                    mesh.springs[pos - 1 - z + amount_springs_horizontal + amount_springs_vertical + amount_springs_diagonal] = create_spring(id_pos, id_diagonal_left, false);
                };
                continue;
            };

            // erstellen der horizontalen Federn:
            if(!last_column){
                bool is_active = mesh.nodes[pos + 1].active;
                mesh.springs[pos - z] = create_spring(id_pos, id_next, is_active);
            };

            // erstellen der vertikalen Federn:
            if(!last_row){
                bool is_active = mesh.nodes[pos + amount_nodes_x].active;
                mesh.springs[pos + amount_springs_horizontal] = create_spring(id_pos, id_down, is_active);
            };

            // erstellen der diagonalen Federn nach rechts unten:
            if(!last_column && !last_row){
                bool is_active = mesh.nodes[pos + amount_nodes_x + 1].active; 
                mesh.springs[pos - z + amount_springs_horizontal + amount_springs_vertical] =  create_spring(id_pos, id_diagonal_right, is_active);
            };

            // erstellen der diagonalen Federn nach links unten:
            if(!last_row && x > 0){
                bool is_active = mesh.nodes[pos + amount_nodes_x - 1].active;
                mesh.springs[pos - 1 - z + amount_springs_horizontal + amount_springs_vertical + amount_springs_diagonal] = create_spring(id_pos, id_diagonal_left, is_active);
            };
        };
    }; 
};

void test_case_create_mesh(){
    Mesh mesh;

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