# Design

## Context

El proyecto está vacío salvo por la configuración de OpenSpec. Se debe entregar un programa académico en C, compilable con GCC en Windows, sin dependencias externas. El usuario pidió expresamente un solo `main.c`, memoria dinámica, persistencia JSON y una interfaz de consola con cuadros. Las especificaciones del cambio describen el comportamiento; este documento explica cómo se implementará.

## Goals / Non-Goals

**Goals:**

- Mantener todo el programa en `main.c`, con estructuras, funciones, condicionales y ciclos comprensibles para un estudiante principiante.
- Usar `malloc`, `realloc` y `free` para los arreglos dinámicos de libros, estudiantes, empleados y préstamos.
- Implementar un lector y escritor JSON propio, sin librerías externas.
- Reutilizar funciones auxiliares para los cuadros, la lectura validada de datos y la búsqueda de registros.
- Generar `main.o` y `Biblioteca.exe` con GCC y dejar `datos.json` con datos de ejemplo utilizables.

**Non-Goals:**

- No se implementa una interfaz gráfica ni se usan bibliotecas como ncurses.
- No se agregan usuarios, contraseñas, reportes estadísticos ni múltiples copias por libro.
- No se modifica el identificador de un registro al editarlo.
- No se implementa un parser JSON genérico; solo se lee el formato que el propio programa escribe.

## Decisions

### Un solo archivo y estructuras simples

Se define una estructura por tipo de registro:

- `Libro`: id, título, autor, año y disponible.
- `Estudiante`: id, nombre y carrera.
- `Empleado`: id, nombre y cargo.
- `Prestamo`: id, ids de libro/estudiante/empleado, fecha de préstamo, fecha prevista de devolución, fecha real de devolución y activo.

Una estructura `Biblioteca` agrupa cuatro arreglos dinámicos con su cantidad y capacidad. Se pasa por puntero a las funciones para evitar variables globales.

**Alternativa descartada:** usar archivos separados o una base de datos. Aumentaría la complejidad y no lo pide el usuario.

### Arreglos dinámicos con crecimiento por duplicación

Cada alta comprueba si hay capacidad. Si no hay, se reservan 4 elementos con `malloc` la primera vez o se solicita el doble de capacidad con `realloc` al crecer. Si la reserva falla, se informa el error y no se altera el arreglo. Al eliminar se desplazan los elementos y se reduce la cantidad; al salir se liberan los cuatro arreglos con `free`.

**Alternativa descartada:** listas enlazadas. Son válidas, pero para el nivel solicitado los arreglos dinámicos son más directos de explicar y depurar.

### Persistencia JSON generada y leída por líneas

`datos.json` tendrá cuatro arreglos: `libros`, `estudiantes`, `empleados` y `prestamos`. Cada objeto se escribe en una sola línea, por ejemplo:

```json
{"id": 1, "titulo": "Cien anios de soledad", "autor": "Gabriel Garcia Marquez", "anio": 1967, "disponible": 1}
```

La carga lee el archivo línea por línea, detecta la sección actual y extrae los campos con funciones que buscan la clave, los dos puntos y el valor. Esto mantiene el código corto y comprensible. Se rechazan comillas dobles y barras invertidas en los textos ingresados para no romper el JSON.

**Alternativa descartada:** una librería JSON externa. El usuario pidió evitar dependencias. Un parser JSON completo también excedería el nivel esperado.

### Interfaz TUI con funciones reutilizables

Se usan funciones `imprimirBorde`, `imprimirTitulo` e `imprimirLinea` para dibujar cuadros. El menú principal reproduce el diseño exacto solicitado, con 32 guiones entre bordes. Los submenús, formularios y reportes usan el mismo estilo, con títulos centrados y opciones numeradas. `limpiarPantalla` usa `cls` en Windows y `clear` en otros sistemas.

La entrada se lee con `fgets` en lugar de `scanf`, y cada dato se valida en un ciclo hasta que sea correcto. Así se evitan problemas de buffer y se mantiene el control del flujo.

### Fechas como texto AAAA-MM-DD

Las fechas se guardan en `char[11]`. Se valida el formato, los rangos de mes y día y los años bisiestos. La comparación entre fechas se hace con `strcmp`, que es correcta porque el formato está ordenado de mayor a menor unidad. La devolución prevista no puede ser anterior al préstamo; la devolución real tampoco.

### Integridad de préstamos y eliminaciones

- Un libro solo se presta si existe y tiene `disponible == 1`.
- Estudiante y empleado deben existir.
- Al prestar, el libro pasa a `disponible = 0`; al devolver, vuelve a `1`.
- No se puede eliminar un libro, estudiante o empleado con un préstamo activo.
- Los préstamos históricos pueden quedar apuntando a registros eliminados; el reporte muestra `(registro eliminado)` en ese caso.

## Risks / Trade-offs

- **El parser de líneas falla si un usuario edita `datos.json` con objetos multilínea** → El archivo lo genera el programa con un objeto por línea; se documenta que no debe editarse a mano. Los errores de lectura se omiten sin terminar la ejecución.
- **Los textos con comillas o barras invertidas romperían el JSON** → La lectura de texto los rechaza con un mensaje claro.
- **Los datos no se protegen ante cortes durante el guardado** → El programa guarda después de cada cambio; para el alcance académico se considera suficiente.
- **La consola de Windows puede mostrar mal caracteres no ASCII** → La interfaz usa textos sin acentos y el programa no depende de la configuración regional.
- **Eliminar registros con historial deja referencias antiguas** → El reporte trata el caso como registro eliminado y no se pierde el préstamo histórico.

## Migration Plan

No hay datos previos ni despliegue. La compilación prevista es:

```text
gcc -std=c11 -Wall -Wextra -c main.c -o main.o
gcc main.o -o Biblioteca.exe
```

Al ejecutarse por primera vez sin `datos.json`, el programa inicia vacío. La entrega incluye un `datos.json` de ejemplo creado por el propio programa.
