#include "mesh.h"

#include <cmath>
#include <stdexcept>

TopMesh::TopMesh(int width, int height) {
    init_grid(width, height);
}

void TopMesh::init_grid(int width, int height){
    if (width < 1 || height < 1) {
        throw std::invalid_argument("Breite und Hoehe muessen mindestens 1 sein.");
    }

    _width = width;
    _height = height;
    _active_mass = width * height;

    _nodes.clear();
    _springs.clear();
    _neighbors.clear();

    _nodes.reserve(_width * _height);
    _neighbors.resize(_width * _height);

    // Knoten erstellen
    for (int z = 0; z < _height; z++) {
        for (int x = 0; x < _width; x++) {
            int id = z * _width + x;
            Node n = Node(id, static_cast<double>(x), static_cast<double>(z), true);
            _nodes.push_back(n);
        }
    }

    create_springs();
}


void TopMesh::create_springs(){
    int horizontal = (_width -1) * _height;
    int vertical = _width * (_height - 1);
    int diagonal = (_width - 1) * (_height - 1);
    _springs.reserve(horizontal + vertical + 2 * diagonal);

    for(int z = 0; z < _height; z++){
        for(int x = 0; x < _width; x++){
            int pos = z * _width + x;
            
            bool last_col = (x == _width - 1);
            bool last_row = (z == _height - 1);

            // horizontale Feder
            if (!last_col) {
                add_spring(pos, pos + 1);
            }

            // vertikale Feder
            if (!last_row) {
                add_spring(pos, pos + _width);
            }

            // diagonale Feder nach rechts unten erstellen
            if (!last_col && !last_row) {
                add_spring(pos, pos + _width + 1);
            }

            // diagonale Feder nach links unten erstellen
            if (!last_row && x > 0) {
                add_spring(pos, pos + _width - 1);
            }
        }
    }
}

void TopMesh::add_spring(int a, int b){
    const Node& n_a = _nodes[a];
    const Node& n_b = _nodes[b];

    double dx = n_b.get_x() - n_a.get_x();
    double dz = n_b.get_z() - n_a.get_z();
    double length = std::sqrt(dx * dx + dz * dz);

    if (length <= 0.0) {
        return;
    }

    double k = 1.0 / length;
    int spring_id = static_cast<int>(_springs.size());
    bool active = n_a.is_active() && n_b.is_active();

    _springs.push_back(Spring(a, b, k, length, active));

    _neighbors[a].push_back({b, spring_id});
    _neighbors[b].push_back({a, spring_id});
}

bool TopMesh::is_valid_node_id(int id) const {
    return id >= 0 && id < static_cast<int>(_nodes.size());
}

bool TopMesh::is_valid_spring_id(int id) const {
    return id >= 0 && id < static_cast<int>(_springs.size());
}

bool TopMesh::is_valid_coord(int x, int z) const {
    return x >= 0 && x < _width && z >= 0 && z < _height;
}

int TopMesh::get_node_id(int x, int z) const {
    if (!is_valid_coord(x, z)) {
        throw std::out_of_range("Koordinaten liegen ausserhalb des Gitters.");
    }
    return z * _width + x;
}

const Node& TopMesh::get_node(int id) const {
    if (!is_valid_node_id(id)) {
        throw std::out_of_range("Ungueltige Knoten-ID.");
    }
    return _nodes[id];
}

const Spring& TopMesh::get_spring(int id) const {
    if (!is_valid_spring_id(id)) {
        throw std::out_of_range("Ungueltige Feder-ID.");
    }
    return _springs[id];
}

const std::vector<Neighbor>& TopMesh::get_neighbors(int id) const {
    if (!is_valid_node_id(id)) {
        throw std::out_of_range("Ungueltige Knoten-ID.");
    }
    return _neighbors[id];
}

void TopMesh::set_fixed(int x, int z, bool fix_x, bool fix_z) {
    int id = get_node_id(x, z);
    _nodes[id].set_fixed(fix_x, fix_z);
}

void TopMesh::set_load(int x, int z, double fx, double fz) {
    int id = get_node_id(x, z);
    _nodes[id].set_load(fx, fz);
}

void TopMesh::set_node_active(int id, bool active){
    if(!is_valid_node_id(id)){
        throw std::out_of_range("Ungueltige Knoten-ID.");
    }

    if (_nodes[id].is_active() == active) {
        return;
    }

    _nodes[id].set_active(active);

    if (!active) {
        _nodes[id].set_energy(0.0);
        _active_mass--;

        for (const Neighbor& nb : _neighbors[id]) {
            _springs[nb.spring_id].set_active(false);
            _springs[nb.spring_id].set_energy(0.0);
        }
    }else{
        _active_mass++;
        
        for (const Neighbor& nb : _neighbors[id]) {
            if (_nodes[nb.node_id].is_active()) {
                _springs[nb.spring_id].set_active(true);
            }
        }
    }
}

void TopMesh::set_node_energy(int id, double energy) {
    if (!is_valid_node_id(id)) {
        throw std::out_of_range("Ungueltige Knoten-ID.");
    }
    _nodes[id].set_energy(energy);
}

void TopMesh::add_node_energy(int id, double energy) {
    if (!is_valid_node_id(id)) {
        throw std::out_of_range("Ungueltige Knoten-ID.");
    }
    _nodes[id].add_energy(energy);
}

void TopMesh::set_spring_energy(int id, double energy) {
    if (!is_valid_spring_id(id)) {
        throw std::out_of_range("Ungueltige Feder-ID.");
    }
    _springs[id].set_energy(energy);
}

void TopMesh::clear_energies() {
    for (Node& n : _nodes) {
        n.set_energy(0.0);
    }
    for (Spring& s : _springs) {
        s.set_energy(0.0);
    }
}

void TopMesh::reset_active() {
    for (Node& n : _nodes) {
        n.set_active(true);
        n.set_energy(0.0);
    }
    for (Spring& s : _springs) {
        s.set_active(true);
        s.set_energy(0.0);
    }
    _active_mass = static_cast<int>(_nodes.size());
}
