#pragma once
#include <string>

// Listados en forma de tabla, de a páginas, para que entren en cualquier terminal.
namespace tabla {
    const int FILAS_POR_PAGINA = 15;

    // Recorta o completa con espacios, contando bien los acentos y la ñ (UTF-8).
    std::string columna(const std::string& texto, int ancho);
    void encabezado(const std::string& titulo, const std::string& columnas, int pagina, int paginas);
    // Entre una página y otra espera una tecla.
    void siguientePagina();
}
