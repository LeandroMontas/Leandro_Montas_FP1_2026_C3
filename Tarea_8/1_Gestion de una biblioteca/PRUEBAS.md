# Estrategia de validacion y pruebas

## Enfoque

Se combinan tres niveles sencillos:

1. **Compilacion estricta:** compilar con `-Wall -Wextra` para detectar variables sin usar, conversiones peligrosas y firmas incorrectas.
2. **Pruebas manuales de flujo:** recorrer cada pantalla y cada operacion con datos validos e invalidos.
3. **Pruebas de persistencia:** cerrar y abrir el programa para comprobar que `datos.json` conserva los registros.

## Casos de prueba manuales

| # | Caso | Pasos | Resultado esperado |
|---|------|-------|--------------------|
| 1 | Menu principal | Ejecutar el programa | Se ve el cuadro con las opciones 1 a 6 y 0 |
| 2 | Opcion invalida | Ingresar `9` en el menu | Mensaje de error y menu nuevamente |
| 3 | Alta de libro | Libros > Agregar, id 1, datos completos | Libro listado como Disponible |
| 4 | Id duplicado | Agregar otro libro con id 1 | Rechazo con mensaje de error |
| 5 | Campo vacio | Agregar libro dejando el titulo vacio | Rechazo y solicitud nuevamente |
| 6 | Modificar libro | Cambiar titulo o autor del libro 1 | Listado muestra los datos nuevos |
| 7 | Alta de estudiante | Estudiantes > Agregar, id 1 | Estudiante listado |
| 8 | Alta de empleado | Empleados > Agregar, id 1 | Empleado listado |
| 9 | Prestamo valido | Libro 1, estudiante 1, empleado 1, fechas validas | Prestamo activo y libro No disponible |
| 10 | Libro no disponible | Intentar prestar otra vez el libro 1 | Rechazo por disponibilidad |
| 11 | Libro inexistente | Prestar libro 99 | Rechazo por libro inexistente |
| 12 | Estudiante inexistente | Prestar con estudiante 99 | Rechazo por estudiante inexistente |
| 13 | Fecha mal formada | Ingresar `2026/04/01` | Rechazo y nueva solicitud |
| 14 | Fecha imposible | Ingresar `2026-02-30` | Rechazo y nueva solicitud |
| 15 | Devolucion anterior | Prestamo 2026-04-10, devolucion 2026-04-09 | Rechazo por orden de fechas |
| 16 | Eliminar libro prestado | Libros > Eliminar id 1 | Rechazo por prestamo activo |
| 17 | Devolucion valida | Devolucion del prestamo 1 con fecha posterior | Estado Devuelto y libro Disponible |
| 18 | Devolucion repetida | Devolver otra vez el prestamo 1 | Rechazo por prestamo ya devuelto |
| 19 | Reporte de prestamos | Listar prestamos | Datos completos y estado correcto |
| 20 | Persistencia | Salir con 0, volver a ejecutar y listar | Los registros siguen presentes |
| 21 | JSON valido | Abrir `datos.json` | Estructura JSON con los cuatro arreglos |
| 22 | Salida limpia | Elegir 0 | Mensaje de despedida y cierre sin errores |

## Prueba de memoria

En Windows se puede compilar una version de diagnostico con:

```text
gcc -std=c11 -Wall -Wextra -g main.c -o Biblioteca_debug.exe
```

La revision se centra en que cada alta reserve memoria, cada eliminacion ajuste la cantidad y la salida libere los cuatro arreglos. Como comprobacion adicional, se puede compilar con `-fanalyzer` si la version de GCC lo soporta:

```text
gcc -std=c11 -Wall -Wextra -fanalyzer -c main.c -o main_analisis.o
```

## Criterio de aceptacion

El programa se considera correcto cuando compila sin advertencias, los 22 casos producen el resultado esperado y `datos.json` permite recuperar la informacion en una nueva ejecucion.
