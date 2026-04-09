import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Obtener el directorio del script actual
script_dir = os.path.dirname(os.path.abspath(__file__))
# Obtener el directorio raíz del proyecto (sorting)
root_dir = os.path.dirname(script_dir)

# Directorios de entrada y salida (relativos al directorio raíz)
input_dir = os.path.join(root_dir, 'data/measurements')
output_dir = os.path.join(root_dir, 'data/plots')

# Crear el directorio de salida si no existe
os.makedirs(output_dir, exist_ok=True)

# Lista de nombres de archivos CSV y sus etiquetas para la leyenda
algorithm_files = {
    "merge_sort_results.csv": "Merge Sort",
    "quick_sort_results.csv": "Quick Sort",
    "selection_sort_results.csv": "Selection Sort",
    "std_sort_results.csv": "std::sort"
}

# Lista para almacenar los DataFrames de cada algoritmo
dataframes = {}

# Valor para reemplazar TIMEOUT (un valor suficientemente grande, 10 veces más que el máximo tiempo normal esperado)
TIMEOUT_VALUE = 1e9  # Un valor muy grande en microsegundos (1000 segundos)

# Cargar y procesar cada archivo CSV
for csv_file, alg_name in algorithm_files.items():
    csv_path = os.path.join(input_dir, csv_file)
    if not os.path.exists(csv_path):
        print(f"Archivo {csv_path} no encontrado. Omitiendo.")
        continue

    try:
        df = pd.read_csv(csv_path)

        # Filtrar para incluir solo los tamaños de N especificados
        allowed_array_sizes = [10, 1000, 100000, 10000000]
        df = df[df['N'].isin(allowed_array_sizes)]
        if df.empty:
            print(f"No se encontraron datos para los tamaños especificados en {csv_path}. Omitiendo.")
            continue

        # Convertir las columnas a numéricas
        df["N"] = pd.to_numeric(df["N"], errors="coerce")
        
        # Para TimeMicrosec, reemplazar NaN (que eran TIMEOUT) con TIMEOUT_VALUE
        df["TimeMicrosec"] = pd.to_numeric(df["TimeMicrosec"], errors="coerce")
        df["TimeMicrosec"] = df["TimeMicrosec"].fillna(TIMEOUT_VALUE)  # Reemplazar NaN con valor de TIMEOUT
        
        df["MemoryDeltaKB"] = pd.to_numeric(df["MemoryDeltaKB"], errors="coerce")
        # Agregar columna de algoritmo
        df["Algorithm"] = alg_name
        dataframes[alg_name] = df
    except pd.errors.EmptyDataError:
        print(f"Archivo {csv_path} está vacío. Saltando.")
        continue

if not dataframes:
    print("No se encontraron datos para procesar.")
    exit(1)

# Combinar todos los DataFrames para los gráficos comparativos
combined_df = pd.concat(dataframes.values(), ignore_index=True)

# 1) Gráficos individuales de Tiempo vs N para cada algoritmo
for alg_name, df in dataframes.items():
    plt.figure(figsize=(10, 6))
    plt.scatter(df['N'], df['TimeMicrosec'], marker='o', color='blue', s=50)  # Solo puntos sin líneas
    plt.xlabel('Tamaño del arreglo (N)')
    plt.ylabel('Tiempo (microsegundos)')
    plt.title(f'Tiempo de Ejecución - {alg_name}')
    plt.grid(True, which='both', linestyle='--', linewidth=0.5)
    plt.xscale('log')
    plt.yscale('log')
    plt.tight_layout()
    plt.savefig(os.path.join(output_dir, f'tiempo_vs_n_{alg_name.replace(" ", "_").lower()}.png'))
    plt.close()

# 2) Gráficos individuales de Memoria vs N para cada algoritmo
for alg_name, df in dataframes.items():
    plt.figure(figsize=(10, 6))
    plt.scatter(df['N'], df['MemoryDeltaKB'], marker='o', color='green', s=50)  # Solo puntos sin líneas
    plt.xlabel('Tamaño del arreglo (N)')
    plt.ylabel('Uso de Memoria (KB)')
    plt.title(f'Uso de Memoria - {alg_name}')
    plt.grid(True, which='both', linestyle='--', linewidth=0.5)
    plt.xscale('log')
    plt.yscale('log')
    plt.tight_layout()
    plt.savefig(os.path.join(output_dir, f'memoria_vs_n_{alg_name.replace(" ", "_").lower()}.png'))
    plt.close()

# 3) Gráfico comparativo de Tiempo vs N para todos los algoritmos
plt.figure(figsize=(12, 7))
colors = ['blue', 'red', 'green', 'purple']
markers = ['o', 's', '^', 'D']

for i, (alg_name, df) in enumerate(dataframes.items()):
    plt.scatter(df['N'], df['TimeMicrosec'], 
             marker=markers[i % len(markers)], 
             color=colors[i % len(colors)], 
             s=50, alpha=0.8,
             label=alg_name)

plt.xlabel('Tamaño del arreglo (N)', fontsize=12)
plt.ylabel('Tiempo (microsegundos)', fontsize=12)
plt.title('Comparación de Tiempos de Ejecución', fontsize=14)
plt.legend(loc='best', fontsize=10)
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.xscale('log')
plt.yscale('log')
plt.tight_layout()
plt.savefig(os.path.join(output_dir, 'comparacion_tiempos.png'))
plt.close()

# 4) Gráfico comparativo de Memoria vs N para todos los algoritmos
plt.figure(figsize=(12, 7))

for i, (alg_name, df) in enumerate(dataframes.items()):
    plt.scatter(df['N'], df['MemoryDeltaKB'], 
             marker=markers[i % len(markers)], 
             color=colors[i % len(colors)], 
             s=50, alpha=0.8,
             label=alg_name)

plt.xlabel('Tamaño del arreglo (N)', fontsize=12)
plt.ylabel('Uso de Memoria (KB)', fontsize=12)
plt.title('Comparación de Uso de Memoria', fontsize=14)
plt.legend(loc='best', fontsize=10)
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.xscale('log')
plt.yscale('log')
plt.tight_layout()
plt.savefig(os.path.join(output_dir, 'comparacion_memoria.png'))
plt.close()

print(f"Los gráficos han sido guardados en: {output_dir}")

# Generar estadísticas resumidas
print("\nEstadísticas de rendimiento:")
print("-" * 50)
for alg_name, df in dataframes.items():
    # Contar cuántos timeouts hay (valores que fueron reemplazados con TIMEOUT_VALUE)
    timeout_count = len(df[df['TimeMicrosec'] == TIMEOUT_VALUE])
    total = len(df)
    
    # Calculamos estadísticas solo con valores que no son timeout
    non_timeout_data = df[df['TimeMicrosec'] != TIMEOUT_VALUE]
    
    print(f"\n{alg_name}:")
    print(f"  Tiempo promedio (sin timeouts): {non_timeout_data['TimeMicrosec'].mean():.2f} microsegundos")
    print(f"  Tiempo mínimo: {non_timeout_data['TimeMicrosec'].min():.2f} microsegundos")
    print(f"  Tiempo máximo (sin timeouts): {non_timeout_data['TimeMicrosec'].max():.2f} microsegundos")
    print(f"  Memoria promedio: {df['MemoryDeltaKB'].mean():.2f} KB")
    if timeout_count > 0:
        print(f"  Timeouts: {timeout_count}/{total} casos ({(timeout_count/total)*100:.1f}%)")