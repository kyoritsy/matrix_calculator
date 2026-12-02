#include "matrix.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>

Matrix create_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive");
    }

    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    mat.data = nullptr;

    mat.data = new double*[rows];

    int allocated_rows = 0;
    try {
        for (int i = 0; i < rows; ++i) {
            mat.data[i] = new double[cols]();
            ++allocated_rows;
        }
    } catch (...) {
        for (int i = 0; i < allocated_rows; ++i) {
            delete[] mat.data[i];
        }
        delete[] mat.data;
        throw;
    }

    return mat;
}

void free_matrix(Matrix m) {
    if (m.data == nullptr) {
        return;
    }

    for (int i = 0; i < m.rows; ++i) {
        delete[] m.data[i];
    }

    delete[] m.data;

    m.data = nullptr;
    m.rows = 0;
    m.cols = 0;
}

Matrix matrix_add(Matrix a, Matrix b) {
    if (a.data == nullptr || b.data == nullptr) {
        throw std::invalid_argument("Cannot add empty matrices");
    }

    if (a.rows != b.rows || a.cols != b.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    Matrix result = create_matrix(a.rows, a.cols);

    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }

    return result;
}

Matrix matrix_multiply(Matrix a, Matrix b) {
    if (a.data == nullptr || b.data == nullptr) {
        throw std::invalid_argument("Cannot multiply empty matrices");
    }

    if (a.cols != b.rows) {
        throw std::invalid_argument(
            "Matrix dimensions are incompatible for multiplication");
    }

    Matrix result = create_matrix(a.rows, b.cols);

    for (int i = 0; i < a.rows; ++i) {
        for (int k = 0; k < a.cols; ++k) {
            for (int j = 0; j < b.cols; ++j) {
                result.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }

    return result;
}

Matrix matrix_transpose(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Cannot transpose empty or invalid matrix");
    }

    Matrix result = create_matrix(m.cols, m.rows);

    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            result.data[j][i] = m.data[i][j];
        }
    }

    return result;
}

void print_matrix(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        std::cout << "[Empty matrix]\n";
        return;
    }

    std::cout << std::fixed << std::setprecision(2);

    const int MAX_ROWS_TO_SHOW = 10;
    const int MAX_COLS_TO_SHOW = 8;

    const bool show_summary =
        (m.rows > MAX_ROWS_TO_SHOW || m.cols > MAX_COLS_TO_SHOW);

    const int rows_to_show = show_summary ? MAX_ROWS_TO_SHOW : m.rows;
    const int cols_to_show = show_summary ? MAX_COLS_TO_SHOW : m.cols;

    for (int i = 0; i < rows_to_show; ++i) {
        if (show_summary && i == MAX_ROWS_TO_SHOW / 2 &&
            m.rows > MAX_ROWS_TO_SHOW) {
            std::cout << "[...]\n";
            continue;
        }

        std::cout << "[";

        for (int j = 0; j < cols_to_show; ++j) {
            if (show_summary && j == MAX_COLS_TO_SHOW / 2 &&
                m.cols > MAX_COLS_TO_SHOW) {
                std::cout << " ... ";
                continue;
            }

            std::cout << std::setw(6) << m.data[i][j];

            if (j < cols_to_show - 1) {
                std::cout << " ";
            }
        }

        std::cout << "]\n";
    }

    if (show_summary) {
        std::cout << "Matrix " << m.rows << "x" << m.cols
                  << " (showing first " << rows_to_show << "x"
                  << cols_to_show << ")\n";
    }
}

Matrix matrix_from_array(const double* data, int rows, int cols) {
    if (data == nullptr) {
        throw std::invalid_argument("Data pointer must not be null");
    }

    Matrix result = create_matrix(rows, cols);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            result.data[i][j] = data[i * cols + j];
        }
    }

    return result;
}