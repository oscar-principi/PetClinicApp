#pragma once
#include "Mascota.h"
#include "MascotaArchivo.h"


class MascotaManager {
private:
    MascotaArchivo _mascotaArchivo;

public:
    void menu();
    void buscarPorNombre();
    Mascota crearMascota();
    void mostrar(Mascota mascota);
    void buscarMascota();
    void cargarMascota();
    void listarMascotas();
    void eliminarMascota();
    void modificarMascota();///Buscar otra modificacion y agragar un reporte a cada clase base
};
