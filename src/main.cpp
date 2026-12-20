#include "solver.h"
#include "mesh.h"
#include <iostream>

int main(){
    std::cout << "Horizontal test case:\n" << std::endl;
    test_case_horizontal();

    std::cout << std::endl;

    std::cout << "Diagonal test case:\n" << std::endl;
    test_case_diagonal();

    std::cout << "creating mesh test case:\n" << std::endl;
    test_case_create_mesh();
}
