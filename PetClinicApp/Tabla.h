#pragma once
#include <string>

// Listados en forma de tabla, de a páginas, para que entren en cualquier terminal.
namespace tabla {
    const int FILAS_POR_PAGINA = 15;
    const int FICHAS_POR_PAGINA = 4;      // fichas con dibujo, de 7 renglones cada una
    const int FILA_PRIMERA_FICHA = 5;
    const int ALTO_FICHA = 7;

    // Recorta o completa con espacios, contando bien los acentos y la ñ (UTF-8).
    std::string columna(const std::string& texto, int ancho);
    void encabezado(const std::string& titulo, const std::string& columnas, int pagina, int paginas);
    // Entre una página y otra espera una tecla.
    void siguientePagina();

    void encabezadoFichas(const std::string& titulo, int pagina, int paginas);
    // Espera una tecla; devuelve false si se tocó 0 para volver al menú.
    bool seguirFichas();
}
