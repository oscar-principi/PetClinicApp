#pragma once
#include "Archivo.h"
#include "Consultas.h"

class ConsultasArchivo : public Archivo{

public:
    ConsultasArchivo();

    bool guardar(Consultas turno);
    bool guardar(int index, Consultas turno);
    Consultas leer(int index);
    int getCantidadRegistros();
    bool isExist(int numeroTurno);
    int buscar(int numeroTurno);
    bool eliminar(int numeroTurno);
    // Numero del turno activo que ocupa a ese veterinario en ese momento, o 0.
    int turnoSuperpuesto(int legajo, Fecha fecha, Hora hora, int turnoExcluido = 0);
};
