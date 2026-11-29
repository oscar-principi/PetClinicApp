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
        cout << "4- MODIFICAR DIRECCION" << endl;
        interfaz.moverCursor(30, 21);
        cout << "5- ELIMINAR CLIENTE" << endl;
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
                modificarDireccionCliente();
                break;
            case 5:
                consola::limpiarPantalla();
                eliminarCliente();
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
    persona.cargar();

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

    int total = activos.size();
    int paginas = (total + tabla::FICHAS_POR_PAGINA - 1) / tabla::FICHAS_POR_PAGINA;

    for (int i = 0; i < total; i++) {
        int posicion = i % tabla::FICHAS_POR_PAGINA;
        if (posicion == 0) {
            if (i > 0 && !tabla::seguirFichas()) {
                return;
            }
            tabla::encabezadoFichas("LISTADO DE CLIENTES", i / tabla::FICHAS_POR_PAGINA + 1, paginas);
        }
        ficha(activos[i], tabla::FILA_PRIMERA_FICHA + posicion * tabla::ALTO_FICHA);
    }
    Interfaz().moverCursor(1, tabla::FILA_PRIMERA_FICHA + ((total - 1) % tabla::FICHAS_POR_PAGINA + 1) * tabla::ALTO_FICHA);
    cout << endl << "  Total: " << total << endl;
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

void ClienteManager::modificarDireccionCliente() {
    Interfaz interfaz;
    int numeroCliente, index;
    Cliente cliente;

    cout << "Ingrese el numero de cliente que desea modificar: ";
    numeroCliente = entrada::leerEntero();

    ClienteArchivo clienteArchivo;
    index = clienteArchivo.buscar(numeroCliente);

    if (index != -1) {
        cliente = clienteArchivo.leer(index);
        mostrar(cliente);

        interfaz.moverCursor(30, 28);
        cout << " Desea modificar la direccion? [1-SI] || [0-NO]: ";
        int confirmacion;
        confirmacion = entrada::leerSiNo();

        if (confirmacion == 1) {
            string nuevaDireccion;
            interfaz.moverCursor(30, 29);
            cout << "Ingrese la nueva direccion: ";
            nuevaDireccion = entrada::leerTexto(39);

            cliente.setDireccion(nuevaDireccion);

            if (clienteArchivo.guardar(index, cliente)) {
                interfaz.moverCursor(30, 30);
                cout << "¡La direccion se modifico correctamente!" << endl;
            } else {
                interfaz.moverCursor(30, 30);
                cout << "No se pudo modificar la direccion..." << endl;
            }

        } else {
            interfaz.moverCursor(30, 30);
            cout << "No se modifico la direccion." << endl;
        }
    } else {
        interfaz.moverCursor(30, 30);
        cout << "El cliente no existe." << endl;
    }
}
