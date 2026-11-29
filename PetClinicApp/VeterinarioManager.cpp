#include "Edicion.h"
#include "Entrada.h"
#include "Tabla.h"
#include <vector>
#include <iostream>
#include "Consola.h"
#include <cstdlib>
#include <string>
#include <cstring>
#include "Interfaz.h"
#include "VeterinarioManager.h"
#include "Veterinario.h"
#include "VeterinarioArchivo.h"
#include "FechaHora.h"

using namespace std;

void VeterinarioManager::cargarVeterinario() {
    int legajo;
    Interfaz interfaz;

    VeterinarioArchivo veterinarioArchivo;

    int cantidadRegistros = veterinarioArchivo.getCantidadRegistros(); // Asignacion automatica del numero de legajo
    legajo = cantidadRegistros + 1;

    interfaz.mostrarTitulo();

    interfaz.moverCursor(30, 15);
    cout << "Numero de Legajo: " << legajo << endl;

    Persona persona;
    try {
        persona.cargar();
    } catch (const entrada::Cancelado&) {
        interfaz.moverCursor(30, 26);
        cout << "Carga cancelada." << endl;
        return;
    }

    FechaHora fechaHora = FechaHora();

    Veterinario veterinario(legajo, persona.getNombre(), persona.getTelefono(), persona.getEmail(), persona.getDireccion(), fechaHora, persona.getEstado());

    if (veterinarioArchivo.guardar(veterinario)) {
        interfaz.moverCursor(30, 26);
        cout << "Veterinario guardado con exito!" << endl;
    } else {
        interfaz.moverCursor(30, 26);
        cout << "No se pudo guardar el veterinario." << endl;
    }
}
void VeterinarioManager::buscarVeterinario() {
    Interfaz interfaz;

    int index, legajo;
    Veterinario veterinario;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 16);

    cout << "Ingrese el legajo del veterinario a buscar: ";
    legajo = entrada::leerEntero();

    VeterinarioArchivo veterinarioArchivo;

    index = veterinarioArchivo.buscar(legajo);

    if (index >= 0) {
        veterinario = veterinarioArchivo.leer(index);
        if (veterinario.getEstado()) {
            mostrar(veterinario);
        } else {
            interfaz.moverCursor(30, 17);
            cout << "El veterinario no esta registrado." << endl;
        }
    } else {
        interfaz.moverCursor(30, 17);
        cout << "El veterinario no se encuentra." << endl;
    }
}

void VeterinarioManager::listarVeterinarios() {
    VeterinarioArchivo archivo;
    vector<Veterinario> activos;
    int cantidad = archivo.getCantidadRegistros();

    for (int i = 0; i < cantidad; i++) {
        Veterinario registro = archivo.leer(i);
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
            if (i > 0 && !tabla::siguientePagina()) {
                return;
            }
            tabla::encabezado("LISTADO DE VETERINARIOS", tabla::columna("Legajo", 7) + tabla::columna("Nombre", 20) + tabla::columna("Telefono", 13) + tabla::columna("Email", 31) + tabla::columna("Direccion", 27), i / tabla::FILAS_POR_PAGINA + 1, paginas);
        }
        Veterinario& registro = activos[i];
        cout << "  " << tabla::columna(to_string(registro.getLegajo()), 7) + tabla::columna(registro.getNombre(), 20) + tabla::columna(registro.getTelefono(), 13) + tabla::columna(registro.getEmail(), 31) + tabla::columna(registro.getDireccion(), 27) << endl;
    }
    cout << endl << "  Total: " << total << endl;
}

void VeterinarioManager::mostrar(Veterinario veterinario) {
    Interfaz interfaz;
    int posY =20;

    if (veterinario.getEstado()) {
        interfaz.mostrarTitulo();

        interfaz.moverCursor(4, posY);
        cout << "Legajo";
        interfaz.moverCursor(8, posY += 2);
        cout << veterinario.getLegajo() << endl;
        interfaz.moverCursor(14, posY -= 2);
        cout << "Nombre";
        interfaz.moverCursor(11, posY += 2);
        cout << veterinario.getNombre() << endl;
        interfaz.moverCursor(30, posY -= 2);
        cout << "Telefono";
        interfaz.moverCursor(32, posY += 2);
        cout << veterinario.getTelefono() << endl;
        interfaz.moverCursor(47, posY -= 2);
        cout << "Email";
        interfaz.moverCursor(43, posY += 2);
        cout << veterinario.getEmail() << endl;
        interfaz.moverCursor(70, posY -= 2);
        cout << "Direccion";
        interfaz.moverCursor(67, posY += 2);
        cout << veterinario.getDireccion() << endl;
        interfaz.moverCursor(4, 24);
        cout << veterinario.getFechaHora().mostrarFechaHora() << endl;
        interfaz.moverCursor(88, posY -= 2);
        cout << "Estado";
        interfaz.moverCursor(88, posY += 2);
        cout << (veterinario.getEstado() ? "Activo" : "Inactivo") << endl;
    }else {
        interfaz.moverCursor(30, 16);
        cout << "El veterinario no esta registrado." << endl;
    }
}

void VeterinarioManager::eliminarVeterinario() {
    Interfaz interfaz;

    int legajo, index;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 16);

    cout << "Ingrese el numero de legajo del veterinario que quiere eliminar: ";
    legajo = entrada::leerEntero();

    VeterinarioArchivo veterinarioArchivo;

    index = veterinarioArchivo.buscar(legajo);

    if (index != -1) {
        Veterinario veterinario = veterinarioArchivo.leer(index);
        bool eliminar;

        mostrar(veterinario);

        interfaz.moverCursor(30, 29);
        cout << "Esta seguro que quiere eliminar el veterinario? [1-SI] || [0-NO] ";
        eliminar = entrada::leerSiNo();

        if (eliminar) {
            if (veterinarioArchivo.eliminar(legajo)) {
                interfaz.moverCursor(30, 32);
                cout << "El veterinario se elimino correctamente!" << endl;
            } else {
                interfaz.moverCursor(30, 32);
                cout << "El veterinario no se pudo eliminar." << endl;
            }
        } else {
            interfaz.moverCursor(30, 32);
            cout << "El veterinario no se elimino." << endl;
        }
    } else {
        interfaz.moverCursor(30, 32);
        cout << "El veterinario no esta registrado." << endl;
    }
}

void VeterinarioManager::modificarVeterinario() {
    VeterinarioArchivo veterinarioArchivo;

    cout << "    Legajo del veterinario a modificar (0 para cancelar): ";
    int legajo = entrada::leerEntero();
    if (legajo == 0) {
        return;
    }

    int index = veterinarioArchivo.buscar(legajo);
    if (index == -1 || !veterinarioArchivo.leer(index).getEstado()) {
        cout << "    El veterinario no existe." << endl;
        return;
    }

    Veterinario veterinario = veterinarioArchivo.leer(index);
    edicion::encabezado("MODIFICAR VETERINARIO " + to_string(legajo));

    try {
        veterinario.setNombre(edicion::texto("Nombre", veterinario.getNombre(), 19));
        veterinario.setTelefono(edicion::texto("Telefono", veterinario.getTelefono(), 19));
        veterinario.setEmail(edicion::texto("Email", veterinario.getEmail(), 29));
        veterinario.setDireccion(edicion::texto("Direccion", veterinario.getDireccion(), 39));
    } catch (const entrada::Cancelado&) {
        cout << "    Modificacion cancelada." << endl;
        return;
    }

    if (!edicion::confirmarGuardado()) {
        cout << "    No se guardaron los cambios." << endl;
    } else if (veterinarioArchivo.guardar(index, veterinario)) {
        cout << "    Veterinario modificado correctamente!" << endl;
    } else {
        cout << "    No se pudo modificar el veterinario." << endl;
    }
}

void VeterinarioManager::menu() {

    int opcion;
    Interfaz interfaz;

    do {
        consola::limpiarPantalla();
        interfaz.mostrarTitulo();
        interfaz.moverCursor(30, 15);
        cout << "------- MENU VETERINARIOS -------" << endl;
        interfaz.moverCursor(30, 16);
        cout << "---------------------------------" << endl;
        interfaz.moverCursor(30, 17);
        cout << "1- CARGAR VETERINARIO" << endl;
        interfaz.moverCursor(30, 18);
        cout << "2- BUSCAR VETERINARIO POR LEGAJO" << endl;
        interfaz.moverCursor(30, 19);
        cout << "3- LISTAR TODOS LOS VETERINARIOS" << endl;
        interfaz.moverCursor(30, 20);
        cout << "4- MODIFICAR VETERINARIO" << endl;
        interfaz.moverCursor(30, 21);
        cout << "5- ELIMINAR VETERINARIO" << endl;
        interfaz.moverCursor(30, 22);
        cout << "---------------------------------" << endl;
        interfaz.moverCursor(30, 23);
        cout << "0- SALIR" << endl;
        interfaz.moverCursor(30, 24);
        cout << "---------------------------------" << endl;
        interfaz.moverCursor(30, 25);
        cout << "Opcion: ";
        interfaz.moverCursor(38, 25);
        opcion = entrada::leerOpcion();

        switch (opcion) {
            case 1:
                consola::limpiarPantalla();
                cargarVeterinario();
                break;
            case 2:
                consola::limpiarPantalla();
                buscarVeterinario();
                break;
            case 3:
                consola::limpiarPantalla();
                listarVeterinarios();
                break;
            case 4:
                consola::limpiarPantalla();
                modificarVeterinario();
                break;
            case 5:
                consola::limpiarPantalla();
                eliminarVeterinario();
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
