# Proposal

## Why

Se necesita un programa académico en C que demuestre el uso de memoria dinámica, estructuras, archivos y validación básica mediante un caso real: la gestión de una biblioteca. El programa debe ser comprensible para un estudiante principiante y conservar los datos entre ejecuciones.

## What Changes

- Se crea un programa único `main.c` con una interfaz de consola tipo TUI basada en cuadros de texto.
- Se agrega la gestión completa (agregar, listar, modificar y eliminar) de libros, estudiantes y empleados.
- Se agrega el registro de préstamos y devoluciones, con fechas de préstamo y devolución prevista.
- Se controla la disponibilidad de los libros y se valida que el libro, el estudiante y el empleado existan.
- Se persiste toda la información en `datos.json`, cargándola al iniciar y guardándola al modificar o salir.
- Se documenta una estrategia breve de validación y pruebas manuales.
- El proyecto se compila con GCC para generar `main.o` y `Biblioteca.exe`.

## Capabilities

### New Capabilities

- `registros-biblioteca`: alta, listado, modificación y eliminación de libros, estudiantes y empleados, con identificadores únicos y validación de campos.
- `prestamos-biblioteca`: registro y devolución de préstamos, control de disponibilidad de libros, validación de registros y fechas, y reporte del estado del préstamo.
- `interfaz-persistencia`: pantallas TUI con cuadros, menús y formularios coherentes; carga y guardado de datos en `datos.json`.

### Modified Capabilities

Ninguna. El proyecto no tiene capacidades existentes.

## Impact

- Código nuevo: `main.c`.
- Artefactos de compilación: `main.o`, `Biblioteca.exe`.
- Datos persistentes: `datos.json`.
- Sin dependencias externas; solo bibliotecas estándar de C.
- No se inicializa Git ni se publica nada en repositorios remotos.
