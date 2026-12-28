#pragma once //verhindert dass die Datei doppelt eingefügt wird

#include "mesh.h"
// #include <vector> - bereits in mesh.h vorhanden
#include <Eigen/Dense>

// Using is like a typedef but can be used for templates as well
// ComputeMatrix is a dynamic-size matrix of doubles with row-major storage order
// ComputeVector is a dynamic-size vector of doubles
using ComputeMatrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using ComputeVector = Eigen::VectorXd;

ComputeVector solve_mesh(const TopMesh& mesh, double eps = 1e-9);

void test_case_horizontal();
void test_case_diagonal();