#include "Edicion.h"
#include "Texto.h"
#include "Entrada.h"
#include "Tabla.h"
#include <vector>
#include <iostream>
#include "Consola.h"
#include <cstdlib>
#include <string>
#include "Interfaz.h"
#include "ClienteManager.h"
#include "Cliente.h"
#include "ClienteArchivo.h"

using namespace std;

namespace {
    // Dibujo del cliente a la izquierda y los datos a la derecha.
    void ficha(Cliente cliente, int fila) {
        Interfaz interfaz;
        interfaz.moverCursor(1, fila);
        interfaz.interfazCliente();
        interfaz.moverCursor(18, fila + 1);
        cout << "N.";
        interfaz.moverCursor(18, fila + 3);
        cout << cliente.getNumeroCliente();
        interfaz.moverCursor(24, fila + 1);
        cout << "Nombre";
        interfaz.moverCursor(24, fila + 3);
        cout << cliente.getNombre();
        interfaz.moverCursor(45, fila + 1);
        cout << "Telefono";
        interfaz.moverCursor(45, fila + 3);
        cout << cliente.getTelefono();
        interfaz.moverCursor(64, fila + 1);
        cout << "Email";
        interfaz.moverCursor(64, fila + 3);
        cout << cliente.getEmail();
        interfaz.moverCursor(24, fila + 5);
        cout << "Direccion: " << cliente.getDireccion();
        interfaz.moverCursor(1, fila + 6);   // debajo del dibujo
        cout << std::flush;
    }

    void mostrarFichas(vector<Cliente>& lista, const string& titulo) {
        int total = lista.size();
        int paginas = (total + tabla::FICHAS_POR_PAGINA - 1) / tabla::FICHAS_POR_PAGINA;

        for (int i = 0; i < total; i++) {
            int posicion = i % tabla::FICHAS_POR_PAGINA;
            if (posicion == 0) {
                if (i > 0 && !tabla::seguirFichas()) {
                    return;
                }
                tabla::encabezadoFichas(titulo, i / tabla::FICHAS_POR_PAGINA + 1, paginas);
            }
            ficha(lista[i], tabla::FILA_PRIMERA_FICHA + posicion * tabla::ALTO_FICHA);
        }
        Interfaz().moverCursor(1, tabla::FILA_PRIMERA_FICHA + ((total - 1) % tabla::FICHAS_POR_PAGINA + 1) * tabla::ALTO_FICHA);
        cout << endl << "  Total: " << total << endl;
    }
}

void ClienteManager::buscarPorNombre() {
    cout << endl << "  Nombre o parte del nombre (0 para cancelar): ";
    string buscado;
    try {
        buscado = entrada::leerTexto(19);
    } catch (const entrada::Cancelado&) {
        return;
    }

    ClienteArchivo archivo;
    vector<Cliente> encontrados;
    int cantidad = archivo.getCantidadRegistros();

    for (int i = 0; i < cantidad; i++) {
        Cliente registro = archivo.leer(i);
        if (registro.getEstado() && texto::contiene(registro.getNombre(), buscado)) {
            encontrados.push_back(registro);
        }
    }

    if (encontrados.empty()) {
        cout << endl << "  No se encontraron coincidencias." << endl;
        return;
    }

    mostrarFichas(encontrados, "CLIENTES ENCONTRADOS");
}

void ClienteManager::menu() {
    int opcion;
    Interfaz interfaz;

    do {
        consola::limpiarPantalla();
        interfaz.mostrarTitulo();
        interfaz.moverCursor(30, 15);
        cout << "--------- MENU CLIENTES -------" << endl;
        interfaz.moverCursor(30, 16);
        cout << "-------------------------------" << endl;
        interfaz.moverCursor(30, 17);
        cout << "1- CARGAR CLIENTE" << endl;
        interfaz.moverCursor(30, 18);
        cout << "2- BUSCAR CLIENTE POR NUMERO" << endl;
        interfaz.moverCursor(30, 19);
        cout << "3- LISTAR TODOS LOS CLIENTES" << endl;
        interfaz.moverCursor(30, 20);
        cout << "4- MODIFICAR CLIENTE" << endl;
        interfaz.moverCursor(30, 21);
        cout << "5- ELIMINAR CLIENTE" << endl;
        interfaz.moverCursor(30, 22);
        cout << "6- BUSCAR POR NOMBRE" << endl;
        interfaz.moverCursor(30, 23);
        cout << "-------------------------------" << endl;
        interfaz.moverCursor(30, 24);
        cout << "0- SALIR" << endl;
        interfaz.moverCursor(30, 25);
        cout << "-------------------------------" << endl;
        interfaz.moverCursor(30, 26);
        cout << "Opcion: ";
        interfaz.moverCursor(38, 26);
        opcion = entrada::leerOpcion();

        switch (opcion) {
            case 1:
                consola::limpiarPantalla();
                cargarCliente();
                break;
            case 2:
                consola::limpiarPantalla();
                buscarCliente();
                break;
            case 3:
                consola::limpiarPantalla();
                listarClientes();
                break;
            case 4:
                consola::limpiarPantalla();
                modificarCliente();
                break;
            case 5:
                consola::limpiarPantalla();
                eliminarCliente();
                break;
            case 6:
                consola::limpiarPantalla();
                buscarPorNombre();
                break;
            case 0:
                consola::limpiarPantalla();
break;
            default:
                consola::limpiarPantalla();
                break;
        }
        if (opcion >= 1 && opcion <= 6) {
            consola::pausar();
        }
    } while (opcion != 0);
}
void ClienteManager::cargarCliente() {
    int numeroCliente;
    Interfaz interfaz;

    ClienteArchivo clienteArchivo;

    int cantidadRegistros = clienteArchivo.getCantidadRegistros();// Asignacion automatica del numero de cliente
    numeroCliente = cantidadRegistros + 1;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 15);

    cout << "Numero de Cliente: " << numeroCliente << endl;

    Persona persona;
    try {
        persona.cargar();
    } catch (const entrada::Cancelado&) {
        interfaz.moverCursor(30, 26);
        cout << "Carga cancelada." << endl;
        return;
    }

    Cliente cliente(numeroCliente, persona.getNombre(), persona.getTelefono(), persona.getEmail(), persona.getDireccion(), persona.getEstado());

    if (clienteArchivo.guardar(cliente)) {
        interfaz.moverCursor(30, 26);
        cout << "Cliente guardado con exito!!" << endl;
    } else {
        interfaz.moverCursor(30, 26);
        cout << "No se pudo guardar el cliente :(" << endl;
    }
}

void ClienteManager::buscarCliente() {
    int index, numero;
    Cliente cliente;

    cout << "Ingrese el numero de cliente a buscar: ";
    numero = entrada::leerEntero();

    ClienteArchivo clienteArchivo;

    index = clienteArchivo.buscar(numero);

    if (index >= 0) {
        cliente = clienteArchivo.leer(index);
        if (cliente.getEstado()) {
            mostrar(cliente);
        } else {
            cout << "El cliente esta desactivado" << endl;
        }
    } else {
        cout << "El cliente no se encuentra :(" << endl;
    }
}

void ClienteManager::listarClientes() {
    ClienteArchivo archivo;
    vector<Cliente> activos;
    int cantidad = archivo.getCantidadRegistros();

    for (int i = 0; i < cantidad; i++) {
        Cliente registro = archivo.leer(i);
        if (registro.getEstado()) {
            activos.push_back(registro);
        }
    }

    if (activos.empty()) {
        cout << endl << "  No hay registros para mostrar." << endl;
        return;
    }

    mostrarFichas(activos, "LISTADO DE CLIENTES");
}

void ClienteManager::mostrar(Cliente cliente){
    Interfaz interfaz;
    int posY = 20;

    if (cliente.getEstado()) {
        interfaz.mostrarTitulo();
        ficha(cliente, posY);
    } else {
        interfaz.moverCursor(30, posY);
        cout << "El cliente esta inactivo" << endl;
    }
}

void ClienteManager::eliminarCliente() {
    int numeroCliente, index;
    Interfaz interfaz;

    cout << "Ingrese numero de cliente que quiere eliminar: ";
    numeroCliente = entrada::leerEntero();

    ClienteArchivo clienteArchivo;

    index = clienteArchivo.buscar(numeroCliente);

    if (index != -1) {
        Cliente cliente = clienteArchivo.leer(index);
        bool eliminar;

        mostrar(cliente);

        interfaz.moverCursor(30, 28);
        cout << " Esta seguro que quiere eliminar el cliente? [1-SI] || [0-NO] ";
        eliminar = entrada::leerSiNo();

        if (eliminar) {
            if (clienteArchivo.eliminar(numeroCliente)) {
                interfaz.moverCursor(30, 30);
                cout << " El cliente se elimino correctamente!" << endl;
            } else {
                interfaz.moverCursor(30, 30);
                cout << "El cliente no se pudo eliminar..." << endl;
            }
        } else {
            interfaz.moverCursor(30, 30);
            cout << "El cliente no se elimino." << endl;
        }
    } else {
        interfaz.moverCursor(30, 30);
        cout << "El cliente no existe..." << endl;
    }
}

void ClienteManager::modificarCliente() {
    ClienteArchivo archivo;

    cout << "    Numero de cliente a modificar (0 para cancelar): ";
    int numeroCliente = entrada::leerEntero();
    if (numeroCliente == 0) {
        return;
    }

    int index = archivo.buscar(numeroCliente);
    if (index == -1 || !archivo.leer(index).getEstado()) {
        cout << "    El cliente no existe." << endl;
        return;
    }

    Cliente cliente = archivo.leer(index);
    edicion::encabezado("MODIFICAR CLIENTE " + to_string(numeroCliente));

    try {
        cliente.setNombre(edicion::texto("Nombre", cliente.getNombre(), 19));
        cliente.setTelefono(edicion::texto("Telefono", cliente.getTelefono(), 19));
        cliente.setEmail(edicion::texto("Email", cliente.getEmail(), 29));
        cliente.setDireccion(edicion::texto("Direccion", cliente.getDireccion(), 39));
    } catch (const entrada::Cancelado&) {
        cout << "    Modificacion cancelada." << endl;
        return;
    }

    if (!edicion::confirmarGuardado()) {
        cout << "    No se guardaron los cambios." << endl;
    } else if (archivo.guardar(index, cliente)) {
        cout << "    Cliente modificado correctamente!" << endl;
    } else {
        cout << "    No se pudo modificar el cliente." << endl;
    }
}
