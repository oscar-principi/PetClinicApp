PetClinic App 🐾 App Consola-Escritorio

Sistema integral para la gestión de clínicas veterinarias. Desarrollada como Proyecto Final Integrador para la materia Programación II. Esta aplicación permite administrar el flujo completo de una veterinaria, desde el registro de pacientes hasta la generación de reportes detallados, la solicitud de turnos, utilizando un sistema de persistencia basado en archivos.

## Cómo ejecutarlo (Linux)

Requiere `g++` y `make`, y una terminal de al menos 110 columnas por 35 filas.

```bash
make run       # compila y ejecuta en la terminal actual
make ventana   # compila y abre la app en una ventana nueva de QTerminal
```

Con `PETCLINIC_SIN_SPLASH=1 make run` arranca directo en el menú.

En Windows se puede abrir `PetClinicApp.slnx` con Visual Studio.

Los datos (`.dat` y `.bak`) se guardan en `PetClinicApp/` y no se suben al repositorio.

## Versiones

El número está en el archivo `VERSION`. Cuando llega a `main` un número nuevo, GitHub Actions crea el tag y el release.

## Autores

Abraham Meza, Isaias Dabalos y Oscar Principi.

📋 Funcionalidades
Gestión ABML (CRUD): Control total de Mascotas, Dueños, Veterinarios y Consultas.

Sistema de Reportes: Generación de estadísticas y listados filtrados para la toma de decisiones.

Persistencia de Datos: Implementación de un sistema de archivos para garantizar la persistencia de la información.

Interfaz de Consola Dinámica: Uso de la librería Rlutil para mejorar la experiencia de usuario.

🏗️ Diseño y Arquitectura
El proyecto fue concebido siguiendo principios de ingeniería de software para asegurar un código limpio y escalable:

Modelado UML: Estructura de clases y relaciones diseñada previamente para optimizar la jerarquía de objetos.

Modularización: Separación clara entre la lógica de negocio, la gestión de archivos y la interfaz de usuario.

Manejo de Archivos: Uso de archivos binarios para la lectura y escritura de registros en archivos.

🛠️ Herramientas
Lenguaje: C/C++

Interfaz: Rlutil (Librería para manejo de consola)

IDE: Visual Studio Community


#Menu Principal
<img width="1107" height="621" alt="image" src="https://github.com/user-attachments/assets/f7ce59d3-bc33-4e98-90d7-0c1234d55fbe" />

#Menu Clientes
<img width="1105" height="618" alt="image" src="https://github.com/user-attachments/assets/2e89c7f1-bbab-4a58-b93f-1566d482315f" />

#Registro Cliente
<img width="1102" height="620" alt="image" src="https://github.com/user-attachments/assets/558553ae-4e49-41d0-9886-104b9aa09f01" />

#Listado de usuarios
<img width="1104" height="619" alt="image" src="https://github.com/user-attachments/assets/885a7e0a-d52d-425d-ae91-f7022be34dd3" />

#Registro de Mascotas
<img width="1098" height="618" alt="image" src="https://github.com/user-attachments/assets/69ed4e85-d461-44ec-b52e-0d4e653d5c2a" />

#Listado de Mascotas
<img width="1099" height="617" alt="image" src="https://github.com/user-attachments/assets/dd80c8cc-ebaa-42fb-b7da-d65a2c0fd6a0" />
