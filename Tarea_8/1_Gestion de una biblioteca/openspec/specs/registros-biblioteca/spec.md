# registros-biblioteca Specification

## Purpose

Permite administrar el catálogo de libros y los registros de estudiantes y empleados que participan en los préstamos de la biblioteca.

## Requirements

### Requirement: Gestión de libros

El sistema SHALL permitir agregar, listar, modificar y eliminar libros. Cada libro MUST tener un identificador único, título, autor, año de publicación y estado de disponibilidad.

#### Scenario: Agregar un libro válido

- **WHEN** el usuario elige agregar un libro e ingresa un identificador no registrado y datos completos
- **THEN** el sistema agrega el libro como disponible y lo muestra en el listado

#### Scenario: Identificador de libro duplicado

- **WHEN** el usuario intenta agregar un libro con un identificador que ya existe
- **THEN** el sistema rechaza el alta y muestra un mensaje de error

#### Scenario: Listado sin libros

- **WHEN** el usuario elige listar libros y no hay registros
- **THEN** el sistema muestra un mensaje indicando que no existen libros registrados

#### Scenario: Modificar un libro

- **WHEN** el usuario elige modificar un libro existente e ingresa nuevos datos válidos
- **THEN** el sistema actualiza el libro y conserva su identificador

#### Scenario: Eliminar un libro prestado

- **WHEN** el usuario intenta eliminar un libro que tiene un préstamo activo
- **THEN** el sistema rechaza la eliminación e indica que el libro no está disponible

### Requirement: Gestión de estudiantes

El sistema SHALL permitir agregar, listar, modificar y eliminar estudiantes. Cada estudiante MUST tener un identificador único, nombre y carrera.

#### Scenario: Agregar un estudiante válido

- **WHEN** el usuario elige agregar un estudiante e ingresa un identificador no registrado y datos completos
- **THEN** el sistema agrega el estudiante y lo muestra en el listado

#### Scenario: Identificador de estudiante duplicado

- **WHEN** el usuario intenta agregar un estudiante con un identificador que ya existe
- **THEN** el sistema rechaza el alta y muestra un mensaje de error

#### Scenario: Modificar un estudiante

- **WHEN** el usuario elige modificar un estudiante existente e ingresa nuevos datos válidos
- **THEN** el sistema actualiza los datos del estudiante

#### Scenario: Eliminar un estudiante con préstamo activo

- **WHEN** el usuario intenta eliminar un estudiante que tiene un préstamo activo
- **THEN** el sistema rechaza la eliminación e indica que primero debe registrar la devolución

### Requirement: Gestión de empleados

El sistema SHALL permitir agregar, listar, modificar y eliminar empleados. Cada empleado MUST tener un identificador único, nombre y cargo.

#### Scenario: Agregar un empleado válido

- **WHEN** el usuario elige agregar un empleado e ingresa un identificador no registrado y datos completos
- **THEN** el sistema agrega el empleado y lo muestra en el listado

#### Scenario: Identificador de empleado duplicado

- **WHEN** el usuario intenta agregar un empleado con un identificador que ya existe
- **THEN** el sistema rechaza el alta y muestra un mensaje de error

#### Scenario: Modificar un empleado

- **WHEN** el usuario elige modificar un empleado existente e ingresa nuevos datos válidos
- **THEN** el sistema actualiza los datos del empleado

#### Scenario: Eliminar un empleado con préstamo activo

- **WHEN** el usuario intenta eliminar un empleado que tiene un préstamo activo
- **THEN** el sistema rechaza la eliminación e indica que primero debe registrar la devolución

### Requirement: Validación de registros

El sistema SHALL validar que los campos obligatorios no estén vacíos y que los identificadores no se repitan dentro de su tipo de registro.

#### Scenario: Campo obligatorio vacío

- **WHEN** el usuario deja vacío un campo obligatorio de un formulario
- **THEN** el sistema muestra un mensaje de error y no guarda el registro

#### Scenario: Identificador inválido

- **WHEN** el usuario ingresa un identificador no numérico o menor o igual a cero
- **THEN** el sistema muestra un mensaje de error y solicita el dato nuevamente
