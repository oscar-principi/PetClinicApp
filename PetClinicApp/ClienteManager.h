#pragma once
#include "Cliente.h"
#include "ClienteArchivo.h"

class ClienteManager {
private:
    ClienteArchivo clienteArchivo;

public:
    void menu();
    void buscarPorNombre();
    //Cliente crearCliente();
    void mostrar(Cliente cliente);
    void buscarCliente();
    void cargarCliente();
    void listarClientes();
    void eliminarCliente();
    void modificarCliente();
};
