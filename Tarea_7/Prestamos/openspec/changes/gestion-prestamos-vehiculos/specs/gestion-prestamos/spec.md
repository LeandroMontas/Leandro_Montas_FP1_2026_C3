# Delta de especificación: Gestión de préstamos

## Purpose

Permite registrar préstamos de vehículos asociados a un cliente y determinar el monto
financiado y la cuota mensual que se usarán en los reportes.

## ADDED Requirements

### Requirement: Crear préstamo

El sistema SHALL permitir crear un préstamo para un cliente existente ingresando el
valor del vehículo, el precio, el avance, la cantidad de meses y el porcentaje de
interés anual. El monto del préstamo SHALL ser el precio menos el avance.

#### Scenario: Alta exitosa

- **WHEN** el usuario elige crear un préstamo, indica un cliente existente y datos válidos
- **THEN** el sistema guarda el préstamo asociado al cliente y muestra el monto financiado

#### Scenario: Cliente inexistente

- **WHEN** el usuario indica un cliente que no existe
- **THEN** el sistema rechaza el préstamo e informa que el cliente no existe

### Requirement: Validar datos del préstamo

El sistema SHALL rechazar un préstamo cuando el precio no sea mayor que cero, cuando el
avance sea negativo o mayor o igual al precio, cuando los meses no sean un entero mayor
que cero o cuando el interés anual sea negativo.

#### Scenario: Avance igual al precio

- **WHEN** el usuario ingresa un avance igual al precio del vehículo
- **THEN** el sistema rechaza el préstamo e informa que el avance debe ser menor que el precio

#### Scenario: Meses inválidos

- **WHEN** el usuario ingresa cero meses o una cantidad negativa
- **THEN** el sistema rechaza el préstamo e informa que los meses deben ser mayores que cero

#### Scenario: Interés negativo

- **WHEN** el usuario ingresa un porcentaje de interés anual negativo
- **THEN** el sistema rechaza el préstamo e informa que el interés no puede ser negativo

### Requirement: Calcular la cuota mensual

El sistema SHALL calcular una cuota mensual fija usando el monto financiado, la tasa
mensual igual al interés anual dividido entre 12 y la cantidad de meses. Si el interés
es cero, la cuota SHALL ser el monto financiado dividido entre los meses.

#### Scenario: Préstamo con interés

- **WHEN** el préstamo tiene un interés anual mayor que cero
- **THEN** el sistema calcula la cuota con la fórmula de amortización de cuota fija

#### Scenario: Préstamo sin interés

- **WHEN** el préstamo tiene un interés anual igual a cero
- **THEN** el sistema calcula la cuota dividiendo el monto financiado entre los meses
