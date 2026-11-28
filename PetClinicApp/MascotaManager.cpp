#include "Entrada.h"
#include "Tabla.h"
#include <vector>
#include <string>
#include "Consola.h"
#include <cstdlib>
#include <iostream>
#include "Interfaz.h"
#include "MascotaManager.h"
#include "Mascota.h"
#include "MascotaArchivo.h"
#include "ClienteArchivo.h"

using namespace std;

namespace {
    string nombreEspecie(int especie) {
        const char* nombres[] = {"Perro", "Gato", "Ave", "Roedor", "Reptil", "Pez", "Exotico", "Otro"};
        return (especie >= 1 && especie <= 8) ? nombres[especie - 1] : "-";
    }

    string nombreCliente(int numero) {
        ClienteArchivo archivo;
        int indice = archivo.buscar(numero);
        string texto = to_string(numero);
        if (indice >= 0) {
            Cliente cliente = archivo.leer(indice);
            texto += " - " + string(cliente.getNombre());
        }
        return texto;
    }
}

Mascota MascotaManager::crearMascota(){
    Interfaz interfaz;
    int X=30;

    int especie, numeroCliente;
    Fecha fechaNacimiento;
    FechaHora fechaHoraRegistro;
    string nombre;
    bool estado = true;

    MascotaArchivo mascotaArchivo;
    ClienteArchivo clienteArchivo;

    ///asignacion del numero de mascota automatico
    interfaz.mostrarTitulo();
    interfaz.moverCursor(X, 16);
    int cantidadRegistros = mascotaArchivo.getCantidadRegistros();
    int numeroMascota = cantidadRegistros + 1;
    cout << "Numero de mascota " << numeroMascota << endl;

    interfaz.moverCursor(X, 17);
    cout << "Ingrese nombre: ";
    nombre = entrada::leerTexto(19);

    do {
        interfaz.moverCursor(X, 19);
        cout << "[1] Perro   [2] Gato [3] Ave,    [4] Roedor "<< endl;
        interfaz.moverCursor(X, 20);
        cout << "[5] Reptil  [6] Pez  [7] Exotico [8] Otro "<< endl;
        interfaz.moverCursor(X, 21);
        cout << "Ingrese el numero de la especie: ";
        interfaz.moverCursor(63, 21);
        especie = entrada::leerEntero();
        if(especie < 1 || especie > 8) {
            interfaz.moverCursor(X, 18);
            interfaz.establecerColorTexto(4);
            cout << "Especie Incorrecta. Debe ser un numero entre 1 y 8." << endl;
            interfaz.establecerColorTexto(15);
        }
    } while(especie < 1 || especie > 8);
        interfaz.moverCursor(X, 22);

    cout << "Ingrese la fecha de Nacimiento: " << endl;
    while (!fechaNacimiento.cargarFecha() || fechaNacimiento.esPosteriorAHoy()) {
        interfaz.establecerColorTexto(4);
        cout << "    Fecha invalida (no puede ser futura). Intente de nuevo." << endl;
        interfaz.establecerColorTexto(15);
    }

    fechaHoraRegistro = FechaHora();

    while (true) {
        cout << "    Numero de cliente (0 para cancelar): ";
        numeroCliente = entrada::leerEntero();

        if (numeroCliente == 0) {
            estado = false;
            break;
        }

        int indice = clienteArchivo.buscar(numeroCliente);
        if (indice >= 0 && clienteArchivo.leer(indice).getEstado()) {
            break;
        }

        interfaz.establecerColorTexto(4);
        cout << "    El cliente no esta registrado." << endl;
        interfaz.establecerColorTexto(15);
    }

    return Mascota(numeroMascota, nombre, especie, fechaNacimiento, fechaHoraRegistro, numeroCliente, estado);
}

void MascotaManager::mostrar(Mascota mascota){
    Interfaz interfaz;
    int posY =20;

    if (mascota.getEstado()){
        cout << endl;
        interfaz.moverCursor(1, posY++);
        interfaz.obtenerDibujoEspecie(mascota.getEspecie()); // Cambiado a imprimir directamente
        interfaz.moverCursor(16, posY);
        cout << "Num. Mascota " ;
        interfaz.moverCursor(20, posY+=2);
        cout << mascota.getNumeroMascota() ;
        interfaz.moverCursor(30, posY-=2);
        cout << "Nombre " ;
        interfaz.moverCursor(30, posY+=2);
        cout << mascota.getNombre() ;
        interfaz.moverCursor(40, posY-=2);
        cout << "F. de Nacimiento ";
        interfaz.moverCursor(40, posY+=2);
        cout << mascota.getAnioNacimiento().mostrarFecha();
        interfaz.moverCursor(60, posY-=2);
        cout << "Num. de Cliente " ;
        interfaz.moverCursor(65, posY+=2);
        cout << mascota.getNumeroCliente() ;
        interfaz.moverCursor(80, posY-=2);
        cout << "Estado ";
        interfaz.moverCursor(80, posY+=2);
        interfaz.establecerColorTexto(2);
        cout << (mascota.getEstado() ? "Disponible" : "No disponible");
        interfaz.establecerColorTexto(15);

    }else{
        interfaz.moverCursor(30, 16);
        cout<<"La mascota no esta registrada."<<endl;
    }
}

void MascotaManager::cargarMascota(){
    MascotaArchivo mascotaArchivo;
    Mascota mascota = crearMascota();

    if(!mascota.getEstado()){
        cout << endl << "    Carga cancelada." << endl;
    }else if(mascotaArchivo.guardar(mascota)){
        cout << endl << "    Mascota guardada con exito!" << endl;
    }else{
        cout << endl << "    No se pudo cargar la Mascota." << endl;
    }
}

void MascotaManager::buscarMascota(){
    Interfaz interfaz;

    int index, numero;
    Mascota mascota;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 16);

    cout << "Ingrese el numero de mascota a buscar: " << endl;
    interfaz.moverCursor(69, 16);
    numero = entrada::leerEntero();

    index = _mascotaArchivo.buscar(numero);

    if (index >= 0) {
        mascota = _mascotaArchivo.leer(index);
        if (mascota.getEstado()) {
            mostrar(mascota);
        } else {
            interfaz.moverCursor(30, 17);
            cout << "La mascota fue eliminada." << endl;
        }
    } else {
        interfaz.moverCursor(30, 17);
        cout << "La mascota no esta registrada." << endl;
    }
}

void MascotaManager::listarMascotas() {
    MascotaArchivo archivo;
    vector<Mascota> activos;
    int cantidad = archivo.getCantidadRegistros();

    for (int i = 0; i < cantidad; i++) {
        Mascota registro = archivo.leer(i);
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
            tabla::encabezado("LISTADO DE MASCOTAS", tabla::columna("N.", 5) + tabla::columna("Nombre", 20) + tabla::columna("Especie", 10) + tabla::columna("Nacimiento", 13) + tabla::columna("Cliente", 30), i / tabla::FILAS_POR_PAGINA + 1, paginas);
        }
        Mascota& registro = activos[i];
        cout << "  " << tabla::columna(to_string(registro.getNumeroMascota()), 5) + tabla::columna(registro.getNombre(), 20) + tabla::columna(nombreEspecie(registro.getEspecie()), 10) + tabla::columna(registro.getAnioNacimiento().texto(), 13) + tabla::columna(nombreCliente(registro.getNumeroCliente()), 30) << endl;
    }
    cout << endl << "  Total: " << total << endl;
}

void MascotaManager::eliminarMascota() {
    Interfaz interfaz;
    int numeroMascota, index;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 16);

    cout << "Ingrese numero de mascota que quiere eliminar: ";
    numeroMascota = entrada::leerEntero();

    index = _mascotaArchivo.buscar(numeroMascota);

    if (index != -1) {
        Mascota mascota = _mascotaArchivo.leer(index);
        bool eliminar;

        mostrar(mascota);

        interfaz.moverCursor(30, 30);
        cout << "¿Esta seguro que quiere eliminar la mascota? [1-SI] || [0-NO] ";
        eliminar = entrada::leerSiNo();

        consola::limpiarPantalla();

        interfaz.mostrarTitulo();
        //interfaz.moverCursor(30, 16);

        if (eliminar) {
            if (_mascotaArchivo.eliminar(numeroMascota)) {
                interfaz.moverCursor(30, 32);
                cout << "La mascota se elimino correctamente!" << endl;
            } else {
                 interfaz.moverCursor(30, 32);
                cout << "La mascota no se pudo eliminar." << endl;
            }
        } else {
             interfaz.moverCursor(30, 32);
            cout << "La mascota no se elimino." << endl;
        }
    } else {
         interfaz.moverCursor(30, 32);
        cout << "La mascota no esta registrada." << endl;
    }
}

void MascotaManager::modificarFechaNacimiento() {
    Interfaz interfaz;

    int numeroMascota, index;
    Mascota mascota;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 16);

    cout << "Ingrese el numero de mascota que desea modificar: ";
    numeroMascota = entrada::leerEntero();

    index = _mascotaArchivo.buscar(numeroMascota);

    if (index != -1) {
        mascota = _mascotaArchivo.leer(index);
        mostrar(mascota);
         interfaz.moverCursor(30, 30);

        cout << "¿Desea modificar la fecha de nacimiento? [1-SI] || [0-NO]: ";
        int confirmacion;
        confirmacion = entrada::leerSiNo();

        consola::limpiarPantalla();

        interfaz.mostrarTitulo();
        interfaz.moverCursor(30, 16);

        if (confirmacion == 1) {
            Fecha nuevaFecha;
            cout << "Ingrese la nueva fecha de nacimiento:" << endl;
            while (!nuevaFecha.cargarFecha() || nuevaFecha.esPosteriorAHoy()) {
                cout << "    Fecha invalida (no puede ser futura). Intente de nuevo." << endl;
            }

            mascota.setAnioNacimiento(nuevaFecha);

            if (_mascotaArchivo.guardar(index, mascota)) {
                cout << endl << "    La fecha de nacimiento se modifico correctamente!" << endl;
            } else {
                cout << endl << "    No se pudo modificar la fecha de nacimiento." << endl;
            }
        } else {
             interfaz.moverCursor(30, 32);
            cout << "No se modifico la fecha de nacimiento." << endl;
        }
    } else {
         interfaz.moverCursor(30, 32);
        cout << "La mascota no esta registrada." << endl;
    }
}

void MascotaManager::menu() {
    int opcion;
    Interfaz interfaz;

    do {
        consola::limpiarPantalla();
        interfaz.mostrarTitulo();
        interfaz.moverCursor(30, 15);
        cout << "--------- MENU MASCOTAS -------" << endl;
        interfaz.moverCursor(30, 16);
        cout << "-------------------------------" << endl;
        interfaz.moverCursor(30, 17);
        cout << "1- CARGAR MASCOTA" << endl;
        interfaz.moverCursor(30, 18);
        cout << "2- BUSCAR MASCOTA POR NUMERO" << endl;
        interfaz.moverCursor(30, 19);
        cout << "3- LISTAR TODAS LAS MASCOTAS" << endl;
        interfaz.moverCursor(30, 20);
        cout << "4- MODIFICAR FECHA DE NACIMIENTO" << endl;
        interfaz.moverCursor(30, 21);
        cout << "5- ELIMINAR MASCOTA" << endl;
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
                cargarMascota();
                break;
            case 2:
                consola::limpiarPantalla();
                buscarMascota();
                break;
            case 3:
                consola::limpiarPantalla();
                listarMascotas();
                break;
            case 4:
                consola::limpiarPantalla();
                modificarFechaNacimiento();
                break;
            case 5:
                consola::limpiarPantalla();
                eliminarMascota();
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
