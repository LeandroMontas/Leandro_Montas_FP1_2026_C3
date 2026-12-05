# Propuesta: Gestión de préstamos de vehículos

## Por qué

Se necesita un programa de consola sencillo, en lenguaje C, que permita a una persona
aprender y practicar el manejo de clientes, préstamos y reportes de pagos, conservando
la información entre ejecuciones en un archivo `datos.json`.

## Qué cambios

- Agregar un menú de consola con opciones para clientes, préstamos, reportes y salida.
- Permitir crear, modificar y borrar clientes (nombre y teléfono).
- Permitir crear préstamos asociados a un cliente con: valor del vehículo, precio,
  avance, cantidad de meses y porcentaje de interés anual.
- Calcular y mostrar, por cliente, la tabla de pagos mensuales con interés, abono a
  capital y saldo pendiente.
- Guardar y cargar clientes y préstamos en `datos.json`.
- Mantener el código en un solo archivo `main.c`, usando estructuras, arreglos de
  tamaño fijo, funciones y ciclos básicos.

**Supuestos confirmados**

- El valor del vehículo se guarda como dato informativo.
- El monto del préstamo es `precio - avance`.
- El interés es anual y se convierte a mensual dividiendo entre 12.
- No se agregan fechas, abonos extraordinarios, mora ni otras funcionalidades.

## Capacidades

### Nuevas capacidades

- `gestion-clientes`: alta, modificación, borrado y listado de clientes.
- `gestion-prestamos`: registro de préstamos y cálculo de la cuota mensual.
- `reportes-prestamos`: reporte por cliente con pagos mensuales y saldos.
- `persistencia-json`: carga y guardado de los datos en `datos.json`.

### Capacidades modificadas

Ninguna; el proyecto no tiene especificaciones previas.

## Impacto

- Se crea `main.c` con todo el programa.
- Se crea `datos.json` al guardar por primera vez.
- No se usan bibliotecas externas ni funcionalidades adicionales.
- El programa se compila con un compilador C estándar (por ejemplo, GCC).
