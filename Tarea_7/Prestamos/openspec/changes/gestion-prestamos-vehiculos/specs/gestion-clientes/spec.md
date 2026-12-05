# Delta de especificación: Gestión de clientes

## Purpose

Permite registrar y mantener los clientes a los que se asocian los préstamos de
vehículos, conservando su información entre ejecuciones del programa.

## ADDED Requirements

### Requirement: Registrar cliente

El sistema SHALL permitir crear un cliente ingresando un nombre y un teléfono, y
SHALL asignarle un identificador numérico único. El nombre no puede estar vacío.

#### Scenario: Alta exitosa

- **WHEN** el usuario elige crear un cliente e ingresa un nombre y un teléfono
- **THEN** el sistema agrega el cliente con un identificador nuevo y confirma el alta

#### Scenario: Nombre vacío

- **WHEN** el usuario intenta crear un cliente sin ingresar nombre
- **THEN** el sistema rechaza el alta e informa que el nombre es obligatorio

### Requirement: Listar clientes

El sistema SHALL mostrar los clientes registrados con su identificador, nombre y
teléfono, en el orden en que fueron creados.

#### Scenario: Consulta con clientes

- **WHEN** el usuario elige listar clientes y existen clientes registrados
- **THEN** el sistema muestra una fila por cliente con identificador, nombre y teléfono

#### Scenario: Consulta sin clientes

- **WHEN** el usuario elige listar clientes y no hay clientes registrados
- **THEN** el sistema informa que no existen clientes

### Requirement: Modificar cliente

El sistema SHALL permitir modificar el nombre y el teléfono de un cliente existente,
identificado por su identificador, sin cambiar su identificador ni sus préstamos.

#### Scenario: Modificación exitosa

- **WHEN** el usuario indica un cliente existente y proporciona los nuevos datos
- **THEN** el sistema actualiza nombre y teléfono y conserva el identificador y sus préstamos

#### Scenario: Cliente inexistente

- **WHEN** el usuario indica un identificador que no corresponde a ningún cliente
- **THEN** el sistema informa que el cliente no existe y no modifica datos

### Requirement: Borrar cliente

El sistema SHALL permitir borrar un cliente existente. Antes de borrar, SHALL pedir
confirmación e informar cuántos préstamos se eliminarán junto con el cliente.

#### Scenario: Borrado confirmado

- **WHEN** el usuario elige borrar un cliente existente y confirma la operación
- **THEN** el sistema elimina el cliente y todos sus préstamos asociados

#### Scenario: Borrado cancelado

- **WHEN** el usuario elige borrar un cliente existente y rechaza la confirmación
- **THEN** el sistema conserva el cliente y sus préstamos sin cambios
