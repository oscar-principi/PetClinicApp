# PetClinic App 🐾

Sistema de gestión para clínicas veterinarias, en **C++** y de consola. Nació como Proyecto Final Integrador de la materia Programación II: administra clientes, mascotas, veterinarios y turnos, genera reportes y guarda la información en archivos binarios.

![Presentación con huellas](docs/capturas/splash.png)

![Menú principal](docs/capturas/menu-principal.png)

## Funcionalidades

- **Clientes y mascotas:** alta, edición, baja, listado en fichas con dibujo y búsqueda por número o por nombre.
- **Veterinarios:** alta, edición, baja, búsqueda y listado.
- **Turnos:** se muestran con veterinario, mascota y dueño, ordenados por fecha. No se pueden asignar dos turnos al mismo veterinario en la misma fecha y hora.
- **Reportes:** facturación mensual, veterinario con más consultas en el mes y dueño de cada mascota.
- **Copias de seguridad:** copia, listado y restauración de cada archivo.
- **Datos validados:** la aplicación avisa y vuelve a pedir un dato incorrecto. Las cargas se cancelan con `0`.

## Capturas

| Mascotas | Clientes |
|---|---|
| ![Listado de mascotas](docs/capturas/mascotas.png) | ![Listado de clientes](docs/capturas/clientes.png) |

| Turnos | Veterinarios |
|---|---|
| ![Listado de turnos](docs/capturas/turnos.png) | ![Listado de veterinarios](docs/capturas/veterinarios.png) |

![Reporte de veterinario con más consultas](docs/capturas/reporte.png)

<sub>Imágenes generadas a partir de la salida de la aplicación, con datos ficticios.</sub>

## Cómo ejecutarlo en Linux

Requiere `g++`, `make` y una terminal de al menos 110 columnas por 35 filas.

```bash
git clone https://github.com/oscar-principi/PetClinicApp.git
cd PetClinicApp
make datos     # opcional: 30 registros ficticios por archivo (no pisa los existentes)
make run       # compila y ejecuta en la terminal actual
```

Otros comandos:

| Comando | Qué hace |
|---|---|
| `make ventana` | Abre la aplicación en una ventana nueva de QTerminal (Lubuntu) |
| `make icono` | Crea el acceso directo en el menú y en el escritorio (Lubuntu) |
| `PETCLINIC_SIN_SPLASH=1 make run` | Entra directo al menú, sin la presentación |

## Windows

Abrir `PetClinicApp.slnx` con Visual Studio. La compilación en Linux y en Windows se verifica con GitHub Actions.

Los datos (`.dat` y `.bak`) se guardan en la carpeta `PetClinicApp/` y no se suben al repositorio.

## Diseño

- Programación orientada a objetos, con diagrama UML previo.
- Separación entre la lógica de cada entidad, el manejo de archivos y la interfaz.
- Persistencia en archivos binarios de registros de tamaño fijo.
- Interfaz de consola con [rlutil](https://github.com/tapio/rlutil).

## Versiones

| Versión | Contenido |
|---|---|
| 8.0.0 | Código del proyecto final |
| 8.1.0 | Ejecución en Linux, corrección de errores y presentación animada |
| 8.2.0 | Turnos sin superposición, búsqueda por nombre, edición completa y reportes por mes y año |

El número está en el archivo `VERSION`. Cuando llega a `main` un número nuevo, GitHub Actions crea el tag y el release.

## Autores

Abraham Meza, Isaias Dabalos y Oscar Principi.
