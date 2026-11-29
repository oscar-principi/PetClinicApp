CXX ?= g++
CXXFLAGS ?= -std=c++20 -g
SRC := $(wildcard PetClinicApp/*.cpp)
HDR := $(wildcard PetClinicApp/*.h)
BIN := build/petclinic

.PHONY: all run ventana datos icono clean

all: $(BIN)

$(BIN): $(SRC) $(HDR)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

# Los .dat se leen desde la carpeta actual, por eso se ejecuta desde PetClinicApp/
run: $(BIN)
	cd PetClinicApp && ../$(BIN)

# Abre la aplicación en una ventana nueva de QTerminal (Lubuntu)
ventana: $(BIN)
	setsid -f qterminal -w "$(CURDIR)/PetClinicApp" -e "$(CURDIR)/$(BIN)" >/dev/null 2>&1

# Crea datos ficticios de ejemplo; no pisa los archivos que ya existen
datos:
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -IPetClinicApp -o build/generar_datos tools/generar_datos.cpp $(filter-out PetClinicApp/main.cpp,$(SRC))
	cd PetClinicApp && ../build/generar_datos

# Acceso directo en el menú y el escritorio de Lubuntu
icono: $(BIN)
	sh tools/crear_icono.sh

clean:
	rm -f $(BIN) build/generar_datos
