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

// Tiempo límite para cada ejecución (5 segundos)
constexpr int TIMEOUT_SEC = 5;

// Directorios de input, mediciones y output de matrices resultantes
const fs::path input_dir = "/home/francisco/Escritorio/ALGOCO/INF221-2025-1-TAREA-1/code/matrix_multiplication/data/matrix_input";
const fs::path output_dir = "/home/francisco/Escritorio/ALGOCO/INF221-2025-1-TAREA-1/code/matrix_multiplication/data/measurements";
const fs::path matrix_output_dir = "/home/francisco/Escritorio/ALGOCO/INF221-2025-1-TAREA-1/code/matrix_multiplication/data/matrix_output";

// Declaraciones de funciones de algoritmos
using Matrix = vector<vector<int>>;
Matrix strassen(const Matrix &A, const Matrix &B);

// Función para escribir matriz en un archivo de texto
void writeMatrixToFile(const Matrix &C, const fs::path &filepath) {
    ofstream outfile(filepath);
    if (!outfile.is_open()) {
        cerr << "Error abriendo archivo de salida " << filepath << "\n";
        return;
    }
    int n = C.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            outfile << C[i][j] << (j + 1 < n ? ' ' : '\n');
        }
    }
    outfile.close();
}

// Función naive para multiplicar dos matrices cuadradas
Matrix naiveMultiplication(const Matrix &A, const Matrix &B) {
    int n = A.size();
    Matrix C(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

// ------------------------------
// Lectura de matrices desde archivo
// ------------------------------
pair<Matrix, Matrix> readMatricesFromFile(const fs::path &filepath) {
    ifstream infile(filepath);
    if (!infile.is_open()) {
        cerr << "Error abriendo el archivo " << filepath << "\n";
        return {Matrix(), Matrix()};
    }
    string filename = filepath.filename().string();
    int n;
    try {
        size_t pos = filename.find_first_of("_");
        if (pos != string::npos) {
            n = stoi(filename.substr(0, pos));
        } else {
            cerr << "No se pudo extraer la dimensión desde el nombre: " << filename << "\n";
            return {Matrix(), Matrix()};
        }
    } catch (...) {
        cerr << "Error extrayendo la dimensión desde el nombre: " << filename << "\n";
        return {Matrix(), Matrix()};
    }
    Matrix A(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (!(infile >> A[i][j])) {
                cerr << "Error leyendo elemento (" << i << "," << j << ") en " << filename << "\n";
                return {Matrix(), Matrix()};
            }
    infile.close();
    // Si el archivo solo contiene A, multiplicamos A por sí misma
    return {A, A};
}

// ------------------------------
// Medición de tiempo y memoria vía fork
// ------------------------------
struct SortResult {
    bool completed;
    long duration;
    long memory;
};

SortResult runMatrixMultiplicationWithFork(function<void()> multFunc) {
    int pipefd[2]; pipe(pipefd);
    pid_t pid = fork();
    if (pid == 0) {
        close(pipefd[0]);
        struct rusage usage_start, usage_end;
        getrusage(RUSAGE_SELF, &usage_start);
        auto start = chrono::high_resolution_clock::now();
        multFunc();
        auto end = chrono::high_resolution_clock::now();
        getrusage(RUSAGE_SELF, &usage_end);
        long duration = chrono::duration_cast<chrono::microseconds>(end - start).count();
        long memory_delta = usage_end.ru_maxrss - usage_start.ru_maxrss;
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "%ld,%ld", duration, memory_delta);
        write(pipefd[1], buffer, strlen(buffer));
        close(pipefd[1]);
        exit(0);
    }
    close(pipefd[1]);
    fd_set readfds; FD_ZERO(&readfds); FD_SET(pipefd[0], &readfds);
    struct timeval tv{TIMEOUT_SEC, 0};
    int ret = select(pipefd[0]+1, &readfds, nullptr, nullptr, &tv);
    SortResult result{false,0,0};
    if (ret == 0) {
        cout << "Timed out.\n";
        kill(pid, SIGKILL);
        waitpid(pid, nullptr, 0);
    } else if (ret > 0) {
        char buffer[128];
        ssize_t n = read(pipefd[0], buffer, sizeof(buffer)-1);
        buffer[n] = '\0';
        sscanf(buffer, "%ld,%ld", &result.duration, &result.memory);
        result.completed = true;
        waitpid(pid, nullptr, 0);
    } else {
        perror("select");
    }
    close(pipefd[0]);
    return result;
}

// ------------------------------
// Pruebas Naive
// ------------------------------
void runNaiveMatrixMultiplicationTests(const fs::path &input_dir) {
    fs::create_directories(matrix_output_dir);
    fs::path csvPath = output_dir / "naive_matrix_results.csv";
    ofstream csv(csvPath);
    csv << "Filename,Dimension,TimeMicrosec,MemoryDeltaKB\n";
    for (const auto &entry : fs::directory_iterator(input_dir)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt") continue;
        fs::path filepath = entry.path();
        auto [A, B] = readMatricesFromFile(filepath);
        if (A.empty()) continue;
        int n = A.size();
        cout << "Procesando Naive para " << filepath.filename() << " (n=" << n << ")... ";
        SortResult result = runMatrixMultiplicationWithFork([A,B,filepath](){
            Matrix C = naiveMultiplication(A, B);
            writeMatrixToFile(C, matrix_output_dir / (filepath.stem().string() + "_naive_output.txt"));
        });
        if (!result.completed) {
            csv << filepath.filename() << "," << n << ",TIMEOUT,TIMEOUT\n";
        } else {
            csv << filepath.filename() << "," << n << "," << result.duration << "," << result.memory << "\n";
        }
    }
    cout << "Resultados Naive guardados en " << csvPath << "\n";
}

// ------------------------------
// Pruebas Strassen
// ------------------------------
void runStrassenMatrixMultiplicationTests(const fs::path &input_dir) {
    fs::create_directories(matrix_output_dir);
    fs::path csvPath = output_dir / "strassen_matrix_results.csv";
    ofstream csv(csvPath);
    csv << "Filename,Dimension,TimeMicrosec,MemoryDeltaKB\n";
    for (const auto &entry : fs::directory_iterator(input_dir)) {
        if (!entry.is_regular_file() || entry.path().extension() != ".txt") continue;
        fs::path filepath = entry.path();
        auto [A, B] = readMatricesFromFile(filepath);
        if (A.empty()) continue;
        int n = A.size();
        cout << "Procesando Strassen para " << filepath.filename() << " (n=" << n << ")... ";
        SortResult result = runMatrixMultiplicationWithFork([A,B,filepath](){
            Matrix C = strassen(A, B);
            writeMatrixToFile(C, matrix_output_dir / (filepath.stem().string() + "_strassen_output.txt"));
        });
        if (!result.completed) {
            csv << filepath.filename() << "," << n << ",TIMEOUT,TIMEOUT\n";
        } else {
            csv << filepath.filename() << "," << n << "," << result.duration << "," << result.memory << "\n";
        }
    }
    cout << "Resultados Strassen guardados en " << csvPath << "\n";
}

int main() {
    if (!fs::exists(input_dir)) {
        cerr << "El directorio " << input_dir << " no existe.\n";
        return 1;
    }
    fs::create_directories(output_dir);
    fs::create_directories(matrix_output_dir);

    cout << "Ejecutando pruebas Naive...\n";
    runNaiveMatrixMultiplicationTests(input_dir);
    cout << "\nEjecutando pruebas Strassen...\n";
    runStrassenMatrixMultiplicationTests(input_dir);
    cout << "\nTodas las pruebas completadas. Resultados en " << output_dir << " y " << matrix_output_dir << "\n";
    return 0;
}
