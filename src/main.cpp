#include "matrix.h"

#include <exception>
#include <iostream>

int main() {
    try {
        Matrix A = create_matrix(2, 2);
        Matrix B = create_matrix(2, 2);

        A.data[0][0] = 1; A.data[0][1] = 2;
        A.data[1][0] = 3; A.data[1][1] = 4;

        B.data[0][0] = 5; B.data[0][1] = 6;
        B.data[1][0] = 7; B.data[1][1] = 8;

        Matrix sum = matrix_add(A, B);
        Matrix product = matrix_multiply(A, B);

        std::cout << "Matrix A:\n";
        print_matrix(A);

        std::cout << "\nMatrix B:\n";
        print_matrix(B);

        std::cout << "\nA + B:\n";
        print_matrix(sum);

        std::cout << "\nA * B:\n";
        print_matrix(product);

        // Демонстрация индивидуального задания: транспонирование
        double values[] = {1, 2, 3, 4, 5, 6};
        Matrix C = matrix_from_array(values, 2, 3);
        Matrix T = matrix_transpose(C);

        std::cout << "\nMatrix C (2x3):\n";
        print_matrix(C);

        std::cout << "\nTransposed C (3x2):\n";
        print_matrix(T);

        free_matrix(C);
        free_matrix(T);

        free_matrix(A);
        free_matrix(B);
        free_matrix(sum);
        free_matrix(product);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}