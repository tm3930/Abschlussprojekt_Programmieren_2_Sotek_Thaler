//Header-Datei der Mesh-Klassen:
//Geometriebeschreibung der Mechanischen Konstruktion

#pragma once

#include <vector>

//an Node anliegende Federn
struct Neighbor{
    int node_id = -1;
    int spring_id = -1;
};

//Klasse der Nodes bzw. Masseknoten
class Node{
    private:
        int _id = -1;
        double _x = 0.0;
        double _z = 0.0;

        //in x/z Richtung gelagert
        bool _fixed_x = false;
        bool _fixed_z = false;

        //äußere Kraft in x/z Richtung
        double _fx = 0.0;
        double _fz = 0.0;

        //aktiv bzw. inaktiv (ausgeblendet)
        bool _active = false;
        
        //innere Kraft in Node, bestimmt durch anliegende Federkräfte
        double _energy = 0.0;
    
    public:
        //Initialisierung
        Node() = default;
        Node(int id, double x, double z, bool active = true)
            : _id(id), _x(x), _z(z), _active(active) {}
        
        //get-Funktionen (Zugriff auf private Variablen)
        int get_id() const { return _id; }
        double get_x() const { return _x; }
        double get_z() const { return _z; }

        bool is_fixed_x() const { return _fixed_x; }
        bool is_fixed_z() const { return _fixed_z; }

        double get_fx() const { return _fx; }
        double get_fz() const { return _fz; }

        bool is_active() const { return _active; }
        double get_energy() const { return _energy; }

        bool is_fixed() const { return _fixed_x || _fixed_z; }
        bool has_load() const { return _fx != 0.0 || _fz != 0.0; }
        bool is_removable() const { return _active && !is_fixed() && !has_load(); }

        //set-Funktionen (Überschreiben privater Variablen)
        void set_fixed(bool fix_x, bool fix_z) {
            _fixed_x = fix_x;
            _fixed_z = fix_z;
        }
        void set_load(double fx, double fz) {
            _fx = fx;
            _fz = fz;
        }

        void set_active(bool active) { _active = active; }
        void set_energy(double energy) { _energy = energy; }
        void add_energy(double value) { _energy += value; }
};

//Klasse der Federn, anliegend an den Massepunkten
class Spring{
    private:
        int _node_a = -1;
        int _node_b = -1;

        //Federkonstante + Länge
        double _k = 1.0;
        double _length = 1.0;

        //aktiv bzw. inaktiv + innere Kraft
        bool _active = false;
        double _energy = 0.0;
    
    public:
        //Initialisierung
        Spring() = default;
        Spring(int node_a, int node_b, double k, double length, bool active = true)
            : _node_a(node_a), _node_b(node_b), _k(k), _length(length), _active(active) {}
        
        //get-Funktionen (Zugriff auf private Variablen)
        int get_node_a() const { return _node_a; }
        int get_node_b() const { return _node_b; }

        double get_k() const { return _k; }
        double get_length() const { return _length; }

        bool is_active() const { return _active; }
        double get_energy() const { return _energy; }

        //set-Funktionen (Überschreibung privater Variablen)
        void set_active(bool active) { _active = active; }
        void set_energy(double energy) { _energy = energy; } 
};

//Klasse für die beschreibung der gesamten Mesh
class TopMesh{
    private:
        int _width = 0;
        int _height = 0;
        int _active_mass = 0;

        //Vektoren für alle Knoten/Federn + Matrix für die am jeweiligen Knoten anliegenden Federn
        std::vector<Node> _nodes;
        std::vector<Spring> _springs;
        std::vector<std::vector<Neighbor>> _neighbors;

        //Funktionen für erstellung & Zuweisung von Federn zu Knoten + Validierung dieser
        void create_springs();
        void add_spring(int a, int b);
        bool is_valid_node_id(int id) const;
        bool is_valid_spring_id(int id) const;

    public:
        //Initialisierung
        TopMesh() = default;
        TopMesh(int width, int height);

        void init_grid(int width, int height);

        //get-Funktionen (Zugriff auf Private Variablen)
        int get_width() const { return _width; }
        int get_height() const { return _height; }
        int get_active_mass() const { return _active_mass; }

        bool is_valid_coord(int x, int z) const;
        int get_node_id(int x, int z) const;

        //unveränderliche Vektordarstellung aller Knoten & Federn
        const std::vector<Node>& get_nodes() const { return _nodes; }
        const std::vector<Spring>& get_springs() const { return _springs; }
        const Node& get_node(int id) const;
        const Spring& get_spring(int id) const;
        const std::vector<Neighbor>& get_neighbors(int id) const;

        //set-Funktionen (Überschreibung privater Variablen)
        void set_fixed(int x, int z, bool fix_x, bool fix_z);
        void set_load(int x, int z, double fx, double fz);
        void set_node_active(int id, bool active);

        void set_node_energy(int id, double energy);
        void add_node_energy(int id, double energy);
        void set_spring_energy(int id, double energy);
        void clear_energies();
        void reset_active();
};
