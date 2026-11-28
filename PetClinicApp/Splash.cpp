#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
#include "Consola.h"
#include "Splash.h"
#include "rlutil.h"

using namespace std;

namespace {
    // La misma patita que dibuja Interfaz::mostrarTitulo().
    const char* PATITA[] = {
        R"(     _  _     )",
        R"(  _ (_)(_) _  )",
        R"( (_) ____ (_) )",
        R"(    /    \    )",
        R"(   |      |   )",
        R"(    \____/    )"};
    const int ALTO_PATITA = 6;

    // Posición de la patita en el logo del menú principal.
    const int X_LOGO = 7;
    const int Y_LOGO = 7;

    struct Paso { int x; int y; };

    void dibujar(const Paso& paso, int color) {
        rlutil::setColor(color);
        for (int f = 0; f < ALTO_PATITA; f++) {
            rlutil::locate(paso.x, paso.y + f);
            cout << PATITA[f];
        }
        rlutil::setColor(rlutil::WHITE);
        cout << flush;
    }

    void borrar(const Paso& paso) {
        for (int f = 0; f < ALTO_PATITA; f++) {
            rlutil::locate(paso.x, paso.y + f);
            cout << string(string(PATITA[0]).size(), ' ');
        }
        cout << flush;
    }

    // Devuelve false si se tocó una tecla para saltear.
    bool esperar(int milisegundos) {
        for (int pasado = 0; pasado < milisegundos; pasado += 20) {
            if (kbhit()) {
                return false;
            }
            rlutil::msleep(20);
        }
        return true;
    }

    bool animar() {
        // Arranca lo más abajo que permita la ventana.
        int abajo = min(max(rlutil::trows() - ALTO_PATITA, 25), 32);
        int salto = (abajo - Y_LOGO) / 4;

        // Pie derecho, pie izquierdo... por el centro y terminando en el logo.
        const Paso pasos[] = {
            {50, abajo},
            {36, abajo - salto},
            {46, abajo - 2 * salto},
            {26, abajo - 3 * salto},
            {X_LOGO, Y_LOGO}};
        const int TOTAL = 5;

        for (int i = 0; i < TOTAL; i++) {
            if (i > 0) {
                dibujar(pasos[i - 1], rlutil::DARKGREY);   // la huella anterior se apaga
            }
            dibujar(pasos[i], rlutil::WHITE);
            if (!esperar(420)) {
                return false;
            }
        }

        // Se van borrando las huellas hasta que queda solo la del logo.
        for (int i = 0; i < TOTAL - 1; i++) {
            borrar(pasos[i]);
            if (i == TOTAL - 2) {
                dibujar(pasos[TOTAL - 1], rlutil::WHITE);
            }
            if (!esperar(130)) {
                return false;
            }
        }
        return esperar(350);
    }
}

namespace splash {
    void mostrar() {
        // PETCLINIC_SIN_SPLASH=1 permite arrancar directo en el menú.
        if (getenv("PETCLINIC_SIN_SPLASH") != nullptr) {
            return;
        }

        consola::limpiarPantalla();
        rlutil::hidecursor();

        if (!animar()) {
            consola::descartarEntrada();   // la tecla usada para saltear
        }

        rlutil::showcursor();
    }
}
