#include "matrix.h"
#include <stdexcept>
#include <iomanip>
#include <cmath>

//Конструкторы

Matrix::Matrix() : rows(0), cols(0) {}

Matrix::Matrix(size_t rows, size_t cols, double value)
    : rows(rows), cols(cols), data(rows, std::vector<double>(cols, value))
{
    if (rows == 0 || cols == 0)
        throw std::invalid_argument("Некорректный размер матрицы.");
}

Matrix::Matrix(const Matrix& other)
    : rows(other.rows), cols(other.cols), data(other.data) {
}

//Деструктор

Matrix::~Matrix() = default;

//Размеры 

size_t Matrix::getRows() const { return rows; }
size_t Matrix::getCols() const { return cols; }

//Присваивание

Matrix& Matrix::operator=(const Matrix& other) {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        data = other.data;
    }
    return *this;
}

//Ввод / вывод

void Matrix::input() {
    std::cout << "Введите количество строк и столбцов: ";
    std::cin >> rows >> cols;

    if (!std::cin || rows == 0 || cols == 0)
        throw std::invalid_argument("Некорректный размер.");

    data.assign(rows, std::vector<double>(cols));

    std::cout << "Введите элементы:\n";
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            std::cin >> data[i][j];
}

void Matrix::print() const {
    std::cout << "Матрица (" << rows << "x" << cols << "):\n";
    for (const auto& row : data) {
        for (double val : row)
            std::cout << std::setw(10) << val << " ";
        std::cout << "\n";
    }
}

//Доступ к элементу

double& Matrix::operator()(size_t i, size_t j) {
    if (i >= rows || j >= cols)
        throw std::out_of_range("Индекс вне диапазона.");
    return data[i][j];
}

double Matrix::operator()(size_t i, size_t j) const {
    if (i >= rows || j >= cols)
        throw std::out_of_range("Индекс вне диапазона.");
    return data[i][j];
}



//Преобразование в double

Matrix::operator double() const {
    double sum = 0;
    for (const auto& row : data)
        for (double v : row)
            sum += v;
    return sum;
}


//Арифметика

Matrix Matrix::operator+(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols)
        throw std::invalid_argument("Размеры должны совпадать.");

    Matrix result(rows, cols);
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] + other.data[i][j];

    return result;
}

Matrix Matrix::operator+(double value) const {
    Matrix result(rows, cols);
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] + value;
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols)
        throw std::invalid_argument("Размеры должны совпадать.");

    Matrix result(rows, cols);
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] - other.data[i][j];

    return result;
}

Matrix Matrix::operator-(double value) const {
    Matrix result(rows, cols);
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] - value;
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (cols != other.rows)
        throw std::invalid_argument("Неверные размеры для умножения.");

    Matrix result(rows, other.cols, 0.0);

    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < other.cols; j++)
            for (size_t k = 0; k < cols; k++)
                result.data[i][j] += data[i][k] * other.data[k][j];

    return result;
}

Matrix Matrix::operator*(double value) const {
    Matrix result(rows, cols);
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] * value;
    return result;
}

//Определитель

Matrix Matrix::get_minor(size_t r, size_t c) const {
    Matrix m(rows - 1, cols - 1);

    size_t mi = 0;
    for (size_t i = 0; i < rows; i++) {
        if (i == r) continue;

        size_t mj = 0;
        for (size_t j = 0; j < cols; j++) {
            if (j == c) continue;

            m.data[mi][mj] = data[i][j];
            mj++;
        }
        mi++;
    }
    return m;
}

double Matrix::determinant() const {
    if (rows != cols)
        throw std::invalid_argument("Определитель только для квадратных матриц.");

    if (rows == 1) return data[0][0];
    if (rows == 2) return data[0][0] * data[1][1] - data[0][1] * data[1][0];

    double det = 0;
    for (size_t k = 0; k < cols; k++) {
        Matrix minor = get_minor(0, k);
        det += (k % 2 == 0 ? 1 : -1) * data[0][k] * minor.determinant();
    }
    return det;
}

//Обратная 

Matrix Matrix::inverse() const {
    if (rows != cols)
        throw std::invalid_argument("Обратная матрица только для квадратных!");

    double det = determinant();
    if (std::fabs(det) < 1e-12)
        throw std::invalid_argument("Матрица вырождена!");

    Matrix adj(rows, cols);

    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++) {
            Matrix minor = get_minor(i, j);
            adj.data[j][i] = ((i + j) % 2 == 0 ? 1 : -1) * minor.determinant();
        }

    return adj / det;
}

//Деление матрицы на матрицу

Matrix Matrix::operator/(const Matrix& other) const {
    return (*this) * other.inverse();
}

//Деление матрицы на число

Matrix Matrix::operator/(double value) const {
    if (std::fabs(value) < 1e-12)
        throw std::invalid_argument("Деление на ноль!");

    Matrix result(rows, cols);
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            result.data[i][j] = data[i][j] / value;

    return result;
}



//Арифметика с накоплением

Matrix& Matrix::operator+=(const Matrix& other) {
    if (rows != other.rows || cols != other.cols)
        throw std::invalid_argument("Размеры должны совпадать.");

    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            data[i][j] += other.data[i][j];

    return *this;
}

Matrix& Matrix::operator+=(double value) {
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            data[i][j] += value;
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
    if (rows != other.rows || cols != other.cols)
        throw std::invalid_argument("Размеры должны совпадать.");

    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            data[i][j] -= other.data[i][j];

    return *this;
}

Matrix& Matrix::operator-=(double value) {
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            data[i][j] -= value;
    return *this;
}

//Инкременты

Matrix& Matrix::operator++() {
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            data[i][j]++;
    return *this;
}

Matrix Matrix::operator++(int) {
    Matrix temp = *this;
    ++(*this);
    return temp;
}

//Декремент

Matrix& Matrix::operator--() {
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            data[i][j]--;
    return *this;
}

Matrix Matrix::operator--(int) {
    Matrix temp = *this;
    --(*this);
    return temp;
}

//Логические операторы

bool Matrix::operator==(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols)
        return false;

    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            if (data[i][j] != other.data[i][j])
                return false;

    return true;
}

bool Matrix::operator!=(const Matrix& other) const {
    return !(*this == other);
}


//(double + Matrix) 

Matrix operator+(double value, const Matrix& m) {
    return m + value;
}

Matrix operator-(double value, const Matrix& m) {
    Matrix result(m.getRows(), m.getCols());
    for (size_t i = 0; i < m.getRows(); i++)
        for (size_t j = 0; j < m.getCols(); j++)
            result(i, j) = value - m(i, j);
    return result;
}

Matrix operator*(double value, const Matrix& m) {
    Matrix result(m.getRows(), m.getCols());
    for (size_t i = 0; i < m.getRows(); i++)
        for (size_t j = 0; j < m.getCols(); j++)
            result(i, j) = value * m(i, j);
    return result;
}

Matrix operator/(double value, const Matrix& m) {
    return value * m.inverse();
}
