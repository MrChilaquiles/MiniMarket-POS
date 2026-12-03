CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g
SRC      = $(wildcard src/*.cpp src/*/*.cpp)
LIB      = $(filter-out src/main.cpp src/Tienda.cpp src/Tienda%.cpp,$(SRC))
PRUEBAS  = prueba_lineales prueba_catalogo_arbol prueba_grafos prueba_archivos

ifeq ($(OS),Windows_NT)
    BIN = pos.exe
    RM  = del /Q
else
    BIN = pos
    RM  = rm -f
endif

$(BIN): $(SRC) $(wildcard src/*.h src/*/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(BIN)

run: $(BIN)
	./$(BIN)

datos:
	cp data/semilla/*.txt data/
	$(RM) data/LEEME.txt data/ventas.dat
	$(CXX) $(CXXFLAGS) herramientas/GenerarDatos.cpp $(LIB) -o build/generar_datos || (mkdir -p build && $(CXX) $(CXXFLAGS) herramientas/GenerarDatos.cpp $(LIB) -o build/generar_datos)
	./build/generar_datos

test:
	rm -rf build/pruebas
	mkdir -p build/pruebas/data
	cp data/semilla/*.txt build/pruebas/data/
	$(CXX) $(CXXFLAGS) herramientas/GenerarDatos.cpp $(LIB) -o build/pruebas/generar_datos
	cd build/pruebas && ./generar_datos
	for p in $(PRUEBAS); do $(CXX) $(CXXFLAGS) pruebas/$$p.cpp $(LIB) -o build/pruebas/$$p || exit 1; done
	cd build/pruebas && fallas=0; for p in $(PRUEBAS); do ./$$p || fallas=1; done; exit $$fallas

clean:
	$(RM) $(BIN)
	rm -rf build

.PHONY: run datos test clean
