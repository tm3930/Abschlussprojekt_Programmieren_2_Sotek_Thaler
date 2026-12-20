#pragma once //verhindert dass die Datei doppelt eingefügt wird

#include <vector>
#include <Eigen/Dense>

using ComputeMatrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using ComputeVector = Eigen::VectorXd;

ComputeMatrix kronecker_prod(ComputeMatrix& K, ComputeMatrix& O);

ComputeVector solve(ComputeMatrix K, ComputeVector force, std::vector<int>& u_fixed_idx, double eps = 1e-9);

void test_case_horizontal();
void test_case_diagonal();