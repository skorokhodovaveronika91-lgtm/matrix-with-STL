#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>

class Matrix {
private:
    size_t rows;
    size_t cols;
    std::vector<std::vector<double>> data;

public:
    // Конструкторы, деструктор
    Matrix();
    Matrix(size_t rows, size_t cols, double value = 0.0);
    Matrix(const Matrix& other);

    ~Matrix();

    // Геттеры размеров
    size_t getRows() const;
    size_t getCols() const;

    //Присваивание
    Matrix& operator=(const Matrix& other);

    //Ввод/вывод
    void input();
    void print() const;

    //Доступ к элементу
    double& operator()(size_t i, size_t j);
    double operator()(size_t i, size_t j) const;

    //Преобразование типов
    explicit operator double() const;

    //Арифметика
    Matrix operator+(const Matrix& other) const;
    Matrix operator+(double value) const;

    Matrix operator-(const Matrix& other) const;
    Matrix operator-(double value) const;

    Matrix operator*(const Matrix& other) const;
    Matrix operator*(double value) const;

    Matrix operator/(double value) const;
    Matrix operator/(const Matrix& other) const;

    //Определитель и обратная
    Matrix get_minor(size_t r, size_t c) const;
    double determinant() const;
    Matrix inverse() const;

    //С накоплением
    Matrix& operator+=(const Matrix& other);
    Matrix& operator+=(double value);

    Matrix& operator-=(const Matrix& other);
    Matrix& operator-=(double value);

    //Инкременты
    Matrix& operator++();     //префиксный
    Matrix operator++(int);   //постфиксный

    //Декременты
    Matrix& operator--();       //префиксный
    Matrix operator--(int);     //постфиксный

    //Логические операторы
    bool operator==(const Matrix& other) const;
    bool operator!=(const Matrix& other) const;

};

//(базовый тип + Matrix)
Matrix operator+(double value, const Matrix& m);
Matrix operator-(double value, const Matrix& m);
Matrix operator*(double value, const Matrix& m);
Matrix operator/(double value, const Matrix& m);

#endif
