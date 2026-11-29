#include "Entrada.h"
#include <iostream>
#include "Consola.h"
#include "Interfaz.h"
#include "Reporte.h"
#include "ReporteManager.h"
#include "ReporteArchivo.h"

using namespace std;

namespace {
    int pedirMes() {
        int mes = entrada::leerEntero();
        while (mes < 1 || mes > 12) {
            cout << "    Ingrese un mes entre 1 y 12: ";
            mes = entrada::leerEntero();
        }
        return mes;
    }

    int pedirAnio() {
        int anio = entrada::leerEntero();
        while (anio < 1900 || anio > 2100) {
            cout << "    Ingrese un anio entre 1900 y 2100: ";
            anio = entrada::leerEntero();
        }
        return anio;
    }
}

void ReporteManager::menuReporte(){
    Interfaz interfaz;
    int opcion;

    do {
        consola::limpiarPantalla();
        interfaz.mostrarTitulo();
        interfaz.moverCursor(30, 15);
        cout << "-------------- MENU REPORTES ------------" << endl;
        interfaz.moverCursor(30, 16);
        cout << "-----------------------------------------" << endl;
        interfaz.moverCursor(30, 17);
        cout << "1- TOTAL FACTURADO POR MES" << endl;
        interfaz.moverCursor(30, 18);
        cout << "2- VETERINARIO CON MAS ATENCIONES POR MES" << endl;
        interfaz.moverCursor(30, 19);
        cout << "3- DUENIO DE CADA MASCOTA" << endl;
        interfaz.moverCursor(30, 20);
        cout << "-----------------------------------------" << endl;
        interfaz.moverCursor(30, 21);
        cout << "0- SALIR" << endl;
        interfaz.moverCursor(30, 22);
        cout << "-----------------------------------------" << endl;
        interfaz.moverCursor(30, 23);
        cout << "Opcion: ";
        interfaz.moverCursor(38, 23);
        opcion = entrada::leerOpcion();

        switch (opcion) {
            case 1:
                consola::limpiarPantalla();
                Reporte1();
                break;
            case 2:
                consola::limpiarPantalla();
                Reporte2();
                break;
            case 3:
                consola::limpiarPantalla();
                Reporte3();
                break;
            case 0:
                consola::limpiarPantalla();
break;
            default:
                consola::limpiarPantalla();
                break;
        }
        if (opcion >= 1 && opcion <= 3) {
            consola::pausar();
        }
    } while (opcion != 0);
}

void ReporteManager::Reporte1(){
    ///TOTAL FACTURADO POR MES
    Interfaz interfaz;
    Reporte reporte = Reporte("Total Facturado-> ");
    ReporteArchivo archReporte;
    int mes;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 15);
    cout << "-------------  REPORTES  1 ----------" << endl;
    interfaz.moverCursor(30, 16);
    cout << "-------TOTAL FACTURADO MENSUAL-------" << endl;
    interfaz.moverCursor(30, 17);
    cout << "-------------------------------------" << endl;
    interfaz.moverCursor(30, 18);
    cout << "Ingrese el mes que quiere consultar: ";
    mes = pedirMes();
    interfaz.moverCursor(30, 19);
    cout << "Ingrese el anio: ";
    int anio = pedirAnio();
    interfaz.moverCursor(30, 21);
    cout<<reporte.getNombre()<< " || " << mes << "/" << anio <<" || $"<<static_cast<long>(archReporte.totalFacturadoMensual(mes, anio));
}
void ReporteManager::Reporte2(){
    ///NOMBRE VETERINARIO CON MAS ATENCIONES POR MES
    Interfaz interfaz;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 15);
    cout << "----------------  REPORTES  2 -------------" << endl;
    interfaz.moverCursor(30, 16);
    cout << "-------VETERINARIO CON MAS CONSULTAS-------" << endl;
    interfaz.moverCursor(30, 17);
    cout << "-------------------------------------------" << endl;
    interfaz.moverCursor(30, 18);
    cout << "Ingrese el mes que quiere consultar: ";
    int mes = pedirMes();
    interfaz.moverCursor(30, 19);
    cout << "Ingrese el anio: ";
    int anio = pedirAnio();

    ReporteArchivo archReporte;

    archReporte.veterinarioConMasAtenciones(mes, anio);
}
void ReporteManager::Reporte3(){
    ///DUEÑO DE CADA MASCOTA
    Interfaz interfaz;
    ReporteArchivo archReporte;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 15);

    cout << "------------  REPORTES  3 ----------" << endl;
    interfaz.moverCursor(30, 16);
    cout << "------- DUEÑO DE CADA MASCOTA-------" << endl;
    interfaz.moverCursor(30, 17);

    archReporte.duenioDeCadaMascota();
}
