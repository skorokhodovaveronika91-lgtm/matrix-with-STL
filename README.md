STL-based Matrix Library

A comprehensive C++ library for matrix operations, developed as a university term project. This library leverages the Power of the C++ Standard Template Library (STL) to provide a robust and memory-safe way to handle linear algebra tasks.
📌 Project Overview

The goal of this project was to implement a Matrix data structure that supports a wide range of mathematical operations while ensuring efficient memory management using std::vector.
🚀 Key Features

    Memory Management: Built using std::vector<std::vector<double>> for automatic memory handling.

    Comprehensive Arithmetic:

        Matrix-Matrix and Matrix-Scalar addition, subtraction, multiplication, and division.

        Compound assignment operators (+=, -=).

        Prefix and postfix increment/decrement operators (++, --).

    Linear Algebra:

        Determinant calculation.

        Minor matrix generation.

        Matrix inversion.

    Operator Overloading:

        () operator for intuitive element access with bounds checking.

        == and != for logical comparisons.

        Stream operators for easy I/O (input() and print() methods).

        Explicit conversion to double (returns the sum of all elements).

🛠 Tech Stack

    Language: C++11 or higher

    Libraries: Standard Template Library (STL)

    Tools: Designed for cross-platform compatibility (Windows/Linux).

📂 File Structure

    matrix.h: Header file containing the class definition.

    matrix.cpp: Implementation of the matrix logic and operators.

    main.cpp: Entry point with demonstration cases and error handling.
