# Delta de especificación: Persistencia en JSON

## Purpose

Permite conservar los clientes y préstamos entre ejecuciones del programa mediante un
archivo `datos.json` legible.

## ADDED Requirements

### Requirement: Guardar datos

El sistema SHALL guardar todos los clientes y préstamos en `datos.json` después de cada
operación que modifique los datos y al salir del programa.

#### Scenario: Guardado tras un alta

- **WHEN** el usuario crea, modifica o borra un cliente o un préstamo
- **THEN** el sistema escribe el estado actualizado en `datos.json`

#### Scenario: Salida del programa

- **WHEN** el usuario elige salir del menú
- **THEN** el sistema guarda los datos antes de terminar

### Requirement: Cargar datos al iniciar

El sistema SHALL leer `datos.json` al iniciar y recuperar los clientes y préstamos
guardados. Si el archivo no existe, SHALL iniciar sin datos.

#### Scenario: Archivo existente

- **WHEN** el programa inicia y `datos.json` existe con datos válidos
- **THEN** el sistema carga los clientes y préstamos y los deja disponibles en el menú

#### Scenario: Archivo inexistente

- **WHEN** el programa inicia y `datos.json` no existe
- **THEN** el sistema inicia con cero clientes y cero préstamos sin mostrar error

#### Scenario: Archivo ilegible

- **WHEN** el programa inicia y `datos.json` no se puede leer o no tiene el formato esperado
- **THEN** el sistema informa el problema e inicia sin datos

### Requirement: Formato del archivo

El archivo `datos.json` SHALL ser texto JSON con un arreglo `clientes` y un arreglo
`prestamos`, y cada préstamo SHALL incluir el identificador del cliente al que pertenece.

#### Scenario: Contenido del archivo

- **WHEN** el sistema guarda datos con clientes y préstamos
- **THEN** `datos.json` contiene los arreglos `clientes` y `prestamos` con todos sus campos
