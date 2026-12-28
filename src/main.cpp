#include "solver.h"
#include "mesh.h"
#include "mcigraph.hpp"
#include "gui.h"
#include "optimizer.h"
#include <iostream>

void test_case(){
    TopMesh mesh;

    int length_x = 10;
    int length_z = 3;

    mesh.nodes.reserve(length_x * length_z);

    for (int z = 0; z < length_z; ++z) {
        for (int x = 0; x < length_x; ++x) {
            Node n;
            n.id = z * length_x + x;
            n.x = static_cast<double>(x);
            n.z = static_cast<double>(z);
            n.active = true;

            // Linke Seite fest einspannen 
            if (x == 0) {
                n.fixed_x = true;
                n.fixed_z = true;
            }

            // Kraft am Knoten rechts unten zieht nach unten
            if (x == length_x - 1 && z == length_z - 1) {
                n.fz = 10.0; 
            }

            mesh.nodes.push_back(n);
        }
    }

    create_springs(mesh, length_x, length_z);

    std::cout << "Nodes:   " << mesh.nodes.size() << " (erwartet: 30)\n";
    std::cout << "Springs: " << mesh.springs.size() << " (erwartet: 83)\n\n";

    ComputeVector u = solve_mesh(mesh);

    std::cout << "Lager #0: " << u(0) << ", " << u(1) << "\n";
    std::cout << "Kraft #29: " << u(length_x * length_z * 2 -2) << ", " << u(length_x * length_z * 2 - 1) << "\n";
}

/*
int main(){
    std::cout << "Horizontal test case:\n" << std::endl;
    test_case_horizontal();

    std::cout << std::endl;

    std::cout << "Diagonal test case:\n" << std::endl;
    test_case_diagonal();

    std::cout << "creating mesh test case:\n" << std::endl;
    test_case_create_mesh();

    std::cout << "Test Case:\n" << std::endl;
    test_case();


}
*/

int main(){
    bool sim_started = false;
    TopMesh mesh;

    int length_x = 10;
    int length_z = 3;

    // Mesh einmal vorbereiten
    for (int z = 0; z < length_z; ++z) {
        for (int x = 0; x < length_x; ++x) {
            Node n;
            n.id = z * length_x + x;
            n.x = static_cast<double>(x);
            n.z = static_cast<double>(z);
            n.active = true;

            if (x == 0) {
                n.fixed_x = true;
                n.fixed_z = true;
            }
            if (x == length_x - 1 && z == length_z - 1) {
                n.fz = 10.0;
            }

            mesh.nodes.push_back(n);
        }
    }
    create_springs(mesh, length_x, length_z);

    int target_mass = static_cast<int>(mesh.nodes.size() * 0.5);

    while(running()){
        if (was_pressed(KEY_S)) {
            sim_started = true;
        }

        begin_drawing();
        load_menu_bar();

        if (!sim_started) {
            load_example_start_page();
        } else {
            optimize_step(mesh, 0.05, target_mass);
            draw_mesh(mesh);
        }

        end_drawing();
    }
}