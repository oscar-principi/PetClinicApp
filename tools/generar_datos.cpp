// Crea datos ficticios de ejemplo (30 registros por archivo).
// Se ejecuta con "make datos". Nunca pisa un archivo que ya existe.
#include <cstdio>
#include "Cliente.h"
#include "Consultas.h"
#include "Mascota.h"
#include "Veterinario.h"

namespace {
    struct Persona30 { const char* nombre; const char* telefono; const char* email; const char* direccion; };
    struct Mascota30 { const char* nombre; int especie; };
    struct Turno15 { const char* diagnostico; float importe; };

    const Persona30 CLIENTES[30] = {
        {"Elsa Pato", "123456789", "elsapato@gmail.com", "Av. Patona 123"},
        {"Armando Casas", "987654321", "armandocasas@gmail.com", "Av. Casieri 123"},
        {"Dolores Fuertes", "234567891", "doloresfuertes@gmail.com", "Av. Fuertisima 123"},
        {"Elsa Capunta", "345678912", "elsacapunta@gmail.com", "Av. Capana 123"},
        {"Franco Tirador", "567891234", "francotirador@gmail.com", "Av. Tiradora 123"},
        {"Aquiles Bailo", "678912345", "aquilesbailo@gmail.com", "Av. Bailongo 123"},
        {"Mario Neta", "789123456", "marioneta@gmail.com", "Av. Netarda 123"},
        {"Paco Mer", "891234567", "pacomer@gmail.com", "Av. Mercado 123"},
        {"Lola Mento", "912345678", "lolamento@gmail.com", "Av. Mentoruti 123"},
        {"Clara Mente", "012345678", "claramente@gmail.com", "Av. Mentol 123"},
        {"Esteban Quito", "135135791", "estebanquito@gmail.com", "Av. Banquito 123"},
        {"Helen Chufe", "246246802", "helenchufe@gmail.com", "Av. Enchufe 123"},
        {"Sandra Matica", "357357913", "sandramatica@gmail.com", "Av. Teatral 123"},
        {"Marcos Corro", "468468024", "marcoscorro@gmail.com", "Av. Maraton 123"},
        {"Elba Lazo", "579579135", "elbalazo@gmail.com", "Av. Vaquera 123"},
        {"Omar Gen", "680680246", "omargen@gmail.com", "Av. Orilla 123"},
        {"Aitor Menta", "123123456", "aitormenta@gmail.com", "Av. Tormenta 123"},
        {"Susana Oria", "234234567", "susanaoria@gmail.com", "Av. Zanahoria 123"},
        {"Debora Meltrozo", "345345678", "deborameltrozo@gmail.com", "Av. Merienda 123"},
        {"Elena Nito", "456456789", "elenanito@gmail.com", "Av. Chiquita 123"},
        {"Zoila Vaca", "567567891", "zoilavaca@gmail.com", "Av. Lechera 123"},
        {"Rosa Melo", "678678912", "rosamelo@gmail.com", "Av. Perfumada 123"},
        {"Benito Camelo", "789789123", "benitocamelo@gmail.com", "Av. Camelia 123"},
        {"Ana Tomia", "891891234", "anatomia@gmail.com", "Av. Esqueleto 123"},
        {"Pere Gil", "912912345", "peregil@gmail.com", "Av. Condimento 123"},
        {"Olga Seosa", "321321654", "olgaseosa@gmail.com", "Av. Burbuja 123"},
        {"Armando Bronca", "432432765", "armandobronca@gmail.com", "Av. Quilombo 123"},
        {"Alan Brito", "543543876", "alanbrito@gmail.com", "Av. Alambrada 123"},
        {"Lucho Portuano", "654654987", "luchoportuano@gmail.com", "Av. Puerto 123"},
        {"Esteban Dido", "765765198", "estebandido@gmail.com", "Av. Bandidos 123"}};

    const Persona30 VETERINARIOS[30] = {
        {"Dr. Arturo Patorta", "1140010001", "arturopatorta@gmail.com", "Av. Patorta 123"},
        {"Dr. Mario Colmillos", "1140010002", "mariocolmillos@gmail.com", "Av. Colmo 123"},
        {"Dra. Rosa Plantita", "1140010003", "rosaplantita@gmail.com", "Av. Plantilandia 123"},
        {"Dr. Alfredo Fisgon", "1140010004", "alfredofisgon@gmail.com", "Av. Fisgoneta 123"},
        {"Dr. Pancho Peludo", "1140010005", "panchopeludo@gmail.com", "Av. Peluda 123"},
        {"Dra. Frida Pulga", "1140010006", "fridapulga@gmail.com", "Av. Saltarina 123"},
        {"Dr. Teo Tiburon", "1140010007", "teotiburon@gmail.com", "Av. Aletazo 123"},
        {"Dra. Cata Caniche", "1140010008", "catacaniche@gmail.com", "Av. Rulitos 123"},
        {"Dr. Pablo Hocico", "1140010009", "pablohocico@gmail.com", "Av. Hocicuda 123"},
        {"Dra. Ana Conda", "1140010010", "anaconda@gmail.com", "Av. Serpiente 123"},
        {"Dr. Leon Garra", "1140010011", "leongarra@gmail.com", "Av. Selvatica 123"},
        {"Dra. Paloma Pico", "1140010012", "palomapico@gmail.com", "Av. Palomar 123"},
        {"Dr. Nacho Bigote", "1140010013", "nachobigote@gmail.com", "Av. Bigotuda 123"},
        {"Dra. Luz Patitas", "1140010014", "luzpatitas@gmail.com", "Av. Patitas 123"},
        {"Dr. Tito Collar", "1140010015", "titocollar@gmail.com", "Av. Collares 123"},
        {"Dra. Mia Maullido", "1140010016", "miamaullido@gmail.com", "Av. Gatuna 123"},
        {"Dr. Beto Ladrido", "1140010017", "betoladrido@gmail.com", "Av. Perruna 123"},
        {"Dra. Sol Pulguitas", "1140010018", "solpulguitas@gmail.com", "Av. Pulgosa 123"},
        {"Dr. Rex Colita", "1140010019", "rexcolita@gmail.com", "Av. Meneo 123"},
        {"Dra. Nina Plumas", "1140010020", "ninaplumas@gmail.com", "Av. Plumero 123"},
        {"Dr. Hugo Hueso", "1140010021", "hugohueso@gmail.com", "Av. Huesuda 123"},
        {"Dra. Cleo Aleta", "1140010022", "cleoaleta@gmail.com", "Av. Pecera 123"},
        {"Dr. Fido Correa", "1140010023", "fidocorrea@gmail.com", "Av. Paseadora 123"},
        {"Dra. Mora Zarpas", "1140010024", "morazarpas@gmail.com", "Av. Rasguno 123"},
        {"Dr. Simon Pezuna", "1140010025", "simonpezuna@gmail.com", "Av. Granja 123"},
        {"Dra. Lola Orejas", "1140010026", "lolaorejas@gmail.com", "Av. Orejona 123"},
        {"Dr. Ciro Hamster", "1140010027", "cirohamster@gmail.com", "Av. Ruedita 123"},
        {"Dra. Eva Iguana", "1140010028", "evaiguana@gmail.com", "Av. Reptiles 123"},
        {"Dr. Juan Loro", "1140010029", "juanloro@gmail.com", "Av. Parlanchina 123"},
        {"Dra. Pia Cachorro", "1140010030", "piacachorro@gmail.com", "Av. Cuchas 123"}};

    // Especie: 1 perro, 2 gato, 3 ave, 4 roedor, 5 reptil, 6 pez, 7 exotico, 8 otro
    const Mascota30 MASCOTAS[30] = {
        {"Indi", 1}, {"Coca", 1}, {"Bigotes", 2}, {"Luna", 6}, {"Canela", 2},
        {"Pelusa", 2}, {"Rocky", 3}, {"Chispas", 1}, {"Kira", 4}, {"Simba", 7},
        {"Patitas", 2}, {"Peluso", 1}, {"Pinky", 1}, {"Pepe", 5}, {"Peter", 8},
        {"Toby", 1}, {"Michi", 2}, {"Piolin", 3}, {"Remy", 4}, {"Godzilla", 5},
        {"Burbuja", 6}, {"Kiwi", 7}, {"Firulais", 1}, {"Garfield", 2}, {"Paco", 3},
        {"Pancho", 1}, {"Nemo", 6}, {"Manchita", 2}, {"Copito", 4}, {"Frida", 8}};

    const Turno15 TURNOS[15] = {
        {"Control anual. Sano, se indica volver en 12 meses.", 8000},
        {"Vacuna antirrabica aplicada. Refuerzo en un anio.", 9500},
        {"Desparasitacion interna. Repetir en 3 meses.", 6000},
        {"Otitis leve. Gotas cada 12 horas por 7 dias.", 12500},
        {"Gastroenteritis. Dieta blanda por 5 dias.", 14000},
        {"Dermatitis por pulgas. Pipeta y banio medicado.", 13500},
        {"Limpieza dental sin complicaciones.", 25000},
        {"Herida superficial en pata. Curacion y vendaje.", 11000},
        {"Control de peso. Se ajusta la racion diaria.", 7000},
        {"Vacuna sextuple aplicada.", 10500},
        {"Conjuntivitis. Colirio cada 8 horas por 5 dias.", 9800},
        {"Corte de unias y control general.", 5500},
        {"Castracion programada. Control en 10 dias.", 60000},
        {"Resfrio. Reposo y control en una semana.", 8700},
        {"Chequeo de plumaje. Se sugiere mas vitaminas.", 7600}};

    FechaHora momento(int dia, int mes, int anio, int hora, int minuto) {
        Hora h;
        h.setHora(hora);
        h.setMinuto(minuto);
        h.setSegundo(1);
        FechaHora resultado;
        resultado.setFecha(Fecha(dia, mes, anio));
        resultado.setHora(h);
        return resultado;
    }

    // Escribe el .dat y su copia .bak solo si todavía no existen.
    template <typename T, typename Crear>
    bool generar(const char* base, Crear crear) {
        const char* extensiones[] = {".dat", ".bak"};
        for (const char* extension : extensiones) {
            char nombre[64];
            snprintf(nombre, sizeof(nombre), "%s%s", base, extension);

            FILE* existente = fopen(nombre, "rb");
            if (existente != nullptr) {
                fclose(existente);
                printf("  %-18s ya existe: no se toca\n", nombre);
                continue;
            }

            FILE* archivo = fopen(nombre, "wb");
            if (archivo == nullptr) {
                perror(nombre);
                return false;
            }
            for (int i = 0; i < 30; i++) {
                T registro = crear(i);
                if (fwrite(&registro, sizeof(T), 1, archivo) != 1) {
                    perror(nombre);
                    fclose(archivo);
                    return false;
                }
            }
            fclose(archivo);
            printf("  %-18s creado con 30 registros\n", nombre);
        }
        return true;
    }
}

int main() {
    bool ok = generar<Cliente>("clientes", [](int i) {
        const Persona30& p = CLIENTES[i];
        return Cliente(i + 1, p.nombre, p.telefono, p.email, p.direccion, true);
    });

    ok = generar<Veterinario>("veterinarios", [](int i) {
        const Persona30& p = VETERINARIOS[i];
        Veterinario veterinario(i + 1, p.nombre, p.telefono, p.email, p.direccion, FechaHora(), true);
        veterinario.setFechaHora(momento(1 + i % 28, 1 + i % 12, 2024, 9 + i % 9, 5 + i));
        return veterinario;
    }) && ok;

    ok = generar<Mascota>("mascotas", [](int i) {
        return Mascota(i + 1, MASCOTAS[i].nombre, MASCOTAS[i].especie,
                       Fecha(1 + (i * 7) % 28, 1 + (i * 5) % 12, 2015 + i % 9),
                       momento(1 + i % 28, 7, 2024, 9 + i % 9, 10 + i), i + 1, true);
    }) && ok;

    ok = generar<Consultas>("consultas", [](int i) {
        const Turno15& t = TURNOS[i % 15];
        int veterinario = (i % 4 == 0) ? 2 : 1 + (i * 7) % 30;
        return Consultas(i + 1, momento(1 + (i * 3) % 28, 1 + i % 12, 2026, 9 + i % 9, (i % 2) ? 30 : 15),
                         veterinario, 1 + (i * 11) % 30, t.diagnostico, t.importe + (i / 15) * 1500, true);
    }) && ok;

    return ok ? 0 : 1;
}
