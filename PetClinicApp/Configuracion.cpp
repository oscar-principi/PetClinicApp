#include "Entrada.h"
#include <iostream>
#include "Consola.h"
#include "Configuracion.h"
#include "Mascota.h"
#include "Cliente.h"
#include "Veterinario.h"
#include "Consultas.h"
using namespace std;

namespace {
    // El .bak se abre recién cuando el .dat existe, para no vaciarlo en vano.
    template <typename T>
    void copiarSeguridad(const char* archivo, const char* archivoBK){
        FILE* ptr = fopen(archivo, "rb");

        if(ptr == nullptr){
            cout<<"No se pudo abrir el archivo: "<<archivo<<endl;
            consola::pausar();
            return;
        }

        FILE* ptrBK = fopen(archivoBK, "wb");

        if(ptrBK == nullptr){
            cout<<"No se pudo abrir el archivo: "<<archivoBK<<endl;
        }
        else{
            T registro;
            while(fread(&registro, sizeof(T), 1, ptr)){
                fwrite(&registro, sizeof(T), 1, ptrBK);
            }
            fclose(ptrBK);
            cout<<"BackUp del archivo "<<archivo<<" realizado con exito!"<<endl<<endl;
        }

        fclose(ptr);

        consola::pausar();
    }

    // Pregunta antes de tocar el archivo de destino: abrirlo en "wb" lo vacía.
    template <typename T>
    void restaurarCopia(const char* archivoBK, const char* archivo){
        FILE* ptrBK = fopen(archivoBK, "rb");

        if(ptrBK == nullptr){
            cout<<"No se pudo abrir el archivo: "<<archivoBK<<endl;
            consola::pausar();
            return;
        }

        int opcion = 0;
        cout<<"Esta seguro que desea restaurar la copia de seguridad "<<archivoBK<<"? 1-Si || 0-No"<<endl;
        cout<<"Opcion: ";
        opcion = entrada::leerOpcion();

        if(opcion == 1){
            FILE* ptr = fopen(archivo, "wb");

            if(ptr == nullptr){
                cout<<"No se pudo abrir el archivo: "<<archivo<<endl;
            }
            else{
                T registro;
                while(fread(&registro, sizeof(T), 1, ptrBK)){
                    fwrite(&registro, sizeof(T), 1, ptr);
                }
                fclose(ptr);
                cout<<"Restauracion del archivo "<<archivo<<" realizada con exito!"<<endl<<endl;
            }
        }

        fclose(ptrBK);

        consola::pausar();
    }
}

void Configuracion::copiaSeguridadMascotaBK(){
    copiarSeguridad<Mascota>("mascotas.dat", "mascotas.bak");
}
void Configuracion::listarCopiaSeguridadMascotaBK(){
    FILE* ptrMascotasBK;
    Mascota mascota;

    ptrMascotasBK = fopen("mascotas.bak", "rb");

    if(ptrMascotasBK == nullptr){
        cout<<"No se pudo abrir el archivo: mascotas.bak"<<endl;
    }
    else{
        cout<<"-----------------------BACKUP REGISTRO MUNICIPIOS-----------------"<<endl;
        while(fread(&mascota, sizeof(Mascota), 1, ptrMascotasBK)){
            cout<<"Numero: "<<mascota.getNumeroMascota()<<endl;
            cout<<"Nombre: "<<mascota.getNombre()<<endl;
            cout<<"Especie: "<<mascota.getEspecie()<<endl;
            cout<<"Nacimiento: "<<mascota.getAnioNacimiento().mostrarFecha()<<endl;
            cout<<"Cliente: "<< mascota.getNumeroCliente()<<endl;
            cout<<"-----------------------------------"<<endl;
            cout<<"-----------------------------------"<<endl;
        }
    }
    if(ptrMascotasBK != nullptr){
        fclose(ptrMascotasBK);
    }

    consola::pausar();
}
void Configuracion::restaurarArchivoMascotaBK(){
    restaurarCopia<Mascota>("mascotas.bak", "mascotas.dat");
}

void Configuracion::copiaSeguridadClienteBK(){
    copiarSeguridad<Cliente>("clientes.dat", "clientes.bak");
}
void Configuracion::listarCopiaSeguridadClienteBK(){
    FILE* ptrClientesBK;
    Cliente cliente;

    ptrClientesBK = fopen("clientes.bak", "rb");

    if(ptrClientesBK == nullptr){
        cout<<"No se pudo abrir el archivo: clientes.bak"<<endl;
    }
    else{
        cout<<"-----------------------BACKUP REGISTRO CLIENTES-----------------"<<endl;
        while(fread(&cliente, sizeof(Cliente), 1, ptrClientesBK)){
            cout<<"Numero: "<<cliente.getNumeroCliente()<<endl;
            cout<<"Nombre: "<<cliente.getNombre()<<endl;
            cout<<"Telefono: "<<cliente.getTelefono()<<endl;
            cout<<"Email: "<<cliente.getEmail()<<endl;
            cout<<"Direccion: "<<cliente.getDireccion()<<endl;
            cout << "-----------------------------------" << endl;
            cout << "-----------------------------------" << endl;
        }
    }
    if(ptrClientesBK != nullptr){
        fclose(ptrClientesBK);
    }

    consola::pausar();
}
void Configuracion::restaurarArchivoClienteBK(){
    restaurarCopia<Cliente>("clientes.bak", "clientes.dat");
}

void Configuracion::copiaSeguridadVeterinarioBK(){
    copiarSeguridad<Veterinario>("veterinarios.dat", "veterinarios.bak");
}
void Configuracion::listarCopiaSeguridadVeterinarioBK(){
    FILE* ptrVeterinariosBK;
    Veterinario veterinario;

    ptrVeterinariosBK = fopen("veterinarios.bak", "rb");

    if(ptrVeterinariosBK == nullptr){
        cout<<"No se pudo abrir el archivo: veterinarios.bak"<<endl;
    }
    else{
        cout<<"-----------------------BACKUP REGISTRO VETERINARIOS-----------------"<<endl;
        while(fread(&veterinario, sizeof(Veterinario), 1, ptrVeterinariosBK)){
            cout<<"Legajo: "<<veterinario.getLegajo()<<endl;
            cout<<"Nombre: "<<veterinario.getNombre()<<endl;
            cout<<"Telefono: "<<veterinario.getTelefono()<<endl;
            cout<<"Email: "<<veterinario.getEmail()<<endl;
            cout<<"Direccion: "<<veterinario.getDireccion()<<endl;
            cout << "-----------------------------------" << endl;
            cout << "-----------------------------------" << endl;
        }
    }
    if(ptrVeterinariosBK != nullptr){
        fclose(ptrVeterinariosBK);
    }

    consola::pausar();
}
void Configuracion::restaurarArchivoVeterinarioBK(){
    restaurarCopia<Veterinario>("veterinarios.bak", "veterinarios.dat");
}

void Configuracion::copiaSeguridadConsultaBK(){
    copiarSeguridad<Consultas>("consultas.dat", "consultas.bak");
}
void Configuracion::listarCopiaSeguridadConsultaBK(){
    FILE* ptrConsultasBK;
    Consultas consulta;

    ptrConsultasBK = fopen("consultas.bak", "rb");

    if(ptrConsultasBK == nullptr){
        cout<<"No se pudo abrir el archivo: consultas.bak"<<endl;
    }
    else{
        cout<<"-----------------------BACKUP REGISTRO CONSULTAS------"<<endl;
        while(fread(&consulta, sizeof(Consultas), 1, ptrConsultasBK)){
            cout<<"Numerop de Turno: "<<consulta.getNumeroTurno()<<endl;
            cout<<"Fecha y Hora Registro: "<<consulta.getFechaHora().mostrarFechaHora()<<endl;
            cout<<"Legajo Veterinario: "<<consulta.getLegajoVeterinarioAsignado()<<endl;
            cout<<"Mascota: "<<consulta.getMascotaInvolucrada()<<endl;
            cout<<"Diagnostico: "<<consulta.getDiagnosticoTratamiento()<<endl;
            cout<<"Importe: "<<consulta.getImporte()<<endl;
            cout << "-----------------------------------" << endl;
            cout << "-----------------------------------" << endl;
        }
    }
    if(ptrConsultasBK != nullptr){
        fclose(ptrConsultasBK);
    }

    consola::pausar();
}
void Configuracion::restaurarArchivoConsultaBK(){
    restaurarCopia<Consultas>("consultas.bak", "consultas.dat");
}
