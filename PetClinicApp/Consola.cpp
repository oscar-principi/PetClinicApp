#include <iostream>
#include "Consola.h"
#include "rlutil.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <stdio_ext.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace consola {
    void iniciar() {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
#endif
    }

    // Descarta lo ya tipeado (por ejemplo el Enter que queda pendiente)
    // para que la pausa no se saltee.
    void descartarEntrada() {
#ifdef _WIN32
        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
#else
        if (isatty(STDIN_FILENO)) {
            __fpurge(stdin);
            tcflush(STDIN_FILENO, TCIFLUSH);
        }
#endif
    }

    void limpiarPantalla() {
        std::cout << std::flush;
        rlutil::cls();
        std::cout << std::flush;
    }

    int esperarTecla() {
        std::cout << std::flush;
        descartarEntrada();
        int tecla = rlutil::getkey();
        descartarEntrada();
        return tecla;
    }

    void pausar() {
        std::cout << std::endl << "Presione una tecla para continuar . . . ";
        esperarTecla();
        std::cout << std::endl;
    }
}
