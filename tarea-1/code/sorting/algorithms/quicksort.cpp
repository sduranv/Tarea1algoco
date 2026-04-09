// quick_sort.cpp
/**
 * @file quick_sort.cpp
 * @brief Implementación del algoritmo Quick Sort optimizado, usando mediana de tres para seleccionar pivote y cambio a Insertion Sort en subarreglos pequeños.
 *
 * Fuentes:
 *  - Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). _Introduction to Algorithms_ (3rd ed.), Chapter 7: Quick Sort.
 *  - GeeksforGeeks. "Quick Sort." https://www.geeksforgeeks.org/quick-sort/
 *  - Wikipedia. "Quicksort." https://en.wikipedia.org/wiki/Quicksort
 *
 * Bibliografía adicional:
 *  - Sedgewick, R., & Wayne, K. (2011). _Algorithms_ (4th ed.). Addison-Wesley.
 *  - MIT OpenCourseWare. "6.046 Design and Analysis of Algorithms" Lecture on Quick Sort.
 *
 * Nota:
 *  - Implementación generada por ChatGPT (modelo OpenAI o4-mini).
 */

#include <iostream>
#include <algorithm>
using namespace std;

// Umbral para cambiar a inserción sort en subarreglos pequeños
const int INSERTION_SORT_THRESHOLD = 10;

// Función para ordenar subarreglos pequeños con inserción sort
void insertionSort(int arr[], int low, int high) {
    for (int i = low + 1; i <= high; i++) {
        int key = arr[i];
        int j = i - 1;
        
        // Mover elementos mayores que key una posición adelante
        while (j >= low && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Función para seleccionar un buen pivote (mediana de tres)
int medianOfThree(int arr[], int low, int high) {
    int mid = low + (high - low) / 2;
    
    // Ordenar low, mid, high
    if (arr[low] > arr[mid])
        swap(arr[low], arr[mid]);
    if (arr[low] > arr[high])
        swap(arr[low], arr[high]);
    if (arr[mid] > arr[high])
        swap(arr[mid], arr[high]);
    
    // Colocar el pivote en high-1
    swap(arr[mid], arr[high - 1]);
    return arr[high - 1];
}

// Función que particiona el arreglo y retorna el índice del pivote
int partition(int arr[], int low, int high) {
    // Seleccionar pivote usando mediana de tres
    int pivot = medianOfThree(arr, low, high);
    
    int i = low;
    int j = high - 1;
    
    while (true) {
        // Encontrar elemento mayor o igual que el pivote desde la izquierda
        while (arr[++i] < pivot);
        
        // Encontrar elemento menor o igual que el pivote desde la derecha
        while (j > i && arr[--j] > pivot);
        
        // Si los índices se cruzan, salir del bucle
        if (i >= j)
            break;
            
        // Intercambiar elementos
        swap(arr[i], arr[j]);
    }
    
    // Colocar el pivote en su posición final
    swap(arr[i], arr[high - 1]);
    return i;
}

// Función recursiva de Quick Sort optimizada
void quickSort(int arr[], int low, int high) {
    // Usar inserción sort para subarreglos pequeños
    if (high - low < INSERTION_SORT_THRESHOLD) {
        insertionSort(arr, low, high);
        return;
    }
    
    // Particionar el arreglo
    int pi = partition(arr, low, high);
    
    // Ordenar recursivamente las dos partes
    quickSort(arr, low, pi - 1);
    quickSort(arr, pi + 1, high);
}

/*
 // (Opción: Para pruebas independientes, se puede descomentar este main)
int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    cout << "Arreglo original: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    
    quickSort(arr, 0, n - 1);
    
    cout << "Arreglo ordenado: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    
    return 0;
}
*/
