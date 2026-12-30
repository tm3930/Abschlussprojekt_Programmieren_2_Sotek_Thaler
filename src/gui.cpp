#include "gui.h"

#include "mcigraph.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

void Gui::set_deform_scale(double scale){
    // Fehlerbehandlung: negativer Skalierungsfaktor macht keinen Sinn
    if (scale < 0.0) {
        throw std::invalid_argument("deform_scale darf nicht negativ sein.");
    }
    _deform_scale = scale;
}

int Gui::get_menu_bar_height() const{
    return static_cast<int>(get_screen_height() * 0.2);
}

int Gui::get_status_bar_height() const{
    return 40;
}

int Gui::get_clicked_tab() const{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        return -1;
    }

    Vector2 mouse = GetMousePosition();
    int width_bar = get_screen_width();
    int height_bar = get_menu_bar_height();

    // checken ob überhaupt in der oberen Leiste geklickt wurde
    if (mouse.y < 0.0f || mouse.y > static_cast<float>(height_bar)){
        return -1;
    }
    if (mouse.x < 0.0f || mouse.x > static_cast<float>(width_bar)){
        return -1;
    }

    // Breite ist in 3 gleich große Tabs aufgeteilt
    int tab = static_cast<int>(mouse.x / (width_bar / 3.0));
    if (tab > 2){
        tab = 2;
    }
    return tab;
}


void Gui::load_menu_bar(int active_tab) const{
    int width_bar = get_screen_width();
    int height_bar = get_menu_bar_height();
    int tab_width = width_bar / 3;

    // Hintergrund der Menüleiste
    draw_rect(0, 0, width_bar, height_bar, false, 211, 211, 211);

    // aktiven Tab etwas dunkler hervorheben
    if (active_tab >= 0 && active_tab <= 2) {
        draw_rect(active_tab * tab_width, 0, tab_width, height_bar, false, 185, 195, 210);
    }

    // Trennlinien
    draw_line(0, height_bar, width_bar, height_bar, 0, 0, 0);
    draw_line(tab_width, 0, tab_width, height_bar, 0, 0, 0);
    draw_line(tab_width * 2, 0, tab_width * 2, height_bar, 0, 0, 0);

    std::vector<const char*> labels = { "Example Case", "Visualization", "Settings" };
    int font_size = 24;

    // Beschriftung mittig in jedem Tab zeichnen
    for (int i = 0; i < static_cast<int>(labels.size()); i++){
        int text_width = MeasureText(labels[i], font_size);
        int x = i * tab_width + tab_width / 2 - text_width / 2;
        int y = height_bar / 2 - font_size / 2;
        draw_text(labels[i], x, y, font_size, 0, 0, 0);
    }
}

void Gui::load_example_start_page() const{
    int width_page = get_screen_width();
    int height_bar = get_menu_bar_height();
    int height_page = get_screen_height() - height_bar;

    int font_size = 24;
    int line_space = 12;

    std::vector<const char*> explanation_text = {
        "Welcome to our site!",
        "This example shows you how our topology optimization works.",
        "You can visualize a structure (in our case, a cantilever beam",
        "fixed on the left side with a downward force on the bottom right).",
        "To start the simulation, please press 'S'."
    };

    // gesamten Textblock vertikal und horizontal zentrieren
    int count = static_cast<int>(explanation_text.size());
    int height_text = count * font_size + (count - 1) * line_space;
    int height_start_text = height_bar + (height_page - height_text) / 2;

    for (int i = 0; i < count; i++){
        int width_text = MeasureText(explanation_text[i], font_size);
        int x = (width_page - width_text) / 2;
        int y = height_start_text + i * (font_size + line_space);

        draw_text(explanation_text[i], x, y, font_size, 0, 0, 0);
    }
}


void Gui::load_settings_page() const{
    int width_page = get_screen_width();
    int height_bar = get_menu_bar_height();
    int height_page = get_screen_height() - height_bar;

    // Platzhalter
    const char* text = "Einstellungen müssen noch implementiert werden";
    int font_size = 24;
    int x = (width_page - MeasureText(text, font_size)) / 2;
    int y = height_bar + (height_page - font_size) / 2;
    draw_text(text, x, y, font_size, 80, 80, 80);
}


void Gui::load_optimization_start_page() const{
    int width_page = get_screen_width();
    int height_bar = get_menu_bar_height();
    int height_page = get_screen_height() - height_bar;

    // Platzhalter
    const char* text = "muss noch implementiert werden, S zum starten";
    int font_size = 24;
    int x = (width_page - MeasureText(text, font_size)) / 2;
    int y = height_bar + (height_page - font_size) / 2;
    draw_text(text, x, y, font_size, 0, 0, 0);
}

void Gui::draw_support(int sx, int sy, bool fix_x, bool fix_z) const{
    const int r = 0;
    const int g = 140;
    const int b = 0;

    if(fix_x && fix_z){
        // Festlager: Dreieck mit Schraffur darunter
        draw_line(sx, sy, sx - 8, sy + 12, r, g, b);
        draw_line(sx, sy, sx + 8, sy + 12, r, g, b);
        draw_line(sx - 11, sy + 12, sx + 11, sy + 12, r, g, b);

        draw_line(sx - 7, sy + 12, sx - 10, sy + 16, r, g, b);
        draw_line(sx, sy + 12, sx - 3, sy + 16, r, g, b);
        draw_line(sx + 7, sy + 12, sx + 4, sy + 16, r, g, b);
    }else if(fix_z){
        // Loslager (in z blockiert, in x verschiebbar)
        draw_line(sx, sy, sx - 8, sy + 12, r, g, b);
        draw_line(sx, sy, sx + 8, sy + 12, r, g, b);
        draw_line(sx - 8, sy + 12, sx + 8, sy + 12, r, g, b);

        draw_circle(sx - 4, sy + 15, 2, true, r, g, b);
        draw_circle(sx + 4, sy + 15, 2, true, r, g, b);
        draw_line(sx - 11, sy + 18, sx + 11, sy + 18, r, g, b);
    } else if (fix_x) {
        // Loslager (in x blockiert, in z verschiebbar)
        draw_line(sx, sy, sx - 12, sy - 8, r, g, b);
        draw_line(sx, sy, sx - 12, sy + 8, r, g, b);
        draw_line(sx - 12, sy - 8, sx - 12, sy + 8, r, g, b);

        draw_circle(sx - 15, sy - 4, 2, true, r, g, b);
        draw_circle(sx - 15, sy + 4, 2, true, r, g, b);
        draw_line(sx - 18, sy - 11, sx - 18, sy + 11, r, g, b);
    }
}

void Gui::draw_force_arrow(int sx, int sy, double fx, double fz) const{
    double len = std::sqrt(fx * fx + fz * fz);
    if (len <= 0.0) {
        return;
    }

    // Richtung normieren
    double dx = fx / len;
    double dz = fz / len;

    int arrow_len = 36;
    int head_len = 10;

    int end_x = sx + static_cast<int>(dx * arrow_len);
    int end_z = sy + static_cast<int>(dz * arrow_len);

    draw_line(sx, sy, end_x, end_z, 220, 0, 0);

    // Normalvektor für die beiden Striche von der Pfeilspitze
    double px = -dz;
    double pz = dx;

    int left_x  = end_x - static_cast<int>(dx * head_len + px * (head_len * 0.5));
    int left_z  = end_z - static_cast<int>(dz * head_len + pz * (head_len * 0.5));
    int right_x = end_x - static_cast<int>(dx * head_len - px * (head_len * 0.5));
    int right_z = end_z - static_cast<int>(dz * head_len - pz * (head_len * 0.5));

    draw_line(end_x, end_z, left_x, left_z, 220, 0, 0);
    draw_line(end_x, end_z, right_x, right_z, 220, 0, 0);
}

void Gui::draw_mesh(const TopMesh& mesh, const ComputeVector& u, int target_mass) const{
    const std::vector<Node>& nodes = mesh.get_nodes();
    const std::vector<Spring>& springs = mesh.get_springs();

    if (nodes.empty()) {
        return;
    }

    int width_page = get_screen_width();
    int height_bar = get_menu_bar_height();
    int height_page = get_screen_height() - height_bar;

    // Bounding Box vom Mesh bestimmen
    double min_x = nodes[0].get_x();
    double max_x = nodes[0].get_x();
    double min_z = nodes[0].get_z();
    double max_z = nodes[0].get_z();

    for (const Node& n : nodes) {
        min_x = std::min(min_x, n.get_x());
        max_x = std::max(max_x, n.get_x());
        min_z = std::min(min_z, n.get_z());
        max_z = std::max(max_z, n.get_z());
    }

    // Skalierung und Offset berechnen, damit das Mesh schön mittig mit Rand ins Fenster passt
    int padding = 80;
    double span_x = std::max(1.0, max_x - min_x);
    double span_z = std::max(1.0, max_z - min_z);

    double scale_x = (width_page - 2.0 * padding) / span_x;
    double scale_z = (height_page - 2.0 * padding) / span_z;
    double scale = std::min(scale_x, scale_z);

    double offset_x = (width_page - span_x * scale) / 2.0 - min_x * scale;
    double offset_y = height_bar + (height_page - span_z * scale) / 2.0 - min_z * scale;

    // Prüfen, ob u zum Mesh passt, und die größte Verschiebung bestimmen
    bool has_u = (u.size() == 2 * static_cast<int>(nodes.size())) && u.allFinite();
    double max_u = 0.0;
    if (has_u) {
        for (const Node& n : nodes) {
            if (!n.is_active()) {
                continue;
            }
            double ux = u(2 * n.get_id());
            double uz = u(2 * n.get_id() + 1);
            double mag = std::sqrt(ux * ux + uz * uz);
            if (mag > max_u) {
                max_u = mag;
            }
        }
    }

    // Verformung auf 8 % der Bauraum-Länge skalieren
    double deform_factor = 0.0;
    if (_show_deformation && has_u && max_u > 1e-12) {
        double ref_span = std::max(span_x, span_z);
        deform_factor = (0.08 * ref_span / max_u) * _deform_scale;
    }

    // kleine Lambdas für die Umrechnung auf Bildschirmkoordinaten
    auto to_screen_x = [&](double x) { return static_cast<int>(offset_x + x * scale); };
    auto to_screen_y = [&](double z) { return static_cast<int>(offset_y + z * scale); };

    auto draw_pos_x = [&](const Node& n){
        double disp = (deform_factor > 0.0) ? u(2 * n.get_id()) * deform_factor : 0.0;
        return to_screen_x(n.get_x() + disp);
    };
    auto draw_pos_y = [&](const Node& n){
        double disp = (deform_factor > 0.0) ? u(2 * n.get_id() + 1) * deform_factor : 0.0;
        return to_screen_y(n.get_z() + disp);
    };

    // Unverformte Ausgangslage schwach grau im Hintergrund zeichnen
    if (deform_factor > 0.0){
        for (const Spring& s : springs){
            if (!s.is_active()){
                continue;
            }
            const Node& a = mesh.get_node(s.get_node_a());
            const Node& b = mesh.get_node(s.get_node_b());

            draw_line(
                to_screen_x(a.get_x()), to_screen_y(a.get_z()),
                to_screen_x(b.get_x()), to_screen_y(b.get_z()),
                195, 195, 195
            );
        }
    }

    // Aktive verformtes Mesh zeichnen
    for (const Spring& s : springs){
        if (!s.is_active()){
            continue;
        }

        const Node& a = mesh.get_node(s.get_node_a());
        const Node& b = mesh.get_node(s.get_node_b());

        draw_line(draw_pos_x(a), draw_pos_y(a), draw_pos_x(b), draw_pos_y(b), 0, 0, 0);
    }

    // Knoten, Lager und Kräfte zeichnen
    int node_radius = (scale < 25.0) ? 2 : 3;
    for (const Node& n : nodes) {
        if (!n.is_active()) {
            continue;
        }

        int sx = draw_pos_x(n);
        int sy = draw_pos_y(n);

        if (n.is_fixed()) {
            draw_support(sx, sy, n.is_fixed_x(), n.is_fixed_z());
            draw_circle(sx, sy, node_radius + 1, false, 0, 140, 0);
        } else {
            draw_circle(sx, sy, node_radius, false, 50, 50, 50);
        }

        if (n.has_load()) {
            draw_force_arrow(sx, sy, n.get_fx(), n.get_fz());
            draw_circle(sx, sy, node_radius + 1, false, 220, 0, 0);
        }
    }
}
