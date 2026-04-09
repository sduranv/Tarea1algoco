# Documentación
Antes que nada existen varias direcciones hardcodeadas debido a que no me funcionaban los codigos si no, estan en los codigos:
- matrix_generator.py en code/matrix_multiplication/scripts/matrix_generator.py
- plot_generator.py (matrix) en code/matrix_multiplication/scripts/plot_generator.py
- matrix_multiplication.cpp en code/matrix_multiplication/matrix_multiplication.cpp
- array_generator.py en code/sorting/scripts/array_generator.py
- plot_generator.py (array) en  code/sorting/scripts/plot_generator.py
- sorting.cpp en Icode/sorting/sorting.cpp
Favor de cambiarlas a sus propias direcciones antes de ejecutar
## Multiplicación de matrices
    se consulto a chatgpt por los dos codigos (Naive y Strassen) y se realizaron algunas modificaciones para que funcionaran desde otros codigos entregandoles el input debido.
### Programa principal
    En simples palabras toma el input que se encuentra en INF221-2025-1-TAREA-1/code/matrix_multiplication/data/matrix_input y se lo entrega a los 2 códigos y toma guarda el resultado en un csv para el algoritmo de la forma Filename,Dimension,TimeMicrosec,MemoryDeltaKB
### Scripts
    plot_generator.py se encarga de realizar los siguientes plots
    - memoria vs N para Naive y Strassen
    - Tiempo vs N para Naive y Strassen
    - Memoria vs N comparación Navive - Strassen
    - Tiempo vs N comparación Navive - Strassen
## Ordenamiento de arreglo unidimensional
    Se consulto a chatgpt por los 3 códigos (MergeSort, QuickSort y SelectionSort) y se realizaron modificaciones para su ejecución desde afuera.
### Programa principal
    En simples palabras toma el input que se encuentra en INF221-2025-1-TAREA-1/code/sorting/data/array_input y se lo entrega a los 4 códigos y toma guarda el resultado en un csv para el algoritmo de la forma Filename,N,TimeMicrosec,MemoryDeltaKB
### Scripts
    plot_generator.py se encarga de realizar los siguientes plots
    - memoria vs N para MergeSort, QuickSort, SelectionSort y std::sort
    - Tiempo vs N para MergeSort, QuickSort, SelectionSort y std::sort
    - Memoria vs N comparación MergeSort-QuickSort-SelectionSort-std::sort
    - Tiempo vs N comparación MergeSort-QuickSort-SelectionSort-std::sort
