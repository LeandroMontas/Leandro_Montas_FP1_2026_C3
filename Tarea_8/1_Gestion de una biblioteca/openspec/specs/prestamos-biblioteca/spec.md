# prestamos-biblioteca Specification

## Purpose

Registra los préstamos de libros a estudiantes atendidos por empleados, controla la disponibilidad del material y permite consultar el estado de cada préstamo.

## Requirements

### Requirement: Registrar préstamo

El sistema SHALL registrar un préstamo solicitando el identificador del libro, del estudiante y del empleado, la fecha de préstamo y la fecha prevista de devolución. El libro MUST existir y estar disponible, y el estudiante y el empleado MUST existir.

#### Scenario: Préstamo válido

- **WHEN** el usuario ingresa un libro disponible, un estudiante y un empleado existentes, y fechas válidas
- **THEN** el sistema registra el préstamo como activo y marca el libro como no disponible

#### Scenario: Libro inexistente

- **WHEN** el usuario ingresa un identificador de libro que no está registrado
- **THEN** el sistema rechaza el préstamo y muestra un mensaje de error

#### Scenario: Libro no disponible

- **WHEN** el usuario intenta prestar un libro que ya tiene un préstamo activo
- **THEN** el sistema rechaza el préstamo e indica que el libro no está disponible

#### Scenario: Estudiante o empleado inexistente

- **WHEN** el usuario ingresa un estudiante o un empleado que no está registrado
- **THEN** el sistema rechaza el préstamo y muestra un mensaje de error

### Requirement: Validación de fechas

El sistema SHALL aceptar fechas en formato AAAA-MM-DD y MUST rechazar fechas inválidas o una fecha prevista de devolución anterior a la fecha de préstamo.

#### Scenario: Formato de fecha incorrecto

- **WHEN** el usuario ingresa una fecha que no cumple el formato AAAA-MM-DD
- **THEN** el sistema muestra un mensaje de error y solicita la fecha nuevamente

#### Scenario: Devolución anterior al préstamo

- **WHEN** el usuario ingresa una fecha prevista de devolución anterior a la fecha de préstamo
- **THEN** el sistema rechaza el préstamo y muestra un mensaje de error

### Requirement: Registrar devolución

El sistema SHALL registrar la devolución de un préstamo activo, guardar la fecha de devolución y volver a marcar el libro como disponible.

#### Scenario: Devolución válida

- **WHEN** el usuario ingresa el identificador de un préstamo activo y una fecha de devolución válida
- **THEN** el sistema marca el préstamo como devuelto, guarda la fecha y deja el libro disponible

#### Scenario: Préstamo inexistente o ya devuelto

- **WHEN** el usuario ingresa un préstamo que no existe o que ya fue devuelto
- **THEN** el sistema rechaza la operación y muestra un mensaje de error

### Requirement: Listar préstamos

El sistema SHALL mostrar los préstamos registrados con el identificador del préstamo, los datos del libro, del estudiante y del empleado, las fechas de préstamo y devolución prevista, la fecha de devolución real cuando exista y el estado del préstamo.

#### Scenario: Reporte con préstamos activos y devueltos

- **WHEN** el usuario elige listar préstamos y existen registros
- **THEN** el sistema muestra cada préstamo con sus datos y el estado "Activo" o "Devuelto"

#### Scenario: Reporte sin préstamos

- **WHEN** el usuario elige listar préstamos y no hay registros
- **THEN** el sistema muestra un mensaje indicando que no existen préstamos registrados
