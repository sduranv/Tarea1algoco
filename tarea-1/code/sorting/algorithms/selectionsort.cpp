// selection_sort.cpp
/**
 * @file selection_sort.cpp
 * @brief Implementación optimizada del algoritmo Selection Sort (bidireccional).
 *
 * Fuentes:
 *  - Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). _Introduction to Algorithms_ (3rd ed.), Chapter 2: Sorting and Order Statistics.
 *  - GeeksforGeeks. "Selection Sort." https://www.geeksforgeeks.org/selection-sort/
 *  - Wikipedia. "Selection sort." https://en.wikipedia.org/wiki/Selection_sort
 *
 * Bibliografía adicional:
 *  - Sedgewick, R., & Wayne, K. (2011). _Algorithms_ (4th ed.). Addison-Wesley.
 *  - MIT OpenCourseWare. "6.006 Introduction to Algorithms" Lecture on Selection Sort.
 *
 * Nota:
 *  - Implementación generada por ChatGPT (modelo OpenAI o4-mini).
 */
#include <iostream>
#include <algorithm>
using namespace std;

// Función que implementa el algoritmo Selection Sort optimizado
void selectionSort(int arr[], int n) {
    // Casos especiales
    if (n <= 1) return;
    
    // Versión bidireccional: encuentra tanto el mínimo como el máximo en cada pasada
    for (int i = 0; i < n/2; i++) {
        int min_index = i;
        int max_index = i;
        
        // Encuentra el mínimo y el máximo en una sola pasada
        for (int j = i + 1; j < n - i; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
            if (arr[j] > arr[max_index]) {
                max_index = j;
            }
        }
        
        // Intercambia el mínimo con el inicio
        if (min_index != i) {
            swap(arr[i], arr[min_index]);
            
            // Si el máximo estaba en la posición i, actualiza su índice
            if (max_index == i) {
                max_index = min_index;
            }
        }
        
        // Intercambia el máximo con el final
        if (max_index != n - 1 - i) {
            swap(arr[n - 1 - i], arr[max_index]);
        }
    }
    
    // Si n es impar, ordena el elemento central
    if (n % 2 == 1) {
        int mid = n / 2;
        int min_index = mid;
        
        for (int j = mid + 1; j < n; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        
        if (min_index != mid) {
            swap(arr[mid], arr[min_index]);
        }
    }
}

/*
 // (Opción: Para pruebas independientes, se puede descomentar este main)
int main() {
    int arr[] = {64, 25, 12, 22, 11};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    cout << "Arreglo original: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    
    selectionSort(arr, n);
    
    cout << "Arreglo ordenado: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    
    return 0;
}
*/
