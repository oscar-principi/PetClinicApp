#include <iostream>
#include "Interfaz.h"
#include "AppManager.h"
#include "Consola.h"
#include "Splash.h"
///V.8.0.0
using namespace std;

int main() {
    Interfaz interfaz;
    AppManager app;

    consola::iniciar();
    interfaz.tituloConsola();
    interfaz.fijarTamanoConsola();



    splash::mostrar();
    app.menuPrincipal();

    return 0;
}
