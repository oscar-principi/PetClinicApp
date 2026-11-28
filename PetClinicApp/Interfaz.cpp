#include <cstdlib>
#include "Interfaz.h"
#include "Consola.h"
#include "rlutil.h"

void Interfaz::establecerColorTexto(int color) {
    rlutil::setColor(color);
}
void Interfaz::establecerColorFondo(int color) {
    rlutil::setBackgroundColor(color);
}

char Interfaz::capturarTecla() {
    return consola::esperarTecla();
}

void Interfaz::moverCursor(int x, int y) {
    rlutil::locate(x, y);
}

void Interfaz::fijarTamanoConsola() {
#ifdef _WIN32
    system("mode con cols=102 lines=800");
#endif
}

///Con logo 2.00
void Interfaz::mostrarTitulo() {
    rlutil::locate(7, 7);
    std::cout << "     _  _      _____     _           _____ _ _       _                                " << std::endl;
    rlutil::locate(7, 8);
    std::cout << "  _ (_)(_) _  |  __ \\   | |         / ____| (_)     (_)             /\\                " << std::endl;
    rlutil::locate(7, 9);
    std::cout << " (_) ____ (_) | |__) |__| |_ ______| |    | |_ _ __  _  ___ ______ /  \\   _ __  _ __  " << std::endl;
    rlutil::locate(7, 10);
    std::cout << "    /    \\    |  ___/ _ \\ __|______| |    | | | '_ \\| |/ __|______/ /\\ \\ | '_ \\| '_ \\ " << std::endl;
    rlutil::locate(7, 11);
    std::cout << "   |      |   | |  |  __/ |_       | |____| | | | | | | (__      / ____ \\| |_) | |_) |" << std::endl;
    rlutil::locate(7, 12);
    std::cout << "    \\____/    |_|   \\___|\\__|       \\_____|_|_|_| |_|_|\\___|    /_/    \\_\\ .__/| .__/ " << std::endl;
    rlutil::locate(7, 13);
    std::cout << "                                                                         | |   | |    " << std::endl;
    rlutil::locate(7, 14);
    std::cout << "                                                              V8.1.0     |_|   |_|    " << std::endl;
    rlutil::locate(28, 35);
    std::cout << "©" << " Abraham Meza | Isaias Dabalos | Oscar Principi ";
}


void Interfaz::tituloConsola(){
    rlutil::setConsoleTitle("Pet-Clinic-App");
}

void Interfaz::interfazCliente(){
    int velocidadAparicion = 50;
    int velocidad = 30;

    std::cout << "    _____\n";
    rlutil::msleep(velocidadAparicion);

    std::cout << "   /     \\ \n";
    rlutil::msleep(velocidad);

    std::cout << "  | 0   0 | \n";
    rlutil::msleep(velocidad);

    std::cout << "   \\  ^  /\n";
    rlutil::msleep(velocidad);

    std::cout << "   /     \\\n";
    rlutil::msleep(velocidad);

    std::cout << " /  |||||  \\\n";

}


void Interfaz::interfazVeterinario(){
    int velocidadAparicion = 50;
    int velocidad = 30;

    std::cout << "    _____\n";
    rlutil::msleep(velocidadAparicion);

    std::cout << "   /     \\ \n";
    rlutil::msleep(velocidad);

    std::cout << "  | 0   0 | \n";
    rlutil::msleep(velocidad);

    std::cout << "   \\  ^  /\n";
    rlutil::msleep(velocidad);

    std::cout << "   /     \\\n";
    rlutil::msleep(velocidad);

    std::cout << " /  |||||  \\\n";

}

void Interfaz::obtenerDibujoEspecie(int especie) {
    int velocidadAparicion = 50;
    int velocidad = 30;

    switch (especie) {
        case 1:
            std::cout << "    .-\"-.\n";
            rlutil::msleep(velocidadAparicion);

            std::cout << "   /|6 6|\\\n";
            rlutil::msleep(velocidad);

            std::cout << "  {/(_0_)\\}\n";
            rlutil::msleep(velocidad);

            std::cout << "   _/ ^ \\_\n";
            rlutil::msleep(velocidad);

            std::cout << "  (/ /^\\ \\)-'\n";
            rlutil::msleep(velocidad);

            std::cout << "   \"\"' '\"\"\n";

            break;

        case 2:
            std::cout << "    / _ /  ( \n";
            rlutil::msleep(velocidadAparicion);

            std::cout << "   ( ^.^ ) _)\n";
            rlutil::msleep(velocidad);

            std::cout << "      \"/  (\n";
            rlutil::msleep(velocidad);

            std::cout << "   ( | | )\n";
            rlutil::msleep(velocidad);

            std::cout << "  (__d b__)\n";
            rlutil::msleep(velocidad);

            std::cout << "           \n";

            break;

        case 3:
            std::cout << "           \n";
            rlutil::msleep(velocidadAparicion);

            std::cout << "     /\\_/\\ \n";
            rlutil::msleep(velocidad);

            std::cout << "    ((@v@))\n";
            rlutil::msleep(velocidad);

            std::cout << "    ():::()\n";
            rlutil::msleep(velocidad);

            std::cout << "     VV-VV\n";
            rlutil::msleep(velocidad);

            std::cout << "           \n";

            break;

        case 4:
            std::cout << "           \n";
            rlutil::msleep(velocidadAparicion);

            std::cout << " ()-().----.\n";
            rlutil::msleep(velocidad);

            std::cout << "  \\\"/ ` ___  ;__\n";
            rlutil::msleep(velocidad);

            std::cout << "   ` ^^   ^^\n";
            rlutil::msleep(velocidad);

            std::cout << "            \n";
            rlutil::msleep(velocidad);

            std::cout << "           \n";

            break;

        case 5:
            std::cout << "           __\n";
            rlutil::msleep(velocidadAparicion);

            std::cout << "    -;-,. /'_\\\n";
            rlutil::msleep(velocidad);

            std::cout << " _/_|_\\_\\) /\n";
            rlutil::msleep(velocidad);

            std::cout << "<_><_><_>=/\\\n";
            rlutil::msleep(velocidad);

            std::cout << "  ===/_/-'\\_\\\n";
            rlutil::msleep(velocidad);

            std::cout << "   \"\"     \"\"    \"\"\n";

            break;

        case 6:
            std::cout << "|\\   \\\\__\n";
            rlutil::msleep(velocidadAparicion);

            std::cout << "| \\_/    o \\\n";
            rlutil::msleep(velocidad);

            std::cout << "> _   (( <_ \n";
            rlutil::msleep(velocidad);

            std::cout << "| / \\__+___/\n";
            rlutil::msleep(velocidad);

            std::cout << "|/     |/\n";
            rlutil::msleep(velocidad);

            std::cout << "         \n";

            break;

        case 7:
            std::cout << "       _e-e_\n";
            rlutil::msleep(velocidadAparicion);

            std::cout << "     _(-._.-)_\n";
            rlutil::msleep(velocidad);

            std::cout << "  .-(  `---'  )-.\n";
            rlutil::msleep(velocidad);

            std::cout << " __\\ \\\\___/// /__\n";
            rlutil::msleep(velocidad);

            std::cout << "'-._.'/M\\ /M\\`._,-\n";
            rlutil::msleep(velocidad);

            std::cout << "         \n";

            break;
        case 8:
            std::cout << "           \n";
            rlutil::msleep(velocidadAparicion);

            std::cout << "   / _ \\\n";
            rlutil::msleep(velocidad);

            std::cout << " \\_\\(_)/_/\n";
            rlutil::msleep(velocidad);

            std::cout << "  _// \\_ \n";
            rlutil::msleep(velocidad);

            std::cout << "   /   \\\n";
            rlutil::msleep(velocidad);

            std::cout << "         \n";

            break;


        default:
            std::cout << "No se encontro dibujo para esta especie.\n";
            break;
    }
}


