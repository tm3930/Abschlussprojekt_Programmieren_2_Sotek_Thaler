#include "solver.h"

#include <stdexcept>
#include <iostream>
#include <cmath>
#include <vector>


ComputeMatrix kronecker_prod(const ComputeMatrix& K, const ComputeMatrix& O) {
    ComputeMatrix result(2 * K.rows(), 2 * K.cols());

    for (Eigen::Index i = 0; i < K.rows(); ++i) {
        for (Eigen::Index j = 0; j < K.cols(); ++j) {
            result.block<2, 2>(2 * i, 2 * j) = K(i, j) * O;
        }
    }

    return result;
}

ComputeVector solve(ComputeMatrix K, ComputeVector force, const std::vector<int>& u_fixed_idx, double eps = 1e-9) {
    if (K.rows() == 0 || K.cols() == 0) {
        return ComputeVector();
    }

    for (int d : u_fixed_idx) {
        K.row(d).setZero();
        K.col(d).setZero();
        K(d, d) = 1.0;
        force(d) = 0.0;
    }

    // Ku = f --> solve u = K^{-1} f numerically efficient
    ComputeVector u = K.ldlt().solve(force);

    // If the first solve produced non-finite values, retry with regularization.
    if (!u.allFinite()) {
        K.diagonal().array() += eps;
        u = K.ldlt().solve(force);
    }

    // Force fixed displacements
    for (int d : u_fixed_idx) {
        u(d) = 0.0;
    }

    return u;
}

Solver::Solver(double eps){
    set_eps(eps);
}

void Solver::set_eps(double eps){
    if (eps <= 0.0) {
        throw std::invalid_argument("eps muss groesser als 0 sein.");
    }
    _eps = eps;
}

ComputeMatrix Solver::assemble_K(const TopMesh& mesh) const {
    const std::vector<Node>& nodes = mesh.get_nodes();
    const std::vector<Spring>& springs = mesh.get_springs();

    int size_matrix_k = 2 * static_cast<int>(nodes.size());
    if (size_matrix_k <= 0) {
        return ComputeMatrix(0, 0);
    }

    ComputeMatrix K = ComputeMatrix::Zero(size_matrix_k, size_matrix_k);

    ComputeVector e_n(2);
    ComputeMatrix one_O(2, 2);
    ComputeMatrix one_K(2, 2);

    for (const Spring& s : springs) {
        if (!s.is_active() || s.get_length() <= 0.0) {
            continue;
        }

        const Node& a = mesh.get_node(s.get_node_a());
        const Node& b = mesh.get_node(s.get_node_b());

        e_n << (b.get_x() - a.get_x()), (b.get_z() - a.get_z());
        e_n /= s.get_length();

        one_K << s.get_k(), -s.get_k(),
                -s.get_k(),  s.get_k();

        one_O = e_n * e_n.transpose();
        ComputeMatrix Ko = kronecker_prod(one_K, one_O);

        int idx_a = 2 * s.get_node_a();
        int idx_b = 2 * s.get_node_b();

        K.block<2, 2>(idx_a, idx_a) += Ko.block<2, 2>(0, 0);
        K.block<2, 2>(idx_a, idx_b) += Ko.block<2, 2>(0, 2);
        K.block<2, 2>(idx_b, idx_a) += Ko.block<2, 2>(2, 0);
        K.block<2, 2>(idx_b, idx_b) += Ko.block<2, 2>(2, 2);
    }

    return K;
}

//
ComputeVector Solver::solve_mesh(const TopMesh& mesh) const {
    const std::vector<Node>& nodes = mesh.get_nodes();

    int n_length = static_cast<int>(nodes.size());

    if (n_length == 0) {
        return ComputeVector();
    }

    ComputeMatrix K = assemble_K(mesh);
    ComputeVector force = ComputeVector::Zero(n_length * 2);
    std::vector<int> u_fixed_id;

    for (const Node& n : nodes) {
        int id_x = n.get_id() * 2;
        int id_z = n.get_id() * 2 + 1;
        
        if (!n.is_active()) {
            u_fixed_id.push_back(id_x);
            u_fixed_id.push_back(id_z);
            continue;
        }

        if (n.has_load()) {
            force[id_x] = n.get_fx();
            force[id_z] = n.get_fz();
        }

        if (n.is_fixed_x()) {
            u_fixed_id.push_back(id_x);
        }
        if (n.is_fixed_z()) {
            u_fixed_id.push_back(id_z);
        }
    }

    return solve(K, force, u_fixed_id, _eps);
}


void test_case_horizontal(){
    ComputeVector e_n(2);
    e_n << 1.0, 0.0;
    std::cout << "e_n = \n" << e_n << std::endl;

    std::cout << std::endl;

    ComputeMatrix O = e_n * e_n.transpose();
    std::cout << "O = \n" << O << std::endl;

    std::cout << std::endl;

    double k = 1.0; 
    ComputeMatrix K(2, 2);
    K(0, 0) = k;
    K(0, 1) = -k;
    K(1, 0) = -k;
    K(1, 1) = k;
    std::cout << "K = \n" << K << std::endl;

    std::cout << std::endl;

    ComputeMatrix Ko = kronecker_prod(K, O);
    std::cout << "Ko = \n" << Ko << std::endl;

    std::cout << std::endl;

    ComputeVector F = ComputeVector::Zero(4);
    F(2) = 10.0;
    std::cout << "F = \n" << F << std::endl;

    std::cout << std::endl;

    std::vector<int> u_fixed_idx = { 0, 1 };

    ComputeVector u = solve(Ko, F, u_fixed_idx);
    std::cout << "u = \n" << u << std::endl;
}

void test_case_diagonal(){
    ComputeVector e_n(2);
    e_n << 1.0, 1.0;
    e_n.normalize();
    std::cout << "e_n = \n" << e_n << std::endl;

    std::cout << std::endl;

    ComputeMatrix O = e_n * e_n.transpose();
    std::cout << "O = \n" << O << std::endl;

    std::cout << std::endl;

    double k = 1.0 / std::sqrt(2.0); 
    ComputeMatrix K(2, 2);
    K << 1.0, -1.0, -1.0, 1.0;
    K *= k;
    std::cout << "K = \n" << K << std::endl;

    std::cout << std::endl;

    ComputeMatrix Ko = kronecker_prod(K, O);
    std::cout << "Ko = \n" << Ko << std::endl;

    std::cout << std::endl;

    ComputeVector F = ComputeVector::Zero(4);
    F(2) = 10.0;
    std::cout << "F = \n" << F << std::endl;

    std::cout << std::endl;

    std::vector<int> u_fixed_idx = { 0, 1 };

    ComputeVector u = solve(Ko, F, u_fixed_idx);
    std::cout << "u = \n" << u << std::endl;
}
