CXX ?= g++
CXXFLAGS ?= -std=c++20 -g
SRC := $(wildcard PetClinicApp/*.cpp)
HDR := $(wildcard PetClinicApp/*.h)
BIN := build/petclinic

.PHONY: all run ventana clean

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

clean:
	rm -f $(BIN)
