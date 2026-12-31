#include "optimizer.h"

#include <algorithm>
#include <queue>
#include <stdexcept>
#include <vector>
#include <cmath>

Optimizer::Optimizer(double optimize_rate){
    set_optimize_rate(optimize_rate);
}

void Optimizer::set_optimize_rate(double optimize_rate){
    // Fehlerbehandlung, Kontrolle dass eingabe zwischen 0 und 1 liegt
    if (!(optimize_rate > 0.0 && optimize_rate < 1.0)){
        throw std::invalid_argument("optimize_rate muss zwischen 0 und 1 liegen.");
    }
    _optimize_rate = optimize_rate;
}

void Optimizer::reset(){
    _iteration = 0;
    _last_u.resize(0);
    _max_displacement = 0.0;
    _initial_max_u = 0.0;
}

void Optimizer::evaluate(TopMesh& mesh){
    // Verschiebung berechnen
    _last_u = _solver.solve_mesh(mesh);

    if (_last_u.size() > 0 && _last_u.allFinite()){
        calculate_spring_energy(mesh, _last_u);
        
        // größte Knotenverschiebung ermitteln
        _max_displacement = 0.0;
        for (const Node& n : mesh.get_nodes()){
            if (!n.is_active()){
                continue;
            }
            double ux = _last_u(2 * n.get_id());
            double uz = _last_u(2 * n.get_id() + 1);
            double u = std::sqrt(ux * ux + uz * uz);
            if (u > _max_displacement) {
                _max_displacement = u;
            }
        }
        
        // beim ersten Durchlauf die Start-Verschiebung als Referenz merken
        if (_initial_max_u <= 0.0 && _max_displacement > 0.0) {
            _initial_max_u = _max_displacement;
        }
    } else {
        // falls der Solver einen Fehler zurückgibt - alles zurücksetzen
        _last_u.resize(0);
        mesh.clear_energies();
        _max_displacement = 0.0;
    }
}

void Optimizer::calculate_spring_energy(TopMesh& mesh, const ComputeVector& u) const{
    mesh.clear_energies();

    const std::vector<Spring>& springs = mesh.get_springs();
    int expected_size = 2 * static_cast<int>(mesh.get_nodes().size());
    if (u.size() != expected_size || !u.allFinite()){
        return;
    }

    for (int i = 0; i < static_cast<int>(springs.size()); i++){
        const Spring& s = springs[i];
        if (!s.is_active() || s.get_length() <= 0.0) {
            continue;
        }

        const Node& a = mesh.get_node(s.get_node_a());
        const Node& b = mesh.get_node(s.get_node_b());

        // Einheitsvektor in Richtung der Feder
        double ex = (b.get_x() - a.get_x()) / s.get_length();
        double ez = (b.get_z() - a.get_z()) / s.get_length();

        // Differenz der Verschiebung zwischen Knoten a und b
        double dux = u(2 * b.get_id())     - u(2 * a.get_id());
        double duz = u(2 * b.get_id() + 1) - u(2 * a.get_id() + 1);

        // Längenänderung berechnen
        double dL = dux * ex + duz * ez;

        // Dehnungsenergie E = 1/2 * k * dL^2
        double energy = 0.5 * s.get_k() * dL * dL;
        mesh.set_spring_energy(i, energy);

        // Energie 50/50 auf die beiden Endknoten der Feder aufteilen
        mesh.add_node_energy(a.get_id(), 0.5 * energy);
        mesh.add_node_energy(b.get_id(), 0.5 * energy);
    }
}

bool Optimizer::is_structure_valid(const TopMesh& mesh, int ignore_node_id) const{
    const std::vector<Node>& nodes = mesh.get_nodes();
    const std::vector<Spring>& springs = mesh.get_springs();

    if (nodes.empty()){
        return false;
    }
    int start_id = -1;
    int active_count = 0;

    // aktive Knoten und einen fixierten Knoten als Startpunkt nehmen
    for (const Node& n : nodes){
        if (!n.is_active() || n.get_id() == ignore_node_id){
            continue;
        }
        active_count++;

        if (start_id == -1 && n.is_fixed()){
            start_id = n.get_id();
        }
    }

    if (start_id == -1 || active_count == 0){
        return false;
    }

    // Breitensuche um zu checken, ob noch alle Knoten miteinander verbunden sind
    std::vector<bool> visited(nodes.size(), false);
    std::queue<int> to_visit;

    visited[start_id] = true;
    to_visit.push(start_id);
    int visited_count = 1;

    while (!to_visit.empty()){
        int current_id = to_visit.front();
        to_visit.pop();

        for (const Neighbor& nb : mesh.get_neighbors(current_id)){
            if (nb.node_id == ignore_node_id || visited[nb.node_id]){
                continue;
            }
            if (!nodes[nb.node_id].is_active() || !springs[nb.spring_id].is_active()){
                continue;
            }

            visited[nb.node_id] = true;
            to_visit.push(nb.node_id);
            visited_count++;
        }
    }

    // nur gültig, wenn alle aktiven Knoten erreicht werden konnten
    return visited_count == active_count;
}

bool Optimizer::optimize_step(TopMesh& mesh, int target_mass){
    int current_mass = mesh.get_active_mass();
    if (current_mass <= target_mass) {
        return false;
    }

    // alle Knoten sammeln, die man überhaupt entfernen darf
    std::vector<int> removable_nodes;
    for (const Node& n : mesh.get_nodes()){
        if (n.is_removable()){
            removable_nodes.push_back(n.get_id());
        }
    }

    if (removable_nodes.empty()){
        return false;
    }

    // falls noch keine aktuellen Verschiebungen da sind, zuerst diese berechnen
    int expected_size = 2 * static_cast<int>(mesh.get_nodes().size());
    if (_last_u.size() != expected_size || !_last_u.allFinite()){
        evaluate(mesh);
    }
    if (_last_u.size() != expected_size || !_last_u.allFinite()){
        return false;
    }

    // Knoten nach Energie sortieren (Knoten mit der wenigsten Energie wird als erstes entfernt)
    std::stable_sort(removable_nodes.begin(), removable_nodes.end(), [&mesh](int a, int b){
        return mesh.get_node(a).get_energy() < mesh.get_node(b).get_energy();
    });

    // in den ersten 5 Schritten etwas vorsichtiger Löschen, damit die Struktur nicht kollabiert
    double rate = _optimize_rate;
    if (_iteration < 5){
        rate = _optimize_rate * 0.5;
    }

    int to_remove = std::max(1, static_cast<int>(current_mass * rate));
    if (current_mass - to_remove < target_mass){
        to_remove = current_mass - target_mass;
    }

    std::vector<int> removed_ids;
    for (int id : removable_nodes){
        if (static_cast<int>(removed_ids.size()) >= to_remove){
            break;
        }

        // nur deaktivieren, wenn der Rest danach nicht auseinanderfällt
        if (is_structure_valid(mesh, id)){
            mesh.set_node_active(id, false);
            removed_ids.push_back(id);
        }
    }

    if (removed_ids.empty()){
        return false;
    }

    // nach dem Löschen neu berechnen
    evaluate(mesh);

    // checken ob die Verschiebung extrem groß geworden ist -> sonst zurücksetzen
    bool exploded = (_initial_max_u > 0.0 && _max_displacement > 1000.0 * _initial_max_u);
    if (_last_u.size() == 0 || !_last_u.allFinite() || exploded){
        for (int id : removed_ids){
            mesh.set_node_active(id, true);
        }
        evaluate(mesh);
        return false;
    }

    _iteration++;
    return true;
}

void Optimizer::optimize_mesh(TopMesh& mesh, double mass_reduction_factor){
    if (!(mass_reduction_factor > 0.0 && mass_reduction_factor < 1.0)){
        throw std::invalid_argument("mass_reduction_factor muss zwischen 0 und 1 liegen.");
    }
    reset();

    int initial_mass = mesh.get_active_mass();
    int target_mass = static_cast<int>(initial_mass * mass_reduction_factor);

    while (optimize_step(mesh, target_mass)) {
        // läuft bis das Zielgewicht erreicht ist oder kein Knoten mehr entfernt werden kann
    }

    evaluate(mesh);
}
