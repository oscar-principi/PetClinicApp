#include <cstdlib>
#include <iostream>
#include <sstream>
#include "Entrada.h"

using namespace std;

namespace {
    // Convierte toda la línea; "12abc" no es un número válido.
    template <typename T>
    bool convertir(const string& linea, T& valor) {
        istringstream flujo(linea);
        char sobrante;
        return (flujo >> valor) && !(flujo >> sobrante);
    }
}

namespace entrada {
    string leerLinea() {
        cout << flush;
        string linea;
        if (!getline(cin, linea)) {
            exit(0);   // se cerró la entrada: salir en vez de repetir sin fin
        }
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back();
        }
        return linea;
    }

    string leerTexto(size_t maximo) {
        while (true) {
            string texto = leerLinea();
            if (texto.empty()) {
                cout << "    No puede quedar vacio. Intente de nuevo: ";
            } else if (texto.size() > maximo) {
                cout << "    Maximo " << maximo << " caracteres. Intente de nuevo: ";
            } else if (texto == "0") {
                throw Cancelado();
            } else {
                return texto;
            }
        }
    }

    int leerOpcion() {
        int valor;
        return convertir(leerLinea(), valor) ? valor : -1;
    }

    int leerEntero() {
        int valor;
        while (!convertir(leerLinea(), valor)) {
            cout << "    Ingrese un numero: ";
        }
        return valor;
    }

    float leerImporte() {
        float valor;
        while (!convertir(leerLinea(), valor) || valor < 0) {
            cout << "    Ingrese un importe valido (por ejemplo 8500): ";
        }
        return valor;
    }

    bool leerSiNo() {
        int valor;
        while (!convertir(leerLinea(), valor) || (valor != 0 && valor != 1)) {
            cout << "    Ingrese 1 (si) o 0 (no): ";
        }
        return valor == 1;
    }
}
