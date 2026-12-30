#include "gui.h"
#include "mesh.h"
#include "optimizer.h"

#include "mcigraph.hpp"

#include <exception>
#include <iostream>

// einfaches Test-Mesh aufbauen: links fest eingespannt, rechts unten eine Kraft nach unten
void setup_test_case(TopMesh& mesh) {
    int width = 10;
    int height = 3;

    mesh.init_grid(width, height);

    for (int z = 0; z < height; z++) {
        mesh.set_fixed(0, z, true, true);
    }

    mesh.set_load(width - 1, height - 1, 0.0, 10.0);
}

// lädt den passenden Fall je nach ausgewähltem Tab und rechnet direkt einmal durch
void load_case(int tab, TopMesh& mesh, Optimizer& optimizer, int& target_mass, double mass_reduction_factor){
    if (tab == 0) {
        setup_test_case(mesh);
    } else if (tab == 1) {
        return;
    } else {
        return;
    }

    optimizer.reset();
    target_mass = static_cast<int>(mesh.get_active_mass() * mass_reduction_factor);
    optimizer.evaluate(mesh);
}


int main(){
    TopMesh mesh;
    Optimizer optimizer(0.05);
    Gui gui;

    int active_tab = 0;
    int target_mass = 0;
    double mass_reduction_factor = 0.5;

    bool show_mesh_view = false; // Tab 0 startet auf der Erklärseite
    bool sim_running = false;
    double step_timer = 0.0;
    double step_interval = 0.25; // Sekunden pro Optimierungsschritt

    load_case(active_tab, mesh, optimizer, target_mass, mass_reduction_factor);

    while (running()){
        // Tab-Wechsel per Mausklick in der Menueleiste
        int clicked_tab = gui.get_clicked_tab();
        if (clicked_tab != -1 && clicked_tab != active_tab){
            active_tab = clicked_tab;
            sim_running = false; // Simulation pausieren wenn man den Tab verlässt
            step_timer = 0.0;

            if (active_tab == 0){
                show_mesh_view = false;
                load_case(active_tab, mesh, optimizer, target_mass, mass_reduction_factor);
            }
        }

        // Tastatursteuerung auf den Simulations-Tabs
        if (active_tab == 0){
            if (IsKeyPressed(KEY_S)){
                show_mesh_view = true;
                sim_running = true;
                step_timer = 0.0;
            }

            // Automatischer Schritt per Timer
            if (sim_running){
                step_timer += get_delta_time();
                if (step_timer >= step_interval){
                    step_timer = 0.0;
                    if (!optimizer.optimize_step(mesh, target_mass)){
                        sim_running = false;
                    }
                }
            }
        }

        // Zeichnen
        begin_drawing();
        gui.load_menu_bar(active_tab);

        if (active_tab == 0){
            if (!show_mesh_view){
                gui.load_example_start_page();
            } else {
                gui.draw_mesh(mesh, optimizer.get_displacements(), target_mass);
            }
        } else if (active_tab == 1){
            gui.load_optimization_start_page();
        } else {
            gui.load_settings_page();
        }

        end_drawing();
    }

    return 0;
}
