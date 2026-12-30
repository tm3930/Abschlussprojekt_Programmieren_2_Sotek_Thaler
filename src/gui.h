// Header für die GUI: zeichnet das Mesh, die Lager, Kräfte und die einzelnen Tabs

#pragma once

#include "mesh.h"
#include "solver.h"

class Gui{
    private:
        // Verformung angezeigen oder nicht
        bool _show_deformation = true;
        // Skalierungsfaktor, damit man kleine Verschiebungen besser sieht
        double _deform_scale = 1.0;

        // Hilfsfunktionen für die Höhen der Balken oben und unten
        int get_menu_bar_height() const;
        int get_status_bar_height() const;

        // Zeichenfunktionen für die einzelnen Elemente
        void draw_support(int sx, int sy, bool fix_x, bool fix_z) const;
        void draw_force_arrow(int sx, int sy, double fx, double fz) const;

    public:
        Gui() = default;

        // Getter & Setter
        bool is_deformation_shown() const { return _show_deformation; }
        void set_show_deformation(bool show) { _show_deformation = show; }
        void toggle_deformation() { _show_deformation = !_show_deformation; }
        double get_deform_scale() const { return _deform_scale; }
        void set_deform_scale(double scale);

        // Gibt zurück, welcher Tab oben angeklickt wurde
        int get_clicked_tab() const;

        // lädt die verschiedenen Seiten / Menüs
        void load_menu_bar(int active_tab = 0) const;
        void load_example_start_page() const;
        void load_settings_page() const;
        void load_optimization_start_page() const;

        // Hauptfunktion zum Zeichnen vom Mesh (inkl. Verschiebung u)
        void draw_mesh(const TopMesh& mesh, const ComputeVector& u, int target_mass = -1) const;
};
