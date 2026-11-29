#pragma once
#include <cstddef>
#include <string>

// Lectura de teclado: siempre por línea completa y validando lo ingresado.
namespace entrada {
    struct Cancelado {};                          // se lanza al cancelar una carga con 0

    std::string leerLinea();
    std::string leerTexto(std::size_t maximo);   // no vacío y que entre en el campo; 0 cancela
    int leerOpcion();                            // para menús: -1 si no es un número
    int leerEntero();                            // vuelve a pedir hasta que sea un número
    float leerImporte();                         // número mayor o igual a cero
    bool leerSiNo();                             // 1 = sí, 0 = no
}
