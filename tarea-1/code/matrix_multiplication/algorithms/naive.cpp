// naive_multiplication.cpp
/**
 * @file naive_multiplication.cpp
 * @brief Implementación naive (triple bucle) para multiplicación de matrices cuadradas.
 *
 * Fuentes:
 *  - Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). _Introduction to Algorithms_ (3rd ed.), Chapter 28: Matrix operations.
 *  - GeeksforGeeks. "Matrix Multiplication." https://www.geeksforgeeks.org/matrix-multiplication-c-cpp/
 *  - Wikipedia. "Matrix multiplication." https://en.wikipedia.org/wiki/Matrix_multiplication
 *
 * Bibliografía adicional:
 *  - Strang, G. (2009). _Introduction to Linear Algebra_. Wellesley-Cambridge Press.
 *  - MIT OpenCourseWare. "18.06 Linear Algebra (2010). Lecture 12: Matrix multiplication."
 *
 * Nota:
 *  - Implementación generada por ChatGPT (modelo OpenAI o4-mini).
 */
#include <iostream>
#include <vector>
using namespace std;

typedef vector<vector<int>> Matrix;

namespace {
// Función para multiplicar dos matrices usando el algoritmo naive (triple bucle)
Matrix naive_multiply(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<int>(n, 0));
    
    // Triple bucle para multiplicación de matrices
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    
    return C;
}
} // Fin del namespace anónimo

// Función pública que verifica las condiciones de entrada
Matrix naive(const Matrix &A, const Matrix &B) {
    int n = A.size();
    
    // Verificar que las matrices sean cuadradas y del mismo tamaño
    if (A.empty() || B.empty() || A[0].size() != n || B.size() != n || B[0].size() != n) {
        throw runtime_error("Las matrices deben ser cuadradas y del mismo tamaño");
    }
    
    // Verificar que la dimensión sea potencia de 2 (para mantener consistencia con Strassen)
    if ((n & (n - 1)) != 0) {
        throw runtime_error("La dimensión de las matrices debe ser potencia de 2");
    }
    
    return naive_multiply(A, B);
} 