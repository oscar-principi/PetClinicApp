#pragma once

// Operaciones de consola que cambian entre Windows y Linux.
namespace consola {
    void iniciar();
    void limpiarPantalla();
    void descartarEntrada();
    int esperarTecla();
    void pausar();
}
