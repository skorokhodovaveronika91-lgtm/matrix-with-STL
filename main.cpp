#include <iostream>
#include "matrix.h"
#include <clocale>

#ifdef _WIN32
#include <Windows.h>
#endif

int main() {

#ifdef _WIN32

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

#endif

    std::setlocale(LC_ALL, "Russian");

    try {
        Matrix A;
        std::cout << "Введите матрицу A:\n";
        A.input();

        std::cout << "\nМатрица A:\n";
        A.print();

        //копирование
        Matrix B = A;
        std::cout << "\nМатрица B после присваивания A (B = A):\n";
        B.print();

        Matrix C;
        std::cout << "\nВведите матрицу C:\n";
        C.input();

        std::cout << "\nМатрица C:\n";
        C.print();

        //арифметика

        //сложение матриц
        try {
            std::cout << "\nСложение матриц (A + C):\n";
            Matrix sum = A + C;
            sum.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка сложения: " << e.what() << "\n";
        }

        //Сложение с числом
        try {
            double k;
            std::cout << "\nВведите число для A + k: ";
            std::cin >> k;

            Matrix res = A + k;
            std::cout << "\nРезультат (A + " << k << "):\n";
            res.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }

        //Вычитание 
        try {
            std::cout << "\nВычитание (A - C):\n";
            Matrix diff = A - C;
            diff.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка вычитания: " << e.what() << "\n";
        }

        //Вычитание числа 
        try {
            double k;
            std::cout << "\nВведите число для A - k: ";
            std::cin >> k;

            Matrix res = A - k;
            res.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }

        //Умножение матриц 
        try {
            std::cout << "\nУмножение (A * C):\n";
            Matrix res = A * C;
            res.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка умножения: " << e.what() << "\n";
        }

        //Умножение на число
        try {
            double k;
            std::cout << "\nВведите число для A * k: ";
            std::cin >> k;

            Matrix res = A * k;
            res.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }

        //Деление матриц 
        try {
            std::cout << "\nДеление (A / C = A * C^{-1}):\n";
            Matrix res = A / C;
            res.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка деления матриц: " << e.what() << "\n";
        }

        //Деление на число 
        try {
            double k;
            std::cout << "\nВведите число для A / k: ";
            std::cin >> k;

            Matrix res = A / k;
            res.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка деления на число: " << e.what() << "\n";
        }


        //Арифметика с накоплением

        // A += C 
        try {
            Matrix temp = A;
            temp += C;
            std::cout << "\nA += C:\n";
            temp.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка A += C: " << e.what() << "\n";
        }

        //A += k
        try {
            double k;
            std::cout << "\nВведите число для A += k: ";
            std::cin >> k;

            Matrix temp = A;
            temp += k;
            std::cout << "A += " << k << ":\n";
            temp.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка A += k: " << e.what() << "\n";
        }

        //A -= C
        try {
            Matrix temp = A;
            temp -= C;
            std::cout << "\nA -= C:\n";
            temp.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка A -= C: " << e.what() << "\n";
        }

        //A -= k
        try {
            double k;
            std::cout << "\nВведите число для A -= k: ";
            std::cin >> k;

            Matrix temp = A;
            temp -= k;
            std::cout << "A -= " << k << ":\n";
            temp.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка A -= k: " << e.what() << "\n";
        }

        //Инкременты

        //Префиксный ++
        try {
            Matrix temp = A;
            ++temp;
            std::cout << "\nПрефиксный ++A:\n";
            temp.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка ++A: " << e.what() << "\n";
        }

        //Постфиксный ++ 
        try {
            Matrix temp = A;
            temp++;
            std::cout << "\nПостфиксный A++:\n";
            temp.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка A++: " << e.what() << "\n";
        }

        //Декременты

        // Префиксный --
        try {
            Matrix temp = A;
            --temp;
            std::cout << "\nПрефиксный --A:\n";
            temp.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка --A: " << e.what() << "\n";
        }

        // Постфиксный -- 
        try {
            Matrix temp = A;
            temp--;
            std::cout << "\nПостфиксный A--:\n";
            temp.print();
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка A--: " << e.what() << "\n";
        }

        
        //логическе операторы
        std::cout << "\nПроверка логических операторов с матрицей C:\n";
        try {
            std::cout << "A == C: " << (A == C) << "\n";
            std::cout << "A != C: " << (A != C) << "\n";
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка сравнения матриц: " << e.what() << "\n";
        }

        //Оператор доступа к элементу

        try {
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка доступа A(i,j): " << e.what() << "\n";
        }

        //Преобразование типа в double

        try {
            static_cast<double>(A);  
        }
        catch (const std::exception& e) {
            std::cerr << "Ошибка operator double(): " << e.what() << "\n";
        }

    }
    catch (const std::exception& e) {
        std::cerr << "\nКритическая ошибка: " << e.what() << "\n";
    }

    std::cout << "\nПрограмма завершена корректно.\n";
    return 0;
}
