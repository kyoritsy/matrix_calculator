#include "matrix.h"

#include <cassert>
#include <cmath>
#include <iostream>

namespace {

bool almost_equal(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

void test_create_matrix() {
    Matrix m = create_matrix(2, 3);

    assert(m.rows == 2);
    assert(m.cols == 3);
    assert(m.data != nullptr);

    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            assert(almost_equal(m.data[i][j], 0.0));
        }
    }

    free_matrix(m);
}

void test_matrix_from_array() {
    double values[] = {1, 2, 3, 4, 5, 6};
    Matrix m = matrix_from_array(values, 2, 3);

    assert(m.rows == 2);
    assert(m.cols == 3);

    assert(almost_equal(m.data[0][0], 1));
    assert(almost_equal(m.data[0][1], 2));
    assert(almost_equal(m.data[0][2], 3));
    assert(almost_equal(m.data[1][0], 4));
    assert(almost_equal(m.data[1][1], 5));
    assert(almost_equal(m.data[1][2], 6));

    free_matrix(m);
}

void test_matrix_add() {
    double a_values[] = {1, 2, 3, 4};
    double b_values[] = {5, 6, 7, 8};

    Matrix a = matrix_from_array(a_values, 2, 2);
    Matrix b = matrix_from_array(b_values, 2, 2);

    Matrix result = matrix_add(a, b);

    assert(almost_equal(result.data[0][0], 6));
    assert(almost_equal(result.data[0][1], 8));
    assert(almost_equal(result.data[1][0], 10));
    assert(almost_equal(result.data[1][1], 12));

    free_matrix(a);
    free_matrix(b);
    free_matrix(result);
}

void test_matrix_multiply() {
    double a_values[] = {1, 2, 3, 4};
    double b_values[] = {5, 6, 7, 8};

    Matrix a = matrix_from_array(a_values, 2, 2);
    Matrix b = matrix_from_array(b_values, 2, 2);

    Matrix result = matrix_multiply(a, b);

    assert(almost_equal(result.data[0][0], 19));
    assert(almost_equal(result.data[0][1], 22));
    assert(almost_equal(result.data[1][0], 43));
    assert(almost_equal(result.data[1][1], 50));

    free_matrix(a);
    free_matrix(b);
    free_matrix(result);
}

void test_wrong_dimensions() {
    Matrix a = create_matrix(2, 3);
    Matrix b = create_matrix(2, 2);

    bool add_thrown = false;
    try {
        Matrix result = matrix_add(a, b);
        free_matrix(result);
    } catch (const std::invalid_argument&) {
        add_thrown = true;
    }
    assert(add_thrown);

    bool multiply_thrown = false;
    try {
        Matrix result = matrix_multiply(a, b);
        free_matrix(result);
    } catch (const std::invalid_argument&) {
        multiply_thrown = true;
    }
    assert(multiply_thrown);

    free_matrix(a);
    free_matrix(b);
}

void test_matrix_transpose() {
    double values[] = {1, 2, 3, 4, 5, 6};
    Matrix m = matrix_from_array(values, 2, 3);

    Matrix t = matrix_transpose(m);

    assert(t.rows == 3);
    assert(t.cols == 2);

    assert(almost_equal(t.data[0][0], 1));
    assert(almost_equal(t.data[0][1], 4));
    assert(almost_equal(t.data[1][0], 2));
    assert(almost_equal(t.data[1][1], 5));
    assert(almost_equal(t.data[2][0], 3));
    assert(almost_equal(t.data[2][1], 6));

    free_matrix(m);
    free_matrix(t);
}

} // namespace

int main() {
    test_create_matrix();
    test_matrix_from_array();
    test_matrix_add();
    test_matrix_multiply();
    test_wrong_dimensions();

    std::cout << "All matrix tests passed.\n";
    return 0;
}