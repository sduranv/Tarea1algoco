#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <chrono>
#include <filesystem>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/select.h>
#include <cstdlib>
#include <cstring>
#include <csignal>
#include <functional>
#include <string>
#include <algorithm>

using namespace std;
namespace fs = std::filesystem;

// Declaraciones de las funciones implementadas en los otros archivos
void mergeSort(int arr[], int left, int right);
void quickSort(int arr[], int low, int high);
void selectionSort(int arr[], int n);

// Tiempo límite para cada ejecución (20 minutos)
constexpr int TIMEOUT_SEC = 1200;

// Directorios para guardar los archivos CSV de salida y resultados ordenados
const fs::path measurements_dir = "data/measurements";
const fs::path output_dir = "data/array_output";
const fs::path merge_sort_dir = output_dir / "merge_sort";
const fs::path quick_sort_dir = output_dir / "quick_sort";
const fs::path selection_sort_dir = output_dir / "selection_sort";
const fs::path std_sort_dir = output_dir / "std_sort";

// Estructura para almacenar el resultado de la ejecución
struct SortResult {
    bool completed;     // true si se completó en tiempo; false si ocurrió timeout
    long duration;      // tiempo de ejecución en microsegundos
    long memory;        // delta de memoria en KB
};

// Función para leer un arreglo de enteros desde un archivo
vector<int> readArrayFromFile(const fs::path& filepath) {
    vector<int> arr;
    ifstream infile(filepath);
    if (!infile.is_open()) {
        cerr << "Error abriendo el archivo " << filepath << "\n";
        return arr;
    }
    int num;
    while (infile >> num)
        arr.push_back(num);
    infile.close();
    return arr;
}

// Función auxiliar que ejecuta una función de ordenamiento en un proceso hijo
// utilizando fork y pipe. La función sortFunc se encarga de realizar el algoritmo.
SortResult runSortWithFork(function<void()> sortFunc) {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }
    
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    
    if (pid == 0) {
        // PROCESO HIJO
        close(pipefd[0]);  // Cerrar extremo de lectura en el hijo

        struct rusage usage_start, usage_end;
        getrusage(RUSAGE_SELF, &usage_start);
        auto start = chrono::high_resolution_clock::now();
        
        // Ejecutar el algoritmo (la lambda sortFunc)
        sortFunc();
        
        auto end = chrono::high_resolution_clock::now();
        getrusage(RUSAGE_SELF, &usage_end);
        
        long duration = chrono::duration_cast<chrono::microseconds>(end - start).count();
        long memory_delta = usage_end.ru_maxrss - usage_start.ru_maxrss;
        
        // Preparar buffer con el resultado: "duration,memory"
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "%ld,%ld", duration, memory_delta);
        write(pipefd[1], buffer, strlen(buffer));
        close(pipefd[1]);
        exit(0);
    } 
    else {
        // PROCESO PADRE
        close(pipefd[1]);  // Cerrar extremo de escritura en el padre

        // Esperar datos en la pipe usando select() con timeout
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(pipefd[0], &readfds);
        struct timeval tv;
        tv.tv_sec = TIMEOUT_SEC;
        tv.tv_usec = 0;
        
        int ret = select(pipefd[0] + 1, &readfds, NULL, NULL, &tv);
        SortResult result;
        if (ret == 0) {
            // Timeout: no se recibió resultado en TIMEOUT_SEC segundos.
            cout << "Timed out.\n";
            kill(pid, SIGKILL);  // Matar al proceso hijo
            waitpid(pid, NULL, 0);  // Esperar a que el hijo termine
            result.completed = false;
        } else if (ret < 0) {
            perror("select");
            result.completed = false;
        } else {
            // Se recibieron datos. Leer el resultado del pipe.
            char buffer[128];
            ssize_t n = read(pipefd[0], buffer, sizeof(buffer) - 1);
            buffer[n] = '\0';
            long duration, memory;
            sscanf(buffer, "%ld,%ld", &duration, &memory);
            result.duration = duration;
            result.memory = memory;
            result.completed = true;
            waitpid(pid, NULL, 0);  // Esperar a que el hijo termine
        }
        close(pipefd[0]);
        return result;
    }
}

// Función para guardar un arreglo ordenado en un archivo
void saveArrayToFile(const vector<int>& arr, const fs::path& filepath) {
    ofstream outfile(filepath);
    if (!outfile.is_open()) {
        cerr << "Error al abrir el archivo para escritura: " << filepath << "\n";
        return;
    }
    for (int num : arr) {
        outfile << num << " ";
    }
    outfile << "\n";
    outfile.close();
}

// --------------------------
// Funciones de prueba para cada algoritmo
// --------------------------

// Prueba de MergeSort
void runMergeSortTests(const fs::path& input_dir) {
    fs::path csvPath = measurements_dir / "merge_sort_results.csv";
    ofstream csv(csvPath);
    if (!csv.is_open()) {
        cerr << "No se pudo abrir " << csvPath << " para escribir los resultados.\n";
        return;
    }
    csv << "Filename,N,TimeMicrosec,MemoryDeltaKB\n";
    
    for (const auto& entry : fs::directory_iterator(input_dir)) {
        if (!(entry.is_regular_file() && entry.path().extension() == ".txt"))
            continue;
        fs::path filepath = entry.path();
        vector<int> originalData = readArrayFromFile(filepath);
        int N = originalData.size();
        if (N == 0) {
            cout << "Archivo vacío: " << filepath.filename() << "\n";
            continue;
        }
        
        vector<int> dataMerge = originalData;
        cout << "Procesando MergeSort para " << filepath.filename() << " (N=" << N << ")... ";
        
        SortResult result = runSortWithFork([data = move(dataMerge), N, filepath]() mutable {
            mergeSort(data.data(), 0, N - 1);
            fs::path output_path = merge_sort_dir / filepath.filename();
            saveArrayToFile(data, output_path);
        });
        
        if (!result.completed) {
            cout << "Timed out.\n";
            csv << filepath.filename() << "," << N << ",TIMEOUT,TIMEOUT\n";
        } else {
            cout << "Tiempo: " << result.duration << " us, Memoria delta: " << result.memory << " KB\n";
            csv << filepath.filename() << "," << N << "," << result.duration << "," << result.memory << "\n";
        }
    }
    csv.close();
    cout << "Resultados guardados en " << csvPath << "\n";
}

// Prueba de QuickSort
void runQuickSortTests(const fs::path& input_dir) {
    fs::path csvPath = measurements_dir / "quick_sort_results.csv";
    ofstream csv(csvPath);
    if (!csv.is_open()) {
        cerr << "No se pudo abrir " << csvPath << " para escribir los resultados.\n";
        return;
    }
    csv << "Filename,N,TimeMicrosec,MemoryDeltaKB\n";
    
    for (const auto& entry : fs::directory_iterator(input_dir)) {
        if (!(entry.is_regular_file() && entry.path().extension() == ".txt"))
            continue;
        fs::path filepath = entry.path();
        vector<int> originalData = readArrayFromFile(filepath);
        int N = originalData.size();
        if (N == 0) {
            cout << "Archivo vacío: " << filepath.filename() << "\n";
            continue;
        }
        
        vector<int> dataQuick = originalData;
        cout << "Procesando QuickSort para " << filepath.filename() << " (N=" << N << ")... ";
        
        SortResult result = runSortWithFork([data = move(dataQuick), N, filepath]() mutable {
            quickSort(data.data(), 0, N - 1);
            fs::path output_path = quick_sort_dir / filepath.filename();
            saveArrayToFile(data, output_path);
        });
        
        if (!result.completed) {
            cout << "Timed out.\n";
            csv << filepath.filename() << "," << N << ",TIMEOUT,TIMEOUT\n";
        } else {
            cout << "Tiempo: " << result.duration << " us, Memoria delta: " << result.memory << " KB\n";
            csv << filepath.filename() << "," << N << "," << result.duration << "," << result.memory << "\n";
        }
    }
    csv.close();
    cout << "Resultados guardados en " << csvPath << "\n";
}

// Prueba de SelectionSort
void runSelectionSortTests(const fs::path& input_dir) {
    fs::path csvPath = measurements_dir / "selection_sort_results.csv";
    ofstream csv(csvPath);
    if (!csv.is_open()) {
        cerr << "No se pudo abrir " << csvPath << " para escribir los resultados.\n";
        return;
    }
    csv << "Filename,N,TimeMicrosec,MemoryDeltaKB\n";
    
    for (const auto& entry : fs::directory_iterator(input_dir)) {
        if (!(entry.is_regular_file() && entry.path().extension() == ".txt"))
            continue;
        fs::path filepath = entry.path();
        vector<int> originalData = readArrayFromFile(filepath);
        int N = originalData.size();
        if (N == 0) {
            cout << "Archivo vacío: " << filepath.filename() << "\n";
            continue;
        }
        
        vector<int> dataSelection = originalData;
        cout << "Procesando SelectionSort para " << filepath.filename() << " (N=" << N << ")... ";
        
        SortResult result = runSortWithFork([data = move(dataSelection), N, filepath]() mutable {
            selectionSort(data.data(), N);
            fs::path output_path = selection_sort_dir / filepath.filename();
            saveArrayToFile(data, output_path);
        });
        
        if (!result.completed) {
            cout << "Timed out.\n";
            csv << filepath.filename() << "," << N << ",TIMEOUT,TIMEOUT\n";
        } else {
            cout << "Tiempo: " << result.duration << " us, Memoria delta: " << result.memory << " KB\n";
            csv << filepath.filename() << "," << N << "," << result.duration << "," << result.memory << "\n";
        }
    }
    csv.close();
    cout << "Resultados guardados en " << csvPath << "\n";
}

// Prueba de std::sort
void runStdSortTests(const fs::path& input_dir) {
    fs::path csvPath = measurements_dir / "std_sort_results.csv";
    ofstream csv(csvPath);
    if (!csv.is_open()) {
        cerr << "No se pudo abrir " << csvPath << " para escribir los resultados.\n";
        return;
    }
    csv << "Filename,N,TimeMicrosec,MemoryDeltaKB\n";
    
    for (const auto& entry : fs::directory_iterator(input_dir)) {
        if (!(entry.is_regular_file() && entry.path().extension() == ".txt"))
            continue;
        fs::path filepath = entry.path();
        vector<int> originalData = readArrayFromFile(filepath);
        int N = originalData.size();
        if (N == 0) {
            cout << "Archivo vacío: " << filepath.filename() << "\n";
            continue;
        }
        
        vector<int> dataStdSort = originalData;
        cout << "Procesando std::sort para " << filepath.filename() << " (N=" << N << ")... ";
        
        SortResult result = runSortWithFork([data = move(dataStdSort), filepath]() mutable {
            sort(data.begin(), data.end());
            fs::path output_path = std_sort_dir / filepath.filename();
            saveArrayToFile(data, output_path);
        });
        
        if (!result.completed) {
            cout << "Timed out.\n";
            csv << filepath.filename() << "," << N << ",TIMEOUT,TIMEOUT\n";
        } else {
            cout << "Tiempo: " << result.duration << " us, Memoria delta: " << result.memory << " KB\n";
            csv << filepath.filename() << "," << N << "," << result.duration << "," << result.memory << "\n";
        }
    }
    csv.close();
    cout << "Resultados guardados en " << csvPath << "\n";
}

int main() {
    // Directorio de entrada
    fs::path input_dir = "data/array_input";
    
    if (!fs::exists(input_dir)) {
        cerr << "El directorio " << input_dir << " no existe.\n";
        return 1;
    }
    
    // Crear los directorios de salida si no existen
    fs::create_directories(measurements_dir);
    fs::create_directories(merge_sort_dir);
    fs::create_directories(quick_sort_dir);
    fs::create_directories(selection_sort_dir);
    fs::create_directories(std_sort_dir);
    
    cout << "Ejecutando pruebas para Merge Sort...\n";
    runMergeSortTests(input_dir);
    
    cout << "\nEjecutando pruebas para Quick Sort (optimizado)...\n";
    runQuickSortTests(input_dir);
    
    cout << "\nEjecutando pruebas para Selection Sort (optimizado)...\n";
    runSelectionSortTests(input_dir);
    
    cout << "\nEjecutando pruebas para std::sort...\n";
    runStdSortTests(input_dir);
    
    cout << "\nTodas las pruebas completadas.\n";
    cout << "Resultados de mediciones guardados en " << measurements_dir << "\n";
    cout << "Arreglos ordenados guardados en " << output_dir << "\n";
    return 0;
}
