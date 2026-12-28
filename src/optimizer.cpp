#include "optimizer.h"
#include "solver.h"
#include <algorithm>
#include <vector>

void calculate_spring_energy(TopMesh& mesh, const ComputeVector& u){
    
    for (Node& n : mesh.nodes) {
        n.energy = 0.0;
    }
    
    
    
    for (Spring& s : mesh.springs) {
        if (!s.active) {
            s.energy = 0.0;
            continue;
        }

        Node& a = mesh.nodes[s.node_a];
        Node& b = mesh.nodes[s.node_b];

        double ex = (b.x - a.x) / s.length;
        double ez = (b.z - a.z) / s.length;

        double dux = u(2 * b.id)     - u(2 * a.id);
        double duz = u(2 * b.id + 1) - u(2 * a.id + 1);

        double dL = dux * ex + duz * ez;

        // Dehnungsenergie E = 1/2 * k * dL^2
        s.energy = 0.5 * s.k * dL * dL;

        a.energy += 0.5 * s.energy;
        b.energy += 0.5 * s.energy;
    }
}


bool optimize_step(TopMesh& mesh, double optimize_rate, int target_mass){
    
    int current_mass = 0;
    std::vector<int> removable_nodes;
    removable_nodes.reserve(mesh.nodes.size());

    for (const Node& n : mesh.nodes) {
        if (!n.active) continue;
        current_mass++;

        bool is_support = (n.fixed_x || n.fixed_z);
        bool is_load = (n.fx != 0.0 || n.fz != 0.0);
        if (!is_support && !is_load) {
            removable_nodes.push_back(n.id);
        }
    }
    
    
    if (current_mass <= target_mass || removable_nodes.empty()) {
        return false;
    }

    ComputeVector u = solve_mesh(mesh);
    calculate_spring_energy(mesh, u);

    std::sort(removable_nodes.begin(), removable_nodes.end(), [&mesh](int a, int b) {
        return mesh.nodes[a].energy < mesh.nodes[b].energy;
    });

    int to_remove = std::max(1, static_cast<int>(current_mass * optimize_rate));
    if (current_mass - to_remove < target_mass) {
        to_remove = current_mass - target_mass;
    }
    if (to_remove > static_cast<int>(removable_nodes.size())) {
        to_remove = static_cast<int>(removable_nodes.size());
    }

    for (int i = 0; i < to_remove; i++) {
        mesh.nodes[removable_nodes[i]].active = false;
    }

    for (Spring& s : mesh.springs) {
        if (!s.active) continue;
        if (!mesh.nodes[s.node_a].active || !mesh.nodes[s.node_b].active) {
            s.active = false;
            s.energy = 0.0;
        }
    }

    return true;
}


void optimize_mesh(TopMesh& mesh, double optimize_rate, double mass_reduction_factor){
    int initial_mass = 0;
    for (const Node& n : mesh.nodes) {
        if (n.active) {
            initial_mass++;
        }
    }

    int target_mass = static_cast<int>(initial_mass * mass_reduction_factor);

    while (optimize_step(mesh, optimize_rate, target_mass));
}