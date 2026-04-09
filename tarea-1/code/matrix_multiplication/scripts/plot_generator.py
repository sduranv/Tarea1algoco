import os
import pandas as pd
import matplotlib.pyplot as plt

# Directorios de entrada y salida
results_dir = '/home/francisco/Escritorio/ALGOCO/INF221-2025-1-TAREA-1/code/matrix_multiplication/data/measurements'
plots_dir   = '/home/francisco/Escritorio/ALGOCO/INF221-2025-1-TAREA-1/code/matrix_multiplication/data/plots'
os.makedirs(plots_dir, exist_ok=True)

# Carga los CSV
naive_df    = pd.read_csv(os.path.join(results_dir, 'naive_matrix_results.csv'))
strassen_df = pd.read_csv(os.path.join(results_dir, 'strassen_matrix_results.csv'))

# -----------------------------------------------------------------------------
# 1) Combinado: Tiempo vs Dimensión (solo puntos)
plt.figure(figsize=(10, 6))
plt.scatter(naive_df['Dimension'],    naive_df['TimeMicrosec'],    label='Naive',    marker='o', alpha=0.7)
plt.scatter(strassen_df['Dimension'], strassen_df['TimeMicrosec'], label='Strassen', marker='s', alpha=0.7)
plt.xscale('log'); plt.yscale('log')
plt.xlabel('Dimensión de la matriz')
plt.ylabel('Tiempo (µs)')
plt.title('Tiempo de ejecución vs Dimensión (combinado)')
plt.legend()
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.tight_layout()
plt.savefig(os.path.join(plots_dir, 'tiempo_vs_dimension.png'))
plt.close()

# -----------------------------------------------------------------------------
# 2) Combinado: Memoria vs Dimensión (solo puntos)
plt.figure(figsize=(10, 6))
plt.scatter(naive_df['Dimension'],    naive_df['MemoryDeltaKB'],    label='Naive',    marker='o', alpha=0.7)
plt.scatter(strassen_df['Dimension'], strassen_df['MemoryDeltaKB'], label='Strassen', marker='s', alpha=0.7)
plt.xscale('log'); plt.yscale('log')
plt.xlabel('Dimensión de la matriz')
plt.ylabel('Memoria delta (KB)')
plt.title('Uso de memoria vs Dimensión (combinado)')
plt.legend()
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.tight_layout()
plt.savefig(os.path.join(plots_dir, 'memoria_vs_dimension.png'))
plt.close()

# -----------------------------------------------------------------------------
# 3) Individual: Naive — Tiempo vs Dimensión
plt.figure(figsize=(10, 6))
plt.scatter(naive_df['Dimension'], naive_df['TimeMicrosec'], marker='o', alpha=0.7)
plt.xscale('log'); plt.yscale('log')
plt.xlabel('Dimensión de la matriz')
plt.ylabel('Tiempo (µs)')
plt.title('Naive: Tiempo de ejecución vs Dimensión')
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.tight_layout()
plt.savefig(os.path.join(plots_dir, 'tiempo_naive_vs_dimension.png'))
plt.close()

# -----------------------------------------------------------------------------
# 4) Individual: Strassen — Tiempo vs Dimensión
plt.figure(figsize=(10, 6))
plt.scatter(strassen_df['Dimension'], strassen_df['TimeMicrosec'], marker='s', alpha=0.7)
plt.xscale('log'); plt.yscale('log')
plt.xlabel('Dimensión de la matriz')
plt.ylabel('Tiempo (µs)')
plt.title('Strassen: Tiempo de ejecución vs Dimensión')
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.tight_layout()
plt.savefig(os.path.join(plots_dir, 'tiempo_strassen_vs_dimension.png'))
plt.close()

# -----------------------------------------------------------------------------
# 5) Individual: Naive — Memoria vs Dimensión
plt.figure(figsize=(10, 6))
plt.scatter(naive_df['Dimension'], naive_df['MemoryDeltaKB'], marker='o', alpha=0.7)
plt.xscale('log'); plt.yscale('log')
plt.xlabel('Dimensión de la matriz')
plt.ylabel('Memoria delta (KB)')
plt.title('Naive: Uso de memoria vs Dimensión')
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.tight_layout()
plt.savefig(os.path.join(plots_dir, 'memoria_naive_vs_dimension.png'))
plt.close()

# -----------------------------------------------------------------------------
# 6) Individual: Strassen — Memoria vs Dimensión
plt.figure(figsize=(10, 6))
plt.scatter(strassen_df['Dimension'], strassen_df['MemoryDeltaKB'], marker='s', alpha=0.7)
plt.xscale('log'); plt.yscale('log')
plt.xlabel('Dimensión de la matriz')
plt.ylabel('Memoria delta (KB)')
plt.title('Strassen: Uso de memoria vs Dimensión')
plt.grid(True, which='both', linestyle='--', linewidth=0.5)
plt.tight_layout()
plt.savefig(os.path.join(plots_dir, 'memoria_strassen_vs_dimension.png'))
plt.close()

print(f"Los gráficos han sido guardados en: {plots_dir}")
