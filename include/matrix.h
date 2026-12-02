#ifndef MATRIX_H
#define MATRIX_H

/**
 * @file matrix.h
 * @brief Библиотека «Калькулятор матриц».
 */

/**
 * @brief Структура для представления матрицы.
 *
 * data — динамический двумерный массив double.
 * rows — количество строк.
 * cols — количество столбцов.
 */
struct Matrix {
    double** data; ///< Указатель на двумерный массив данных
    int rows;      ///< Количество строк
    int cols;      ///< Количество столбцов
};

/**
 * @brief Создание матрицы заданного размера.
 *
 * Все элементы инициализируются нулями.
 *
 * @param rows Количество строк, должно быть > 0.
 * @param cols Количество столбцов, должно быть > 0.
 * @return Новая матрица.
 * @throws std::invalid_argument Если размеры некорректны.
 * @throws std::bad_alloc Если не удалось выделить память.
 */
Matrix create_matrix(int rows, int cols);

/**
 * @brief Освобождение памяти, занятой матрицей.
 *
 * @param m Матрица, память которой нужно освободить.
 */
void free_matrix(Matrix m);

/**
 * @brief Сложение двух матриц.
 *
 * Матрицы должны иметь одинаковые размеры.
 *
 * @param a Первая матрица.
 * @param b Вторая матрица.
 * @return Новая матрица — результат сложения.
 * @throws std::invalid_argument Если размеры не совпадают или матрицы некорректны.
 */
Matrix matrix_add(Matrix a, Matrix b);

/**
 * @brief Умножение двух матриц.
 *
 * Количество столбцов матрицы a должно быть равно количеству строк матрицы b.
 *
 * @param a Матрица размера M x N.
 * @param b Матрица размера N x K.
 * @return Новая матрица размера M x K.
 * @throws std::invalid_argument Если размеры несовместимы или матрицы некорректны.
 */
Matrix matrix_multiply(Matrix a, Matrix b);

/**
 * @brief Вывод матрицы в консоль.
 *
 * Для больших матриц выводится сокращённое представление.
 *
 * @param m Матрица для вывода.
 */
void print_matrix(Matrix m);

/**
 * @brief Создание матрицы из одномерного массива.
 *
 * Заполнение выполняется по строкам:
 * data[0] ... data[cols - 1] — первая строка и т.д.
 *
 * @param data Указатель на одномерный массив данных.
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 * @return Новая матрица с данными из массива.
 * @throws std::invalid_argument Если размеры или указатель некорректны.
 */
Matrix matrix_from_array(const double* data, int rows, int cols);

/**
 * @brief Транспонирование матрицы.
 *
 * Возвращает новую матрицу, в которой строки и столбцы исходной матрицы
 * поменяны местами: result[j][i] = m[i][j].
 *
 * @param m Исходная матрица.
 * @return Новая транспонированная матрица размера m.cols x m.rows.
 * @throws std::invalid_argument Если матрица пустая или некорректная.
 */
Matrix matrix_transpose(Matrix m);

#endif // MATRIX_H