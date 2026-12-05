# Delta de especificación: Reportes de préstamos

## Purpose

Permite consultar, para un cliente, sus préstamos y el detalle mes a mes de pagos,
intereses y saldo pendiente.

## ADDED Requirements

### Requirement: Reporte por cliente

El sistema SHALL mostrar, para un cliente existente, cada uno de sus préstamos con el
valor del vehículo, precio, avance, monto financiado, meses, interés anual y cuota
mensual.

#### Scenario: Cliente con préstamos

- **WHEN** el usuario solicita el reporte de un cliente que tiene préstamos
- **THEN** el sistema muestra los datos de cada préstamo del cliente

#### Scenario: Cliente sin préstamos

- **WHEN** el usuario solicita el reporte de un cliente que no tiene préstamos
- **THEN** el sistema informa que el cliente no tiene préstamos registrados

#### Scenario: Cliente inexistente

- **WHEN** el usuario solicita el reporte de un identificador que no existe
- **THEN** el sistema informa que el cliente no existe

### Requirement: Tabla de pagos mensuales

Para cada préstamo del reporte, el sistema SHALL mostrar una fila por mes con el número
de pago, la cuota, el interés del mes, el abono a capital y el saldo pendiente. El saldo
inicial SHALL ser el monto financiado y el interés del mes SHALL calcularse sobre el
saldo anterior.

#### Scenario: Primer pago

- **WHEN** el sistema muestra la tabla de pagos de un préstamo
- **THEN** la primera fila muestra el interés calculado sobre el monto financiado y el saldo restante después de la cuota

#### Scenario: Último pago

- **WHEN** el sistema muestra la última fila de la tabla de pagos
- **THEN** el saldo pendiente queda en cero, ajustando la última cuota si es necesario
