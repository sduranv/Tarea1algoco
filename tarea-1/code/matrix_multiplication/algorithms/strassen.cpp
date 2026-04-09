// strassen_multiplication.cpp
/**
 * @file strassen_multiplication.cpp
 * @brief Implementación del algoritmo de multiplicación de matrices de Strassen.
 *
 * Fuentes:
 *  - Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). _Introduction to Algorithms_ (3rd ed.), Chapter 28: Matrix operations.
 *  - Strassen, V. (1969). "Gaussian elimination is not optimal." Numerische Mathematik.
 *  - Wikipedia. "Strassen algorithm." https://en.wikipedia.org/wiki/Strassen_algorithm
 *
 * Bibliografía adicional:
 *  - Kesheng Wu & John E. Savage. "Improving Strassen's Matrix Multiplication." Journal of Computer and System Sciences.
 *  - MIT OpenCourseWare. "18.06 Linear Algebra (2010). Lecture 12: Strassen's algorithm."
 *
 * Nota:
 *  - Implementación generada por ChatGPT (modelo OpenAI o4-mini).
 */
#include <iostream>
#include <vector>
using namespace std;

typedef vector<vector<int>> Matrix;

namespace {
// Umbral para cambiar a multiplicación naive
const int STRASSEN_THRESHOLD = 64;

// Multiplicación naive para matrices pequeñas
Matrix naiveMultiply(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

// Función para sumar dos matrices de igual dimensión (con enlace interno)
Matrix add(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

// Función para restar dos matrices de igual dimensión (con enlace interno)
Matrix subtract(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
    return C;
}

// Función para extraer submatriz
void getSubMatrix(const Matrix &A, Matrix &sub, int row, int col, int size) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            sub[i][j] = A[i + row][j + col];
}

// Función para combinar submatrices en la matriz resultado
void combineSubMatrices(Matrix &C, const Matrix &C11, const Matrix &C12, 
                       const Matrix &C21, const Matrix &C22, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            C[i][j] = C11[i][j];
            C[i][j + size] = C12[i][j];
            C[i + size][j] = C21[i][j];
            C[i + size][j + size] = C22[i][j];
        }
    }
}

// Función recursiva que implementa la multiplicación de matrices usando el algoritmo de Strassen
Matrix strassen_recursive(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<int>(n, 0));

    // Usar multiplicación naive para matrices pequeñas
    if (n <= STRASSEN_THRESHOLD) {
        return naiveMultiply(A, B);
    }
    
    int newSize = n / 2;
    
    // Crear submatrices
    Matrix A11(newSize, vector<int>(newSize));
    Matrix A12(newSize, vector<int>(newSize));
    Matrix A21(newSize, vector<int>(newSize));
    Matrix A22(newSize, vector<int>(newSize));
    Matrix B11(newSize, vector<int>(newSize));
    Matrix B12(newSize, vector<int>(newSize));
    Matrix B21(newSize, vector<int>(newSize));
    Matrix B22(newSize, vector<int>(newSize));
    
    // Extraer submatrices
    getSubMatrix(A, A11, 0, 0, newSize);
    getSubMatrix(A, A12, 0, newSize, newSize);
    getSubMatrix(A, A21, newSize, 0, newSize);
    getSubMatrix(A, A22, newSize, newSize, newSize);
    getSubMatrix(B, B11, 0, 0, newSize);
    getSubMatrix(B, B12, 0, newSize, newSize);
    getSubMatrix(B, B21, newSize, 0, newSize);
    getSubMatrix(B, B22, newSize, newSize, newSize);
    
    // Cálculo de las 7 multiplicaciones recursivas
    Matrix M1 = strassen_recursive(add(A11, A22), add(B11, B22));
    Matrix M2 = strassen_recursive(add(A21, A22), B11);
    Matrix M3 = strassen_recursive(A11, subtract(B12, B22));
    Matrix M4 = strassen_recursive(A22, subtract(B21, B11));
    Matrix M5 = strassen_recursive(add(A11, A12), B22);
    Matrix M6 = strassen_recursive(subtract(A21, A11), add(B11, B12));
    Matrix M7 = strassen_recursive(subtract(A12, A22), add(B21, B22));
    
    // Calcular las submatrices del resultado
    Matrix C11 = add(subtract(add(M1, M4), M5), M7);
    Matrix C12 = add(M3, M5);
    Matrix C21 = add(M2, M4);
    Matrix C22 = add(subtract(add(M1, M3), M2), M6);
    
    // Combinar las submatrices en el resultado final
    combineSubMatrices(C, C11, C12, C21, C22, newSize);
    
    return C;
}
} // Fin del namespace anónimo

// Función pública que verifica que la dimensión sea potencia de 2
Matrix strassen(const Matrix &A, const Matrix &B) {
    int n = A.size();
    
    // Verificar que las matrices sean cuadradas y del mismo tamaño
    if (A.empty() || B.empty() || A[0].size() != n || B.size() != n || B[0].size() != n) {
        throw runtime_error("Las matrices deben ser cuadradas y del mismo tamaño");
    }
    
    // Verificar que la dimensión sea potencia de 2
    if ((n & (n - 1)) != 0) {
        throw runtime_error("La dimensión de las matrices debe ser potencia de 2");
    }
    
    return strassen_recursive(A, B);
}

/*
// (Opción: Para pruebas independientes, se puede descomentar este main)
int main() {
    // Definir el tamaño de la matriz (debe ser potencia de 2, ej.: 4x4)
    int n = 4;
    Matrix A = {
        {1,  2,  3,  4},
        {5,  6,  7,  8},
        {9, 10, 11, 12},
        {13,14, 15, 16}
    };
    Matrix B = {
        {17,18,19,20},
        {21,22,23,24},
        {25,26,27,28},
        {29,30,31,32}
    };
    
    Matrix C = strassen(A, B);
    
    cout << "Resultado de la multiplicacion de matrices con Strassen:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << C[i][j] << "\t";
        }
        cout << endl;
    }
    
    return 0;
}
*/

