#include "Edicion.h"
#include "ClienteArchivo.h"
#include <algorithm>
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

    template <typename Archivo>
    bool estaActivo(int numero) {
        Archivo archivo;
        int indice = archivo.buscar(numero);
        return indice >= 0 && archivo.leer(indice).getEstado();
    }

    string nombreVeterinario(int legajo) {
        VeterinarioArchivo archivo;
        int indice = archivo.buscar(legajo);
        return indice >= 0 ? string(archivo.leer(indice).getNombre()) : "(no existe)";
    }

    string nombreMascota(int numero) {
        MascotaArchivo archivo;
        int indice = archivo.buscar(numero);
        return indice >= 0 ? string(archivo.leer(indice).getNombre()) : "(no existe)";
    }

    string nombreDuenio(int numeroMascota) {
        MascotaArchivo mascotas;
        int indice = mascotas.buscar(numeroMascota);
        if (indice < 0) {
            return "-";
        }
        ClienteArchivo clientes;
        int cliente = clientes.buscar(mascotas.leer(indice).getNumeroCliente());
        return cliente >= 0 ? string(clientes.leer(cliente).getNombre()) : "-";
    }

    // Para ordenar los turnos: aaaammddhhmm.
    long long momento(Consultas turno) {
        Fecha fecha = turno.getFechaHora().getFecha();
        Hora hora = turno.getFechaHora().hetHora();
        return ((fecha.getAnio() * 10000LL + fecha.getMes() * 100 + fecha.getDia()) * 10000)
               + hora.getHora() * 100 + hora.getMinuto();
    }

    bool avisarSuperposicion(ConsultasArchivo& archivo, int legajo, Fecha fecha, Hora hora, int excluido) {
        int ocupado = archivo.turnoSuperpuesto(legajo, fecha, hora, excluido);
        if (ocupado == 0) {
            return false;
        }
        cout << "    " << nombreVeterinario(legajo) << " ya tiene el turno " << ocupado
             << " el " << fecha.texto() << " a las " << hora.textoCorto() << "." << endl;
        return true;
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
        cout << "4- MODIFICAR TURNO" << endl;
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
                modificarTurno();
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
        cout << "Veterinario: " << turno.getLegajoVeterinarioAsignado() << " - " << nombreVeterinario(turno.getLegajoVeterinarioAsignado()) << endl;
        interfaz.moverCursor(30, 19);
        cout << "Mascota: " << turno.getMascotaInvolucrada() << " - " << nombreMascota(turno.getMascotaInvolucrada()) << "  (duenio: " << nombreDuenio(turno.getMascotaInvolucrada()) << ")" << endl;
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
    Hora hora;

    try {
        cout << "    Fecha del turno (dia 0 para cancelar)" << endl;
        while (!fecha.cargarFecha()) {
            cout << "    Fecha invalida. Intente de nuevo." << endl;
        }
    } catch (const entrada::Cancelado&) {
        cout << "    Carga cancelada." << endl;
        return;
    }

    while (!hora.cargarHora()) {
        cout << "    Hora invalida. Intente de nuevo." << endl;
    }

    FechaHora fechaHoraTurno;
    fechaHoraTurno.setFecha(fecha);
    fechaHoraTurno.setHora(hora);
    turno.setFechaHora(fechaHoraTurno);

    int legajo;
    do {
        legajo = pedirVeterinario();
        if (legajo == 0) {
            cout << "    Carga cancelada." << endl;
            return;
        }
    } while (avisarSuperposicion(turnoArchivo, legajo, fecha, hora, 0));
    turno.setLegajoVeterinarioAsignado(legajo);

    int mascota = pedirMascota();
    if (mascota == 0) {
        cout << "    Carga cancelada." << endl;
        return;
    }
    turno.setMascotaInvolucrada(mascota);

    cout << "    Diagnostico y tratamiento (0 para cancelar): ";
    try {
        turno.setDiagnosticoTratamiento(entrada::leerTexto(199).c_str());
    } catch (const entrada::Cancelado&) {
        cout << "    Carga cancelada." << endl;
        return;
    }

    cout << "    Importe de consulta: ";
    turno.setImporte(entrada::leerImporte());

    turno.setEstado(true);

    if (turnoArchivo.guardar(turno)) {
        cout << endl << "    Turno guardado con exito!" << endl;
    } else {
        cout << endl << "    No se pudo guardar el turno." << endl;
    }
}
void ConsultasManager::listarTurnos(){
    const int TURNOS_POR_PAGINA = 12;   // dos renglones cada uno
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

    sort(activos.begin(), activos.end(), [](const Consultas& a, const Consultas& b) {
        return momento(a) < momento(b);
    });

    int total = activos.size();
    int paginas = (total + TURNOS_POR_PAGINA - 1) / TURNOS_POR_PAGINA;
    string columnas = tabla::columna("N.", 5) + tabla::columna("Fecha", 12) + tabla::columna("Hora", 7)
                    + tabla::columna("Veterinario", 22) + tabla::columna("Mascota", 17)
                    + tabla::columna("Duenio", 22) + tabla::columna("Importe", 10);

    for (int i = 0; i < total; i++) {
        if (i % TURNOS_POR_PAGINA == 0) {
            if (i > 0 && !tabla::siguientePagina()) {
                return;
            }
            tabla::encabezado("LISTADO DE TURNOS (por fecha)", columnas, i / TURNOS_POR_PAGINA + 1, paginas);
        }
        Consultas& registro = activos[i];
        int mascota = registro.getMascotaInvolucrada();

        cout << "  " << tabla::columna(to_string(registro.getNumeroTurno()), 5)
             << tabla::columna(registro.getFechaHora().getFecha().texto(), 12)
             << tabla::columna(registro.getFechaHora().hetHora().textoCorto(), 7)
             << tabla::columna(nombreVeterinario(registro.getLegajoVeterinarioAsignado()), 22)
             << tabla::columna(nombreMascota(mascota), 17)
             << tabla::columna(nombreDuenio(mascota), 22)
             << "$" << static_cast<int>(registro.getImporte()) << endl;
        cout << "       " << tabla::columna(registro.getDiagnosticoTratamiento(), 93) << endl;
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
void ConsultasManager::modificarTurno(){
    ConsultasArchivo turnoArchivo;

    cout << "    Numero de turno a modificar (0 para cancelar): ";
    int numeroTurno = entrada::leerEntero();
    if (numeroTurno == 0) {
        return;
    }

    int index = turnoArchivo.buscar(numeroTurno);
    if (index == -1 || !turnoArchivo.leer(index).getEstado()) {
        cout << "    El turno no existe." << endl;
        return;
    }

    Consultas turno = turnoArchivo.leer(index);
    edicion::encabezado("MODIFICAR TURNO " + to_string(numeroTurno));

    try {
        FechaHora fechaHora = turno.getFechaHora();
        Fecha fecha = edicion::fecha("Fecha", fechaHora.getFecha(), true);
        Hora hora = edicion::hora("Hora", fechaHora.hetHora());

        int legajo = edicion::numero("Legajo del veterinario", turno.getLegajoVeterinarioAsignado(),
            estaActivo<VeterinarioArchivo>, "No hay un veterinario activo con ese legajo.");
        if (avisarSuperposicion(turnoArchivo, legajo, fecha, hora, numeroTurno)) {
            cout << "    No se guardaron los cambios." << endl;
            return;
        }

        fechaHora.setFecha(fecha);
        fechaHora.setHora(hora);
        turno.setFechaHora(fechaHora);
        turno.setLegajoVeterinarioAsignado(legajo);
        turno.setMascotaInvolucrada(edicion::numero("Numero de mascota", turno.getMascotaInvolucrada(),
            estaActivo<MascotaArchivo>, "No hay una mascota activa con ese numero."));
        turno.setDiagnosticoTratamiento(edicion::texto("Diagnostico y tratamiento", turno.getDiagnosticoTratamiento(), 199).c_str());
        turno.setImporte(edicion::importe("Importe", turno.getImporte()));
    } catch (const entrada::Cancelado&) {
        cout << "    Modificacion cancelada." << endl;
        return;
    }

    if (!edicion::confirmarGuardado()) {
        cout << "    No se guardaron los cambios." << endl;
    } else if (turnoArchivo.guardar(index, turno)) {
        cout << "    Turno modificado correctamente!" << endl;
    } else {
        cout << "    No se pudo modificar el turno." << endl;
    }
}
