# Tasks

## 1. Estructuras y memoria dinamica

- [x] 1.1 Crear `main.c` con las estructuras `Libro`, `Estudiante`, `Empleado`, `Prestamo` y `Biblioteca`, y verificar que compile sin errores con `gcc -std=c11 -Wall -Wextra -c main.c -o main.o`
- [x] 1.2 Implementar las funciones de alta con `malloc` y `realloc`, busqueda por id y liberacion con `free`, y verificar que las advertencias de compilacion sean cero

## 2. Interfaz TUI

- [x] 2.1 Implementar los helpers de bordes, titulos centrados, lineas de cuadro y limpieza de pantalla, y verificar visualmente el estilo en una ejecucion de prueba
- [x] 2.2 Reproducir el menu principal exacto solicitado y los submenus de gestion con las opciones agregar, listar, modificar, eliminar y volver, y verificar que una opcion invalida muestre error sin salir
- [x] 2.3 Implementar la lectura segura con `fgets` y las validaciones de texto, entero positivo y fecha AAAA-MM-DD, y verificar entradas vacias, letras y fechas imposibles

## 3. Gestion de libros, estudiantes y empleados

- [x] 3.1 Implementar agregar y listar libros, estudiantes y empleados con identificadores unicos y campos obligatorios, y verificar que un id duplicado sea rechazado
- [x] 3.2 Implementar modificar y eliminar los tres tipos de registro, rechazando la eliminacion cuando exista un prestamo activo, y verificar ambos casos con datos de prueba
- [x] 3.3 Implementar los listados con cuadros y mensajes cuando no hay registros, y verificar que los datos se muestren completos y alineados

## 4. Prestamos y devoluciones

- [x] 4.1 Implementar el formulario de prestamo con id de libro, estudiante, empleado y fechas, validando existencia, disponibilidad y orden de fechas, y verificar los rechazos de libro inexistente, no disponible, estudiante inexistente y fecha invalida
- [x] 4.2 Implementar devoluciones por id de prestamo, actualizando la fecha real y la disponibilidad del libro, y verificar que un prestamo inexistente o ya devuelto sea rechazado
- [x] 4.3 Implementar el reporte de prestamos con datos de libro, estudiante, empleado, fechas, fecha real y estado Activo/Devuelto, y verificar el reporte vacio y el reporte con ambos estados

## 5. Persistencia en datos.json

- [x] 5.1 Implementar el guardado JSON de los cuatro arreglos con un objeto por linea, y verificar que `datos.json` sea JSON valido y contenga todos los campos
- [x] 5.2 Implementar la carga linea por linea al iniciar y el guardado despues de cada cambio y al salir, y verificar que los datos sobrevivan a cerrar y abrir el programa
- [x] 5.3 Crear `datos.json` de ejemplo mediante el propio programa y verificar que se cargue correctamente en una segunda ejecucion

## 6. Integracion, pruebas y entrega

- [x] 6.1 Compilar con `gcc -std=c11 -Wall -Wextra -c main.c -o main.o` y `gcc main.o -o Biblioteca.exe`, y verificar que no haya errores ni advertencias
- [x] 6.2 Ejecutar la matriz manual de `PRUEBAS.md` sobre `Biblioteca.exe` y corregir cualquier fallo encontrado
- [x] 6.3 Confirmar la presencia de `main.c`, `main.o`, `Biblioteca.exe` y `datos.json`, y verificar que el programa arranque desde la carpeta del proyecto

## Workflow follow-up

- Archivar el cambio con OpenSpec cuando la entrega este revisada.
- Verificar que las especificaciones principales queden actualizadas tras el archivado.
