CXX = g++
CXXFLAGS = -std=c++17 -Wall -O2

# Archivos fuente
SOURCES = algorithms/mergesort.cpp \
          algorithms/quicksort.cpp \
          algorithms/selectionsort.cpp \
          algorithms/sort.cpp \
          sorting.cpp

# Archivos objeto (cada .cpp se convierte en un .o)
OBJECTS = $(SOURCES:.cpp=.o)

# Nombre del ejecutable final
EXEC   = sorting

# Regla principal: compilar todo y generar el binario
all: $(EXEC)

# Cómo generar el ejecutable a partir de los .o
$(EXEC): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(EXEC)

# Regla genérica para compilar cada .cpp a .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Regla de limpieza: elimina los objetos y el ejecutable
clean:
	rm -f algorithms/*.o *.o $(EXEC)
