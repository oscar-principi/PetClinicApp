#include <algorithm>
#include <csignal>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include "Consola.h"
#include "Splash.h"
#include "rlutil.h"

#ifndef _WIN32
#include <termios.h>
#include <unistd.h>
#endif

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

#ifndef _WIN32
    termios terminalOriginal;
#endif

    // Con Ctrl+C se restauran el cursor y los colores antes de salir.
    void interrumpir(int) {
#ifdef _WIN32
        rlutil::showcursor();
        rlutil::resetColor();
#else
        tcsetattr(STDIN_FILENO, TCSANOW, &terminalOriginal);
        const char restaurar[] = "\033[?25h\033[0m\n";
        ssize_t escrito = write(STDOUT_FILENO, restaurar, sizeof(restaurar) - 1);
        (void)escrito;
#endif
        _Exit(130);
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
        // Una huella cada 6 renglones, desde lo más abajo que permita la ventana.
        int abajo = min(max(rlutil::trows() - ALTO_PATITA, 25), 31);
        int total = 1 + (abajo - Y_LOGO) / ALTO_PATITA;

        // Suben por la izquierda, por debajo de la patita del logo,
        // alternando apenas pie derecho y pie izquierdo. La última es la del logo.
        vector<Paso> pasos;
        for (int restantes = total - 1; restantes >= 0; restantes--) {
            int desvio = restantes == 0 ? 0 : (restantes % 2 ? 3 : -3);
            pasos.push_back({X_LOGO + desvio, Y_LOGO + restantes * ALTO_PATITA});
        }
        const int TOTAL = static_cast<int>(pasos.size());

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
#ifndef _WIN32
        tcgetattr(STDIN_FILENO, &terminalOriginal);
#endif
        auto anterior = signal(SIGINT, interrumpir);
        rlutil::hidecursor();

        if (!animar()) {
            consola::descartarEntrada();   // la tecla usada para saltear
        }

        rlutil::showcursor();
        signal(SIGINT, anterior);
    }
}
