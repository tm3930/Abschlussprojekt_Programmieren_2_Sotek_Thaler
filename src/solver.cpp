#include <iostream>
#include <vector>
#include <Eigen/Dense>

// Using is like a typedef but can be used for templates as well
// ComputeMatrix is a dynamic-size matrix of doubles with row-major storage order
// ComputeVector is a dynamic-size vector of doubles
using ComputeMatrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using ComputeVector = Eigen::VectorXd;

ComputeMatrix kronecker_prod(ComputeMatrix& K, ComputeMatrix& O) {
    ComputeMatrix result(2 * K.rows(), 2 * K.cols());

    for (Eigen::Index i = 0; i < K.rows(); ++i) {
        for (Eigen::Index j = 0; j < K.cols(); ++j) {
            result.block<2, 2>(2 * i, 2 * j) = K(i, j) * O;
        }
    }

    return result;
}

ComputeVector solve(ComputeMatrix K, ComputeVector force, std::vector<int>& u_fixed_idx, double eps = 1e-9) {
    
    for (int d : u_fixed_idx) {
        K.row(d).setZero();
        K.col(d).setZero();
        K(d, d) = 1.0;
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

    double k = 1.0 / sqrt(2.0); 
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

int main(){
    std::cout << "Horizontal test case:\n" << std::endl;
    test_case_horizontal();

    std::cout << std::endl;

    std::cout << "Diagonal test case:\n" << std::endl;
    test_case_diagonal();
}