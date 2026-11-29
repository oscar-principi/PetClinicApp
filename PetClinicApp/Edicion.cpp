#include <iostream>
#include <sstream>
#include "Consola.h"
#include "Edicion.h"
#include "Entrada.h"
#include "Interfaz.h"

using namespace std;

namespace {
    // Muestra el valor actual y devuelve lo que se escribió ("" = no cambiar).
    string preguntar(const char* etiqueta, const string& actual) {
        cout << "    " << etiqueta << " [" << actual << "]: ";
        return entrada::leerLinea();
    }

    // Separa "a/b/c" o "a:b" en números; no admite texto sobrante.
    bool separar(const string& linea, char separador, int* valores, int cantidad) {
        istringstream flujo(linea);
        for (int i = 0; i < cantidad; i++) {
            char leido = separador;
            if (i > 0 && !(flujo >> leido)) {
                return false;
            }
            if (leido != separador || !(flujo >> valores[i])) {
                return false;
            }
        }
        char sobrante;
        return !(flujo >> sobrante);
    }
}

namespace edicion {
    void encabezado(const string& titulo) {
        Interfaz interfaz;
        consola::limpiarPantalla();
        interfaz.mostrarTitulo();
        interfaz.moverCursor(1, 16);
        cout << "    === " << titulo << " ===" << endl;
        cout << "    Enter deja el valor actual. Escriba 0 para cancelar." << endl << endl;
    }

    string texto(const char* etiqueta, const string& actual, size_t maximo) {
        string nuevo = preguntar(etiqueta, actual);
        while (nuevo.size() > maximo) {
            cout << "    Maximo " << maximo << " caracteres. Intente de nuevo: ";
            nuevo = entrada::leerLinea();
        }
        if (nuevo == "0") {
            throw entrada::Cancelado();
        }
        return nuevo.empty() ? actual : nuevo;
    }

    int numero(const char* etiqueta, int actual, const function<bool(int)>& valido, const char* error) {
        string linea = preguntar(etiqueta, to_string(actual));
        while (true) {
            if (linea.empty()) {
                return actual;
            }
            if (linea == "0") {
                throw entrada::Cancelado();
            }
            int valor;
            if (separar(linea, ' ', &valor, 1) && valido(valor)) {
                return valor;
            }
            cout << "    " << error << " Intente de nuevo: ";
            linea = entrada::leerLinea();
        }
    }

    Fecha fecha(const char* etiqueta, Fecha actual, bool permiteFutura) {
        string linea = preguntar(etiqueta, actual.texto());
        while (true) {
            if (linea.empty()) {
                return actual;
            }
            if (linea == "0") {
                throw entrada::Cancelado();
            }
            int v[3];
            if (separar(linea, '/', v, 3) && v[2] >= 1900 && v[2] <= 2100 && actual.esFechaValida(v[0], v[1], v[2])) {
                Fecha nueva(v[0], v[1], v[2]);
                if (permiteFutura || !nueva.esPosteriorAHoy()) {
                    return nueva;
                }
            }
            cout << "    Fecha invalida (formato dd/mm/aaaa). Intente de nuevo: ";
            linea = entrada::leerLinea();
        }
    }

    Hora hora(const char* etiqueta, Hora actual) {
        string linea = preguntar(etiqueta, actual.textoCorto());
        while (true) {
            if (linea.empty()) {
                return actual;
            }
            if (linea == "0") {
                throw entrada::Cancelado();
            }
            int v[2];
            if (separar(linea, ':', v, 2) && actual.esHoraValida(v[0], v[1], 0)) {
                actual.fijar(v[0], v[1]);
                return actual;
            }
            cout << "    Hora invalida (formato hh:mm). Intente de nuevo: ";
            linea = entrada::leerLinea();
        }
    }

    float importe(const char* etiqueta, float actual) {
        string linea = preguntar(etiqueta, to_string(static_cast<int>(actual)));
        while (true) {
            if (linea.empty()) {
                return actual;
            }
            istringstream flujo(linea);
            float valor;
            char sobrante;
            if ((flujo >> valor) && !(flujo >> sobrante) && valor >= 0) {
                return valor;
            }
            cout << "    Importe invalido. Intente de nuevo: ";
            linea = entrada::leerLinea();
        }
    }

    bool confirmarGuardado() {
        cout << endl << "    Guardar los cambios? [1-SI] || [0-NO]: ";
        return entrada::leerSiNo();
    }
}
