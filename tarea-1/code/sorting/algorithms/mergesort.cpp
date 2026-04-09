// merge_sort.cpp
/**
 * @file merge_sort.cpp
 * @brief Implementación del algoritmo Merge Sort.
 *
 * Fuentes:
 *  - Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). _Introduction to Algorithms_ (3rd ed.), Chapter 2: Sorting and Order Statistics.
 *  - GeeksforGeeks. "Merge Sort." https://www.geeksforgeeks.org/merge-sort/
 *  - Wikipedia. "Merge sort." https://en.wikipedia.org/wiki/Merge_sort
 *
 * Bibliografía adicional:
 *  - Sedgewick, R., & Wayne, K. (2011). _Algorithms_ (4th ed.). Addison-Wesley.
 *  - MIT OpenCourseWare. "6.006 Introduction to Algorithms" Lecture on Merge Sort.
 *
 * Nota:
 *  - Implementación generada por ChatGPT (modelo OpenAI o4-mini).
 */
#include <iostream>
using namespace std;

// Función para combinar dos subarreglos ordenados
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    // Creación de arreglos temporales
    int* L = new int[n1];
    int* R = new int[n2];
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    // Mezcla de los arreglos temporales en el arreglo original
    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    
    // Copiando los elementos restantes de L, si hay
    while (i < n1)
        arr[k++] = L[i++];
    
    // Copiando los elementos restantes de R, si hay
    while (j < n2)
        arr[k++] = R[j++];
    
    delete[] L;
    delete[] R;
}

// Función recursiva que implementa Merge Sort
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

/*  
// Si se desea una prueba independiente, se puede habilitar el main
int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    cout << "Arreglo original: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    
    mergeSort(arr, 0, n - 1);
    
    cout << "Arreglo ordenado: ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
    
    return 0;
}
*/
