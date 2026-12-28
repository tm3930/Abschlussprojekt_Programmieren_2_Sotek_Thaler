#include "gui.h"
#include "mesh.h"
#include <mcigraph.hpp>
#include <algorithm>
#include <vector>

void load_menu_bar(){
    const int width_bar = get_screen_width();
    const int height_bar = get_screen_height() * 0.2;

    draw_rect(0, 0, width_bar, height_bar, false, 211, 211, 211);
    draw_line(0, height_bar, width_bar, height_bar, 0, 0, 0);

    draw_line(width_bar / 3, 0, width_bar / 3, height_bar, 0, 0, 0);
    draw_line(width_bar * 2 / 3, 0, width_bar * 2 / 3, height_bar, 0, 0, 0);

    
    const char* tab_0 = "Example Case";
    int font_size = 24;

    draw_text(tab_0, width_bar / 6 - MeasureText(tab_0, font_size) / 2, height_bar / 2 - font_size / 2, font_size, 0, 0, 0);
}

void load_example_start_page(){
    
    const int width_page = get_screen_width();
    const int height_page = get_screen_height() * 0.8;
    const int height_bar = height_page * 0.25;

    const int font_size = 24;
    const int line_space = 12;
    
    std::vector<const char*> explenation_text = {
        "Welcome to our site!",
        "This example shows you how our topology optimization works.",
        "You can visualize a structure (in our case, a cantilever beam",
        "fixed on the left side with a downward force on the bottom right).",
        "To start the simulation, please press 'S'."
    };

    int height_text = explenation_text.size() * font_size + (explenation_text.size() - 1) * line_space;
    int height_start_text = height_bar + (height_page - height_text) / 2;

    for (size_t i = 0; i < explenation_text.size(); i++){
        int width_text = MeasureText(explenation_text[i], font_size);
        int x = (width_page - width_text) / 2;
        int y = height_start_text + i * (font_size + line_space);

        draw_text(explenation_text[i], x, y, font_size, 0, 0, 0);
    }

   
}

void load_settings_page(){

}

void load_optimization_start_page(){

}

void draw_mesh(const TopMesh& mesh) {
    if (mesh.nodes.empty()) return;

    const int width_page = get_screen_width();
    const int height_bar = get_screen_height() * 0.2;
    const int height_page = height_bar * 4;

    double min_x = mesh.nodes[0].x, max_x = mesh.nodes[0].x;
    double min_z = mesh.nodes[0].z, max_z = mesh.nodes[0].z;
    for (const Node& n : mesh.nodes) {
        min_x = std::min(min_x, n.x);
        max_x = std::max(max_x, n.x);
        min_z = std::min(min_z, n.z);
        max_z = std::max(max_z, n.z);
    }

    double max_energy = 1e-12; 
    for (const Spring& s : mesh.springs) {
        if (s.active && s.energy > max_energy) {
            max_energy = s.energy;
        }
    }

    const int padding = 80;
    double span_x = std::max(1.0, max_x - min_x);
    double span_z = std::max(1.0, max_z - min_z);

    double scale_x = (width_page - 2.0 * padding) / span_x;
    double scale_z = (height_page - 2.0 * padding) / span_z;
    double scale = std::min(scale_x, scale_z);

    double offset_x = (width_page - span_x * scale) / 2.0 - min_x * scale;
    double offset_y = height_bar + (height_page - span_z * scale) / 2.0 - min_z * scale;

    auto to_screen_x = [&](double x) { return static_cast<int>(offset_x + x * scale); };
    auto to_screen_y = [&](double z) { return static_cast<int>(offset_y + z * scale); };


    for (const Spring& s : mesh.springs) {
        if (!s.active) continue;

        const Node& a = mesh.nodes[s.node_a];
        const Node& b = mesh.nodes[s.node_b];

        double ratio = std::min(1.0, s.energy / max_energy);
        int r = static_cast<int>(40 + 215 * ratio);
        int g = static_cast<int>(40 * (1.0 - ratio));
        int bl = static_cast<int>(180 * (1.0 - ratio));

        draw_line(
            to_screen_x(a.x), to_screen_y(a.z),
            to_screen_x(b.x), to_screen_y(b.z),
            r, g, bl
        );
    }

    for (const Node& n : mesh.nodes) {
        if (!n.active) continue;
        
        int sx = to_screen_x(n.x);
        int sy = to_screen_y(n.z);

        if (n.fixed_x || n.fixed_z) {
            draw_circle(sx, sy, 6, false, 0, 150, 0);   
        } else if (n.fx != 0.0 || n.fz != 0.0) {
            draw_circle(sx, sy, 6, false, 220, 0, 0);   
        } else {
            draw_circle(sx, sy, 3, false, 50, 50, 50);  
        }
    }
}