#include "Entrada.h"
#include <iostream>
#include <string>
#include "Interfaz.h"
#include "Hora.h"

using namespace std;

Hora::Hora(){
    time_t t = time(nullptr);
    tm* horaActual = localtime(&t);

    _hora = horaActual->tm_hour;
    _minuto = horaActual->tm_min;
    _segundo = horaActual->tm_sec;
}

string Hora::mostrarHora(){
    return " - Hora: " + textoCorto();
}
string Hora::textoCorto(){
    return (_hora < 10 ? "0" : "") + to_string(_hora) + (_minuto < 10 ? ":0" : ":") + to_string(_minuto);
}


bool Hora::esHoraValida(int hora, int minutos, int segundos){
    if (hora < 0 || hora > 23){
        return false;
    }
    if (minutos < 0 || minutos > 59){
        return false;
    }
    if (segundos < 0 || segundos > 59){
        return false;
    }
    return true;
}
void Hora::fijar(int hora, int minuto){
    _hora = hora;
    _minuto = minuto;
    _segundo = 0;
}
bool Hora::cargarHora(){
    cout << "    Hora (0 a 23): ";
    int hora = entrada::leerEntero();
    cout << "    Minuto: ";
    int minutos = entrada::leerEntero();

    if(esHoraValida(hora, minutos, 0)){
        _hora = hora;
        _minuto = minutos;
        _segundo = 0;
        return true;
    }
    return false;
}


int Hora::getHora(){
    return _hora;
}
int Hora::getMinuto(){
    return _minuto;
}
int Hora::getSegundo(){
    return _segundo;
}

void Hora::setHora(int hora){
    if (hora >= 1 && hora <= 23) {
        _hora = hora;
    }
}
void Hora::setMinuto(int minuto){
    if(minuto >=1 && minuto <= 59){
        _minuto = minuto;
    }
}
void Hora::setSegundo(int segundo){
    if (segundo >= 1 && segundo <= 59) {
        _segundo = segundo;
    }
}
