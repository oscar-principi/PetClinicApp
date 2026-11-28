#include <iostream>
#include "Consola.h"
#include "Tabla.h"

using namespace std;

namespace tabla {
    string columna(const string& texto, int ancho) {
        string salida;
        int usados = 0;
        for (size_t i = 0; i < texto.size(); i++) {
            bool inicioDeLetra = (static_cast<unsigned char>(texto[i]) & 0xC0) != 0x80;
            if (inicioDeLetra) {
                if (usados == ancho - 1) {
                    break;   // deja un espacio de separación
                }
                usados++;
            }
            salida += texto[i];
        }
        return salida + string(ancho - usados, ' ');
    }

    void encabezado(const string& titulo, const string& columnas, int pagina, int paginas) {
        consola::limpiarPantalla();
        cout << endl << "  === " << titulo << " ===   Pagina " << pagina << " de " << paginas << endl << endl;
        cout << "  " << columnas << endl;
        cout << "  " << string(98, '-') << endl;
    }

    void encabezadoFichas(const string& titulo, int pagina, int paginas) {
        consola::limpiarPantalla();
        cout << endl << "  === " << titulo << " ===   Pagina " << pagina << " de " << paginas << endl;
        cout << "  " << string(98, '-') << endl;
    }

    bool seguirFichas() {
        cout << endl << "  Cualquier tecla: pagina siguiente   |   0: volver al menu ";
        return consola::esperarTecla() != '0';
    }

    void siguientePagina() {
        cout << endl << "  Presione una tecla para ver la pagina siguiente . . . ";
        consola::esperarTecla();
    }
}
