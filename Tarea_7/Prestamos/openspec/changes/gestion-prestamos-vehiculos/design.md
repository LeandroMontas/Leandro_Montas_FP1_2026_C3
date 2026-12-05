# Diseño técnico

## Contexto

El proyecto está vacío: solo existe la carpeta `openspec/`. Se implementará un programa
de consola en C estándar (C11), sin bibliotecas externas, pensado para alguien que está
aprendiendo. Los requisitos están en las especificaciones de `specs/`.

## Objetivos / No objetivos

**Objetivos**

- Un solo archivo fuente fácil de leer, con funciones pequeñas y nombres claros.
- Estructuras, arreglos de tamaño fijo y ciclos básicos, sin memoria dinámica.
- Persistencia legible en `datos.json` sin dependencias externas.
- Cálculos y reportes verificables con pruebas manuales sencillas.

**No objetivos**

- Fechas, mora, abonos extraordinarios, edición o borrado individual de préstamos.
- Varias monedas, concurrencia, archivos múltiples o interfaz gráfica.
- Un parser JSON genérico; solo se lee el formato que el propio programa escribe.

## Decisiones

### Un solo archivo `main.c`

Se usa un único archivo con secciones comentadas: estructuras, utilidades de entrada,
clientes, préstamos, reportes, persistencia y `main`. Evita explicar varios archivos y
encabezados a un principiante. Alternativa descartada: dividir en módulos `.c/.h`, que
agrega complejidad de compilación sin beneficio para este tamaño.

### Modelo de datos con arreglos fijos

```c
#define MAX_CLIENTES 50
#define MAX_PRESTAMOS 100

typedef struct {
    int id;
    char nombre[50];
    char telefono[20];
} Cliente;

typedef struct {
    int id;
    int clienteId;
    double valorVehiculo;
    double precio;
    double avance;
    int meses;
    double interesAnual;
} Prestamo;
```

Dos arreglos globales y dos contadores (`numClientes`, `numPrestamos`). Los préstamos se
relacionan con el cliente mediante `clienteId`. Al cargar el archivo, los identificadores
nuevos se calculan como el máximo existente más uno.

### Menú plano con `do-while` y `switch`

```
1. Crear cliente
2. Listar clientes
3. Modificar cliente
4. Borrar cliente
5. Crear prestamo
6. Reporte por cliente
7. Salir
```

Un solo menú evita submenús y anidamientos. Cada opción llama a una función; el ciclo
termina con la opción 7. Alternativa descartada: submenús de clientes/préstamos, que
duplican ciclos sin aportar claridad.

### Entrada de datos tolerante a errores

Funciones `leerEntero`, `leerDouble` y `leerCadena` basadas en `fgets` + `sscanf`.
Si la conversión falla, muestran un mensaje y vuelven a pedir el dato. `leerCadena`
elimina el salto de línea y rechaza cadenas vacías donde el dato es obligatorio. Los
textos de la interfaz se escriben sin tildes para evitar problemas de codificación en
la consola de Windows.

### Cálculo de la cuota

- `monto = precio - avance`
- `tasaMensual = interesAnual / 100.0 / 12.0`
- Si `tasaMensual == 0`: `cuota = monto / meses`
- Si no: `cuota = monto * tasaMensual / (1 - pow(1 + tasaMensual, -meses))`

Se usa `math.h` y se compila con `-lm` en Linux/macOS. En Windows con MinGW no hace
falta el flag.

### Tabla de pagos

Para cada préstamo se recorre del mes 1 a `meses`:

```
interes = saldo * tasaMensual
capital = cuota - interes
si es el ultimo mes o capital > saldo:
    capital = saldo
    cuotaDelMes = saldo + interes
saldo = saldo - capital
```

Se imprime `mes`, `cuotaDelMes`, `interes`, `capital` y `saldo` con `%.2f`. Al final se
fuerza `saldo = 0` para evitar residuos de punto flotante. Esta fórmula de cuota fija
(capitalización mensual) es la interpretación del interés anual solicitado.

### Borrado de cliente en cascada

Al borrar un cliente se cuentan sus préstamos, se pide confirmación indicando cuántos se
eliminarán y, si el usuario confirma, se eliminan esos préstamos compactando el arreglo.
No se agrega una opción para borrar préstamos por separado.

### Persistencia JSON

Formato escrito por el programa:

```json
{
  "clientes": [
    { "id": 1, "nombre": "Ana", "telefono": "555-1234" }
  ],
  "prestamos": [
    { "id": 1, "clienteId": 1, "valorVehiculo": 150000,
      "precio": 140000, "avance": 20000, "meses": 12, "interesAnual": 18 }
  ]
}
```

- **Escritura**: `guardarDatos()` recorre los arreglos con `fprintf`. Se llama después
  de cada alta, modificación o borrado, y antes de salir.
- **Lectura**: `cargarDatos()` lee el archivo completo en un búfer y usa un cursor con
  funciones auxiliares (`saltarEspacios`, `leerCadena`, `leerNumero`, `buscarCampo`)
  para extraer cada objeto. No es un parser JSON general.
- **Cadenas**: al guardar se escapan `"` y `\`; al leer se desescapan. Los saltos de
  línea no se permiten en nombres ni teléfonos.
- **Archivo ausente**: se inicia vacío sin error. **Archivo ilegible o inválido**: se
  muestra un mensaje y se inicia vacío, según la especificación.
- Alternativa descartada: usar una biblioteca JSON externa, que rompe el requisito de
  código sencillo y sin dependencias.

### Límites y validaciones

Antes de crear se verifica que haya espacio en el arreglo; si está lleno se informa y no
se modifica nada. Las validaciones numéricas siguen la especificación de préstamos.

## Riesgos / Compensaciones

- **Parser JSON casero frágil** → Solo se acepta el formato que el programa genera; ante
  cualquier duda se informa y se inicia vacío. Los datos se guardan tras cada cambio.
- **Errores de redondeo** → Se muestra con dos decimales y se ajusta la última cuota para
  que el saldo termine en cero.
- **Límites fijos de arreglos** → Se valida el espacio y se informa cuando está lleno;
  son suficientes para el alcance académico.
- **Borrado en cascada destructivo** → Se muestra la cantidad de préstamos afectados y se
  exige confirmación explícita.
- **Tildes y caracteres especiales en consola** → La interfaz usa texto sin tildes; los
  datos sí pueden contenerlos si la consola los admite.

## Plan de migración

No aplica: es un proyecto nuevo. La entrega consiste en `main.c` y el `datos.json` que se
genera en la primera ejecución.
