#pragma once
#include <cctype>
#include <string>

namespace texto {
    // Busca sin distinguir mayúsculas de minúsculas.
    inline bool contiene(const std::string& completo, const std::string& buscado) {
        auto minusculas = [](std::string valor) {
            for (char& letra : valor) {
                letra = static_cast<char>(std::tolower(static_cast<unsigned char>(letra)));
            }
            return valor;
        };
        return minusculas(completo).find(minusculas(buscado)) != std::string::npos;
    }
}
