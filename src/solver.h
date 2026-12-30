#pragma once //verhindert dass die Datei doppelt eingefügt wird

#include "mesh.h"
#include <Eigen/Dense>


// Using is like a typedef but can be used for templates as well
// ComputeMatrix is a dynamic-size matrix of doubles with row-major storage order
// ComputeVector is a dynamic-size vector of doubles
using ComputeMatrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using ComputeVector = Eigen::VectorXd;

class Solver{
    private:
        double _eps = 1e-9;

        ComputeMatrix assemble_K(const TopMesh& mesh) const;

    public:
        //Initialisierung
        Solver() = default;
        Solver(double eps);

        //get-Funktion für eps-Wert
        double get_eps() const {return _eps; }

        //set-Funktion für eps-Wert
        void set_eps(double eps);

        ComputeVector solve_mesh(const TopMesh& mesh) const;
};

void test_case_horizontal();
void test_case_diagonal();