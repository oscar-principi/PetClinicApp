#include "Entrada.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <cstring>
#include "Interfaz.h"
#include "Persona.h"

using namespace std;

Persona::Persona() {
    setNombre("");
    setTelefono("");
    setEmail("");
    setDireccion("");
    setEstado(false);
}

Persona::Persona(string nombre, string telefono, string email, string direccion, bool estado) {
    setNombre(nombre);
    setTelefono(telefono);
    setEmail(email);
    setDireccion(direccion);
    setEstado(estado);
}

const char* Persona::getNombre() {
    return _nombre;
}
void Persona::setNombre(string nombre) {
    if (nombre.size() <= 19) {
        strcpy(_nombre, nombre.c_str());
    } else {
        setNombre("SIN NOMBRE");
    }
}
const char* Persona::getTelefono() {
    return _telefono;
}
void Persona::setTelefono(string telefono) {
    if (telefono.size() <= 19) {
        strcpy(_telefono, telefono.c_str());
    } else {
        setTelefono("SIN TELEFONO");
    }
}
const char* Persona::getEmail() {
    return _email;
}
void Persona::setEmail(string email) {
    if (email.size() <= 29) {
        strcpy(_email, email.c_str());
    } else {
        setEmail("SIN EMAIL");
    }
}
const char* Persona::getDireccion() {
    return _direccion;
}
void Persona::setDireccion(string direccion) {
    if (direccion.size() <= 39) {
        strcpy(_direccion, direccion.c_str());
    } else {
        setDireccion("SIN DIRECCION");
    }
}
bool Persona::getEstado() {
    return _estado;
}
void Persona::setEstado(bool estado) {
    _estado = estado;
}


void Persona::cargar() {
    Interfaz interfaz;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 25);
    cout << "(escriba 0 para cancelar)";
    interfaz.moverCursor(30, 17);
    cout << "Ingrese nombre: ";
    setNombre(entrada::leerTexto(sizeof(_nombre) - 1));

    interfaz.moverCursor(30, 19);
    cout << "Ingrese telefono: ";
    setTelefono(entrada::leerTexto(sizeof(_telefono) - 1));

    interfaz.moverCursor(30, 21);
    cout << "Ingrese email: ";
    setEmail(entrada::leerTexto(sizeof(_email) - 1));

    interfaz.moverCursor(30, 23);
    cout << "Ingrese direccion: ";
    setDireccion(entrada::leerTexto(sizeof(_direccion) - 1));

    _estado = true;
}

void Persona::mostrar() {
    Interfaz interfaz;

    interfaz.mostrarTitulo();
    interfaz.moverCursor(30, 16);
    cout<<"Nombre: " << _nombre << endl;
    interfaz.moverCursor(30, 17);
    cout<<"Telefono: " << _telefono << endl;
    interfaz.moverCursor(30, 18);
    cout<<"Email: " << _email << endl;
    interfaz.moverCursor(30, 19);
    cout<<"Direccion: " << _direccion << endl;
    interfaz.moverCursor(30, 20);
    cout<<"Estado: " << (_estado ? "Activo" : "Inactivo") << endl;
}
