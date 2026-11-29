#pragma once
#include <cstddef>
#include <functional>
#include <string>
#include "Fecha.h"
#include "Hora.h"

// Modificación de campos: Enter deja el valor actual y 0 cancela todo.
namespace edicion {
    void encabezado(const std::string& titulo);
    std::string texto(const char* etiqueta, const std::string& actual, std::size_t maximo);
    int numero(const char* etiqueta, int actual, const std::function<bool(int)>& valido, const char* error);
    Fecha fecha(const char* etiqueta, Fecha actual, bool permiteFutura);
    Hora hora(const char* etiqueta, Hora actual);
    float importe(const char* etiqueta, float actual);   // acá 0 es un importe válido
    bool confirmarGuardado();
}
