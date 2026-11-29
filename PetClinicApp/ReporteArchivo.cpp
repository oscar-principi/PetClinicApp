#include <vector>
#include <iostream>
#include "Interfaz.h"
#include "Reporte.h"
#include "ReporteArchivo.h"
#include "Consultas.h"
#include "ConsultasArchivo.h"
#include "Veterinario.h"
#include "VeterinarioArchivo.h"
#include "Mascota.h"
#include "MascotaArchivo.h"
#include "Cliente.h"
#include "ClienteArchivo.h"

using namespace std;


float ReporteArchivo::totalFacturadoMensual(int mes, int anio){
    float total = 0;
    int cantidadRegistrosTurnos;
    Consultas turno;
    ConsultasArchivo archTurno;

    cantidadRegistrosTurnos = archTurno.getCantidadRegistros();

    for(int i=0; i<cantidadRegistrosTurnos; i++){
        turno = archTurno.leer(i);
        if(mes==turno.getFechaHora().getFecha().getMes() && anio==turno.getFechaHora().getFecha().getAnio() && turno.getEstado()){
            total += turno.getImporte();
        }
    }
    return total;
}
void ReporteArchivo::veterinarioConMasAtenciones(int mes, int anio){
    Interfaz interfaz;
    VeterinarioArchivo archVeterinario;
    ConsultasArchivo archTurno;
    int cantidadVeterinarios = archVeterinario.getCantidadRegistros();
    int cantidadTurnos = archTurno.getCantidadRegistros();

    vector<int> atenciones(cantidadVeterinarios, 0);
    int maximo = 0;

    for(int i = 0; i < cantidadVeterinarios; i++){
        Veterinario veterinario = archVeterinario.leer(i);
        if(!veterinario.getEstado()){
            continue;
        }
        for(int j = 0; j < cantidadTurnos; j++){
            Consultas turno = archTurno.leer(j);
            if(turno.getEstado() && turno.getLegajoVeterinarioAsignado() == veterinario.getLegajo()
               && turno.getFechaHora().getFecha().getMes() == mes
               && turno.getFechaHora().getFecha().getAnio() == anio){
                atenciones[i]++;
            }
        }
        if(atenciones[i] > maximo){
            maximo = atenciones[i];
        }
    }

    int fila = 21;
    interfaz.moverCursor(30, fila++);

    if(maximo == 0){
        cout << "No hay consultas registradas en " << mes << "/" << anio << "." << endl;
        return;
    }

    cout << "Mas consultas en " << mes << "/" << anio << ": " << maximo << endl;
    for(int i = 0; i < cantidadVeterinarios; i++){   // si hay empate se muestran todos
        if(atenciones[i] == maximo){
            interfaz.moverCursor(30, fila++);
            cout << "- " << archVeterinario.leer(i).getNombre() << endl;
        }
    }
}
void ReporteArchivo::duenioDeCadaMascota(){
    Mascota mascota;
    MascotaArchivo archMascota;
    int cantidadRegistrosMascotas;
    Cliente cliente;
    ClienteArchivo archCliente;
    int cantidadRegistrosClientes;

    cantidadRegistrosClientes = archCliente.getCantidadRegistros();
    cantidadRegistrosMascotas = archMascota.getCantidadRegistros();

    for(int i=0; i <cantidadRegistrosMascotas; i++){
        mascota = archMascota.leer(i);
        for(int j=0;j<cantidadRegistrosClientes; j++){
            cliente = archCliente.leer(j);
            if(mascota.getNumeroCliente() == cliente.getNumeroCliente() && mascota.getEstado() && cliente.getEstado()){
                cout<<"Mascota: "<<mascota.getNombre()<<" -> Dueño: "<<cliente.getNombre()<<endl;
            }
        }
    }

}
