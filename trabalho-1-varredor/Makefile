CXX      = g++
CXXFLAGS = -O3 -Wall -pthread

all: varredor

varredor: src/varredor.cpp
	$(CXX) $(CXXFLAGS) src/varredor.cpp -o varredor

# Remove só o que é gerado na compilação/execução.
# Os CSVs em resultados/ NÃO são apagados (são entregáveis).
clean:
	rm -f varredor parcial_*.txt

.PHONY: all clean
