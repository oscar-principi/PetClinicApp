#include "Entrada.h"
#include <string>
#include "Consola.h"
#include <iostream>
#include <cstring>
#include "AppManager.h"
#include "Interfaz.h"
#include "Configuracion.h"
#include "Reporte.h"
#include "ReporteManager.h"

using namespace std;

void AppManager::menuPrincipal(){
    int opcion;
    Interfaz interfaz;
    interfaz.mostrarTitulo();

    ReporteManager managerReporte;

    //interfaz.establecerColorFondo(9);
    interfaz.establecerColorTexto(15);
    do{
            consola::limpiarPantalla();
            interfaz.mostrarTitulo();
            interfaz.moverCursor(30, 15);
            cout << "-------- MENU PRINCIPAL --------" << endl;
            interfaz.moverCursor(30, 16);
            cout << "--------------------------------" << endl;
            interfaz.moverCursor(30, 17);
            cout << "1- MENU CLIENTES  " << endl;
            interfaz.moverCursor(30, 18);
            cout << "2- MENU MASCOTAS  " << endl;
            interfaz.moverCursor(30, 19);
            cout << "3- MENU VETERINARIOS " << endl;
            interfaz.moverCursor(30, 20);
            cout << "4- MENU TURNOS " << endl;
            interfaz.moverCursor(30, 21);
            cout << "5- MENU CONFIGURACION " << endl;
            interfaz.moverCursor(30, 22);
            cout << "6- MENU REPORTES " << endl;
            interfaz.moverCursor(30, 23);
            cout << "--------------------------------" << endl;
            interfaz.moverCursor(30, 24);
            cout << "0- SALIR " << endl;
            interfaz.moverCursor(30, 25);
            cout << "--------------------------------" << endl;
            interfaz.moverCursor(30, 26);
            cout << "Opcion: " << endl;
            interfaz.moverCursor(38, 26);
            opcion = entrada::leerOpcion();

            switch(opcion){
            case 1:
                consola::limpiarPantalla();
                clienteManager.menu();
                break;
            case 2:
                consola::limpiarPantalla();
                mascotaManager.menu();
                break;
            case 3:
                consola::limpiarPantalla();
                veterinarioManager.menu();
                break;
            case 4:
                consola::limpiarPantalla();
                consultasManager.menu();
                break;
            case 5:
                consola::limpiarPantalla();
                menuConfiguracion();
                break;
            case 6:
                consola::limpiarPantalla();
                managerReporte.menuReporte();
                break;
            case 0:
                consola::limpiarPantalla();
                interfaz.mostrarTitulo();
                interfaz.moverCursor(45, 20);
                cout << "Gracias por utilizar la aplicacion!" << endl;
                break;
            default:
                consola::limpiarPantalla();
                break;
            }
            if(opcion == 0){
                consola::pausar();
            }
    }while(opcion != 0);

}

void AppManager::menuConfiguracion(){
    int opcion;
    Configuracion configuracion;
    Interfaz interfaz;

    interfaz.mostrarTitulo();

    do{
        consola::limpiarPantalla();
        interfaz.mostrarTitulo();
        interfaz.moverCursor(30, 15);
        cout << "--------- MENU CONFIGURACION -------" << endl;
        interfaz.moverCursor(30, 16);
        cout << "------------------------------------" << endl;
        interfaz.moverCursor(30, 17);
        cout << " |1| REALIZAR BACKUP MASCOTA" << endl;
        interfaz.moverCursor(30, 18);
        cout << " |2| LISTAR BACKUP MASCOTA" << endl;
        interfaz.moverCursor(30, 19);
        cout << " |3| RESTAURAR BACKUP MASCOTA" << endl;
        interfaz.moverCursor(30, 20);
        cout << " |4| REALIZAR BACKUP CLIENTE" << endl;
        interfaz.moverCursor(30, 21);
        cout << " |5| LISTAR BACKUP CLIENTE" << endl;
        interfaz.moverCursor(30, 22);
        cout << " |6| RESTAURAR BACKUP CLIENTE" << endl;
        interfaz.moverCursor(30, 23);
        cout << " |7| REALIZAR BACKUP VETERINARIO" << endl;
        interfaz.moverCursor(30, 24);
        cout << " |8| LISTAR BACKUP VETERINARIO" << endl;
        interfaz.moverCursor(30, 25);
        cout << " |9| RESTAURAR BACKUP VETERINARIO" << endl;
        interfaz.moverCursor(30, 26);
        cout << " |10| REALIZAR BACKUP CONSULTAS" << endl;
        interfaz.moverCursor(30, 27);
        cout << " |11| LISTAR BACKUP CONSULTAS" << endl;
        interfaz.moverCursor(30, 28);
        cout << " |12| RESTAURAR BACKUP CONSULTAS" << endl;
        interfaz.moverCursor(30, 29);
        cout << "-------------------------------" << endl;
        interfaz.moverCursor(30, 30);
        cout << "0- SALIR " << endl;
        interfaz.moverCursor(30, 31);
        cout << "-------------------------------" << endl;
        interfaz.moverCursor(30, 32);
        cout << "Opcion: " << endl;
        interfaz.moverCursor(38, 32);
        opcion = entrada::leerOpcion();

        switch(opcion){
        case 1:
            consola::limpiarPantalla();
            configuracion.copiaSeguridadMascotaBK();
            break;
        case 2:
            consola::limpiarPantalla();
            configuracion.listarCopiaSeguridadMascotaBK();
            break;
        case 3:
            consola::limpiarPantalla();
            configuracion.restaurarArchivoMascotaBK();
            break;
        case 4:
            consola::limpiarPantalla();
            configuracion.copiaSeguridadClienteBK();
            break;
        case 5:
            consola::limpiarPantalla();
            configuracion.listarCopiaSeguridadClienteBK();
            break;
        case 6:
            consola::limpiarPantalla();
            configuracion.restaurarArchivoClienteBK();
            break;
        case 7:
            consola::limpiarPantalla();
            configuracion.copiaSeguridadVeterinarioBK();
            break;
        case 8:
            consola::limpiarPantalla();
            configuracion.listarCopiaSeguridadVeterinarioBK();
            break;
        case 9:
            consola::limpiarPantalla();
            configuracion.restaurarArchivoVeterinarioBK();
            break;
        case 10:
            consola::limpiarPantalla();
            configuracion.copiaSeguridadConsultaBK();
            break;
        case 11:
            consola::limpiarPantalla();
            configuracion.listarCopiaSeguridadConsultaBK();
            break;
        case 12:
            consola::limpiarPantalla();
            configuracion.restaurarArchivoConsultaBK();
            break;
        case 0:
            consola::limpiarPantalla();
            break;
        default:
            consola::limpiarPantalla();
            break;
        }
    }while(opcion!=0);
}
