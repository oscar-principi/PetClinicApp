#include "Entrada.h"
#include "MascotaArchivo.h"
#include "VeterinarioArchivo.h"
#include <string>
#include "Tabla.h"
#include <vector>
#include <iostream>
#include "Consola.h"
#include "Interfaz.h"
#include "ConsultasManager.h"
#include "ConsultasArchivo.h"

using namespace std;

namespace {
    // Devuelven el numero de un registro existente y activo, o 0 si se cancela.
    template <typename Archivo>
    int pedirRegistro(const char* pregunta, const char* error) {
        Archivo archivo;
        while (true) {
            cout << "    " << pregunta << " (0 para cancelar): ";
            int numero = entrada::leerEntero();
            if (numero == 0) {
                return 0;
            }
            int indice = archivo.buscar(numero);
            if (indice >= 0 && archivo.leer(indice).getEstado()) {
                return numero;
            }
            cout << "    " << error << endl;
        }
    }

    int pedirVeterinario() {
        return pedirRegistro<VeterinarioArchivo>("Legajo del veterinario", "No hay un veterinario activo con ese legajo.");
    }

    int pedirMascota() {
        return pedirRegistro<MascotaArchivo>("Numero de mascota", "No hay una mascota activa con ese numero.");
    }
}

void ConsultasManager::menu(){
    Interfaz interfaz;

    int opcion;

    do {
        consola::limpiarPantalla();
        interfaz.mostrarTitulo();
        interfaz.moverCursor(30, 15);
        cout << "--------- MENU TURNOS --------" << endl;
        interfaz.moverCursor(30, 16);
        cout << "------------------------------" << endl;
        interfaz.moverCursor(30, 17);
        cout << "1- CARGAR TURNO" << endl;
        interfaz.moverCursor(30, 18);
        cout << "2- BUSCAR TURNO" << endl;
        interfaz.moverCursor(30, 19);
        cout << "3- LISTAR TODOS LOS TURNOS" << endl;
        interfaz.moverCursor(30, 20);
        cout << "4- MODIFICAR VETERINARIO" << endl;
        interfaz.moverCursor(30, 21);
        cout << "5- ELIMINAR TURNO " << endl;
        interfaz.moverCursor(30, 22);
        cout << "-------------------------------" << endl;
        interfaz.moverCursor(30, 23);
        cout << "0- SALIR" << endl;
        interfaz.moverCursor(30, 24);
        cout << "-------------------------------" << endl;
        interfaz.moverCursor(30, 25);
        cout << "Opcion: ";
        interfaz.moverCursor(38, 25);
        opcion = entrada::leerOpcion();

        switch (opcion) {
            case 1:
                consola::limpiarPantalla();
                cargarTurno();
                break;
            case 2:
                consola::limpiarPantalla();
                buscarTurno();
                break;
            case 3:
                consola::limpiarPantalla();
                listarTurnos();
                break;
            case 4:
                consola::limpiarPantalla();
                modificarVeterinarioAsignado();
                break;
            case 5:
                consola::limpiarPantalla();
                eliminarTurno();
                break;
            case 0:
                consola::limpiarPantalla();
break;
            default:
                consola::limpiarPantalla();
                break;
        }
        if (opcion >= 1 && opcion <= 5) {
            consola::pausar();
        }
    } while (opcion != 0);
}
void ConsultasManager::mostrar(Consultas turno){
    Interfaz interfaz;

    interfaz.mostrarTitulo();

    if (turno.getEstado()) {
        interfaz.moverCursor(30, 16);
        cout << "Numero de turno: " << turno.getNumeroTurno() << endl;
        interfaz.moverCursor(30, 17);
        cout << "Fecha y Hora de Turno: " << turno.getFechaHora().mostrarFechaHora() << endl;
        interfaz.moverCursor(30, 18);
        cout << "Legajo veterinario asignado: " << turno.getLegajoVeterinarioAsignado() << endl;
        interfaz.moverCursor(30, 19);
        cout << "Numero mascota: " << turno.getMascotaInvolucrada() << endl;
        interfaz.moverCursor(30, 20);
        cout << "Diagnostico y tratamiento: " << turno.getDiagnosticoTratamiento() << endl;
        interfaz.moverCursor(30, 21);
        cout << "Importe: " << turno.getImporte() << endl;
        interfaz.moverCursor(30, 22);
        cout << "Estado: " << (turno.getEstado() ? "Activo" : "Inactivo") << endl;
        interfaz.moverCursor(30, 23);
        cout << "-------------------------------" << endl;
    } else {
        interfaz.moverCursor(30, 16);
        cout << "El turno no esta registrado." << endl;
    }
}
void ConsultasManager::buscarTurno(){
    Interfaz interfaz;

    int index, numero;
    Consultas turno;

    interfaz.mostrarTitulo();

    cout << "Ingrese el numero de turno a buscar: ";
    numero = entrada::leerEntero();

    ConsultasArchivo turnoArchivo;

    index = turnoArchivo.buscar(numero);

    if (index >= 0) {
        turno = turnoArchivo.leer(index);
        if (turno.getEstado()) {
            mostrar(turno);
        } else {
            cout << "El turno fue eliminado" << endl;
        }
    } else {
        cout << "El turno no se encuentra." << endl;
    }
}
void ConsultasManager::cargarTurno(){
    Interfaz interfaz;
    ConsultasArchivo turnoArchivo;
    Consultas turno;

    int numeroTurno = turnoArchivo.getCantidadRegistros() + 1;   // numeracion automatica

    interfaz.mostrarTitulo();
    interfaz.moverCursor(1, 16);
    cout << "    Numero de Turno: " << numeroTurno << endl << endl;
    turno.setNumeroTurno(numeroTurno);

    Fecha fecha;
    cout << "    Fecha del turno" << endl;
    while (!fecha.cargarFecha()) {
        cout << "    Fecha invalida. Intente de nuevo." << endl;
    }

    Hora hora;
    while (!hora.cargarHora()) {
        cout << "    Hora invalida. Intente de nuevo." << endl;
    }

    FechaHora fechaHoraTurno;
    fechaHoraTurno.setFecha(fecha);
    fechaHoraTurno.setHora(hora);
    turno.setFechaHora(fechaHoraTurno);

    int legajo = pedirVeterinario();
    if (legajo == 0) {
        cout << "    Carga cancelada." << endl;
        return;
    }
    turno.setLegajoVeterinarioAsignado(legajo);

    int mascota = pedirMascota();
    if (mascota == 0) {
        cout << "    Carga cancelada." << endl;
        return;
    }
    turno.setMascotaInvolucrada(mascota);

    cout << "    Diagnostico y tratamiento: ";
    turno.setDiagnosticoTratamiento(entrada::leerTexto(199).c_str());

    cout << "    Importe de consulta: ";
    turno.setImporte(entrada::leerImporte());

    turno.setEstado(true);

    if (turnoArchivo.guardar(turno)) {
        cout << endl << "    Turno guardado con exito!" << endl;
    } else {
        cout << endl << "    No se pudo guardar el turno." << endl;
    }
}
void ConsultasManager::listarTurnos() {
    ConsultasArchivo archivo;
    vector<Consultas> activos;
    int cantidad = archivo.getCantidadRegistros();

    for (int i = 0; i < cantidad; i++) {
        Consultas registro = archivo.leer(i);
        if (registro.getEstado()) {
            activos.push_back(registro);
        }
    }

    if (activos.empty()) {
        cout << endl << "  No hay registros para mostrar." << endl;
        return;
    }

    int total = activos.size();
    int paginas = (total + tabla::FILAS_POR_PAGINA - 1) / tabla::FILAS_POR_PAGINA;

    for (int i = 0; i < total; i++) {
        if (i % tabla::FILAS_POR_PAGINA == 0) {
            if (i > 0) {
                tabla::siguientePagina();
            }
            tabla::encabezado("LISTADO DE TURNOS", tabla::columna("N.", 5) + tabla::columna("Fecha", 12) + tabla::columna("Hora", 7) + tabla::columna("Vet.", 6) + tabla::columna("Masc.", 7) + tabla::columna("Importe", 10) + tabla::columna("Diagnostico y tratamiento", 51), i / tabla::FILAS_POR_PAGINA + 1, paginas);
        }
        Consultas& registro = activos[i];
        cout << "  " << tabla::columna(to_string(registro.getNumeroTurno()), 5) + tabla::columna(registro.getFechaHora().getFecha().texto(), 12) + tabla::columna(registro.getFechaHora().hetHora().textoCorto(), 7) + tabla::columna(to_string(registro.getLegajoVeterinarioAsignado()), 6) + tabla::columna(to_string(registro.getMascotaInvolucrada()), 7) + tabla::columna("$" + to_string(static_cast<int>(registro.getImporte())), 10) + tabla::columna(registro.getDiagnosticoTratamiento(), 51) << endl;
    }
    cout << endl << "  Total: " << total << endl;
}
void ConsultasManager::eliminarTurno(){
    int numeroTurno, index;

    cout << "Ingrese numero de turno que quiere eliminar: ";
    numeroTurno = entrada::leerEntero();

    ConsultasArchivo turnoArchivo;

    index = turnoArchivo.buscar(numeroTurno);

    if (index != -1) {
        Consultas turno = turnoArchivo.leer(index);
        bool eliminar;

        mostrar(turno);

        cout << " Esta seguro que quiere eliminar el turno? [1-SI] || [0-NO] ";
        eliminar = entrada::leerSiNo();

        if (eliminar) {
            if (turnoArchivo.eliminar(numeroTurno)) {
                cout << " El turno se elimino correctamente!" << endl;
            } else {
                cout << "El turno no se pudo eliminar..." << endl;
            }
        } else {
            cout << "El turno no se elimino." << endl;
        }
    } else {
        cout << "El turno no existe..." << endl;
    }
}
void ConsultasManager::modificarVeterinarioAsignado(){
    int numeroTurno, index;
    Consultas turno;
    ConsultasArchivo turnoArchivo;

    cout << "Ingrese el numero de turno que desea modificar: ";
    numeroTurno = entrada::leerEntero();

    index = turnoArchivo.buscar(numeroTurno);

    if (index != -1) {
        turno = turnoArchivo.leer(index);
        mostrar(turno);

        cout << " Desea modificar el veterinario asignado al turno? [1-SI] || [0-NO]: ";
        int confirmacion;
        confirmacion = entrada::leerSiNo();

        if (confirmacion == 1) {
            int nuevoLegajoVeterinario;

            nuevoLegajoVeterinario = pedirVeterinario();
            if (nuevoLegajoVeterinario == 0) {
                cout << "No se modifico el legajo." << endl;
                return;
            }

            turno.setLegajoVeterinarioAsignado(nuevoLegajoVeterinario);

            if (turnoArchivo.guardar(index, turno)) {
                cout << "¡El legajo del nuevo veterinario se modifico correctamente!" << endl;
            } else {
                cout << "No se pudo modificar el legajo..." << endl;
            }

        } else {
            cout << "No se modifico el legajo." << endl;
        }
    } else {
        cout << "El turno no existe." << endl;
    }
}
