#pragma once
#include <iostream>
#include <ctime>
#include <string>

class Hora {
private:
    int _hora;
    int _minuto;
    int _segundo;

public:
    Hora();

    std::string mostrarHora();
    std::string textoCorto();   // hh:mm
    void fijar(int hora, int minuto);   // admite 0, a diferencia de setHora y setMinuto
    bool cargarHora();
    bool esHoraValida(int hora, int minutos, int segundos);

    void setHora(int hora);
    void setMinuto(int minuto);
    void setSegundo(int segundo);

    int getHora();
    int getMinuto();
    int getSegundo();
};

