# interfaz-persistencia Specification

## Purpose

Define la interfaz de consola con cuadros de texto y garantiza que la información de la biblioteca se conserve entre ejecuciones mediante un archivo JSON.

## Requirements

### Requirement: Menú principal

El sistema SHALL mostrar al iniciar un menú principal dentro de un cuadro de texto con el título "SISTEMA DE BIBLIOTECA" y las opciones: gestionar libros, gestionar estudiantes, gestionar empleados, registrar préstamo, registrar devolución, listar préstamos y salir.

#### Scenario: Presentación del menú principal

- **WHEN** el programa inicia
- **THEN** muestra el cuadro con el título, las siete opciones numeradas y la línea "Seleccione una opcion:"

#### Scenario: Opción inválida

- **WHEN** el usuario ingresa una opción que no está en el menú
- **THEN** el sistema muestra un mensaje de error y vuelve a solicitar una opción

### Requirement: Pantallas con estilo uniforme

El sistema SHALL presentar los menús de gestión, los formularios y los reportes dentro de cuadros de texto con bordes, encabezado y opciones numeradas, manteniendo el mismo estilo del menú principal.

#### Scenario: Menú de gestión

- **WHEN** el usuario elige gestionar libros, estudiantes o empleados
- **THEN** el sistema muestra un cuadro con las opciones agregar, listar, modificar, eliminar y volver

#### Scenario: Formulario de préstamo

- **WHEN** el usuario elige registrar un préstamo
- **THEN** el sistema muestra un cuadro que solicita el identificador del libro, del estudiante y del empleado, la fecha de préstamo y la fecha prevista de devolución

### Requirement: Carga de datos

El sistema SHALL cargar los registros desde `datos.json` al iniciar. Si el archivo no existe, MUST iniciar con listas vacías sin terminar el programa.

#### Scenario: Archivo de datos existente

- **WHEN** el programa inicia y `datos.json` contiene registros válidos
- **THEN** el sistema carga los libros, estudiantes, empleados y préstamos guardados

#### Scenario: Archivo de datos inexistente

- **WHEN** el programa inicia y `datos.json` no existe
- **THEN** el sistema inicia con listas vacías y permite trabajar normalmente

### Requirement: Guardado de datos

El sistema SHALL guardar todos los registros en `datos.json` después de cada operación que modifique la información y al salir del programa.

#### Scenario: Guardado tras una modificación

- **WHEN** el usuario agrega, modifica o elimina un registro, o registra un préstamo o devolución
- **THEN** el sistema escribe el estado actualizado en `datos.json`

#### Scenario: Persistencia entre ejecuciones

- **WHEN** el usuario cierra el programa y lo vuelve a abrir
- **THEN** los datos guardados están disponibles nuevamente

### Requirement: Salida del programa

El sistema SHALL finalizar de forma ordenada al elegir la opción 0, guardando los datos y liberando la memoria reservada.

#### Scenario: Salir con la opción 0

- **WHEN** el usuario elige la opción 0 del menú principal
- **THEN** el programa guarda los datos, muestra un mensaje de despedida y termina
