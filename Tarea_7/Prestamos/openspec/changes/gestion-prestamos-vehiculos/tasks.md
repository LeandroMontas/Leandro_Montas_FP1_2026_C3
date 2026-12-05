# Tareas

## 1. Base del programa

- [x] 1.1 Crear `main.c` con las estructuras `Cliente` y `Prestamo`, los arreglos `clientes[MAX_CLIENTES]` y `prestamos[MAX_PRESTAMOS]`, los contadores y las constantes de límite; verificar que compila con `gcc -std=c11 -Wall -Wextra main.c -o prestamos`.
- [x] 1.2 Implementar `leerEntero`, `leerDouble` y `leerCadena` con `fgets` y validación de entrada; verificar que rechazan texto inválido y vuelven a pedir el dato.
- [x] 1.3 Implementar el menú plano con `do-while` y `switch` (crear/listar/modificar/borrar cliente, crear préstamo, reporte, salir); verificar que cada opción llama a su función y que la opción 7 termina el programa.

## 2. Clientes

- [x] 2.1 Implementar el alta de cliente con identificador nuevo y nombre obligatorio; verificar que un alta válida aparece al listar y que un nombre vacío se rechaza.
- [x] 2.2 Implementar el listado de clientes con identificador, nombre y teléfono; verificar que muestra los clientes en orden y avisa cuando no hay ninguno.
- [x] 2.3 Implementar la modificación por identificador; verificar que cambia nombre y teléfono, conserva el identificador y rechaza identificadores inexistentes.
- [x] 2.4 Implementar el borrado con confirmación y eliminación en cascada de los préstamos del cliente; verificar que cancelar no cambia datos y que confirmar elimina cliente y préstamos.

## 3. Préstamos

- [x] 3.1 Implementar el alta de préstamo asociado a un cliente existente, guardando valor del vehículo, precio, avance, meses e interés anual; verificar que el monto mostrado es `precio - avance`.
- [x] 3.2 Validar precio mayor que cero, avance entre cero y menor que el precio, meses enteros mayores que cero e interés no negativo; verificar cada caso con entradas inválidas.
- [x] 3.3 Implementar el cálculo de la cuota fija con tasa mensual `interesAnual / 100 / 12` y el caso especial de interés cero; verificar con un préstamo de 120000 a 12 meses al 0 % (cuota 10000) y con otro al 12 % (cuota aproximada 10661.85).

## 4. Reportes

- [x] 4.1 Implementar el reporte por cliente con los datos de cada préstamo; verificar un cliente con préstamos, uno sin préstamos y un identificador inexistente.
- [x] 4.2 Implementar la tabla mensual con mes, cuota, interés, capital y saldo, ajustando la última cuota; verificar que el saldo final es 0.00 y que el interés del primer mes corresponde al monto financiado por la tasa mensual.

## 5. Persistencia en `datos.json`

- [x] 5.1 Implementar `guardarDatos` con los arreglos `clientes` y `prestamos`, escapando comillas y barras invertidas; verificar que el archivo generado se puede abrir y contiene todos los campos.
- [x] 5.2 Implementar `cargarDatos` para el formato propio del programa, calculando los siguientes identificadores; verificar que al reiniciar se recuperan clientes y préstamos y que los reportes siguen funcionando.
- [x] 5.3 Manejar archivo inexistente, archivo inválido y fallo de escritura con mensajes claros; verificar que sin archivo inicia vacío, que un archivo corrupto avisa y no bloquea el menú, y que un error al guardar se informa.
- [x] 5.4 Llamar a `guardarDatos` tras cada alta, modificación o borrado y antes de salir; verificar que los cambios sobreviven a cerrar y volver a abrir el programa.

## 6. Verificación final

- [x] 6.1 Compilar con `gcc -std=c11 -Wall -Wextra main.c -o prestamos` (y `-lm` en Linux/macOS) sin advertencias; verificar el binario generado.
- [x] 6.2 Ejecutar un flujo completo: crear dos clientes, crear un préstamo en cada uno, generar reportes, modificar un cliente, borrar un cliente con préstamos y reiniciar el programa; verificar que los datos y reportes coinciden en cada paso.
- [x] 6.3 Revisar que no se agregaron funcionalidades fuera de las especificaciones (fechas, abonos extra, borrado individual de préstamos, etc.); confirmar que el código usa solo estructuras, arreglos, funciones y ciclos básicos.
