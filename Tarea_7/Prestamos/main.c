/*
 * Gestion de prestamos de vehiculos
 *
 * Programa de consola en C basico.
 * Guarda los datos en datos.json.
 *
 * Compilacion:
 *   gcc -std=c11 -Wall -Wextra -c main.c -o main.o
 *   gcc main.o -o Prestamos.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_CLIENTES 50
#define MAX_PRESTAMOS 100
#define TAM_BUFFER_JSON 65536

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

static Cliente clientes[MAX_CLIENTES];
static Prestamo prestamos[MAX_PRESTAMOS];
static int numClientes = 0;
static int numPrestamos = 0;
static int siguienteIdCliente = 1;
static int siguienteIdPrestamo = 1;
static char bufferJson[TAM_BUFFER_JSON];

/* Prototipos de las funciones principales */
static void leerLinea(char *linea, int tam);
static void quitarSaltoLinea(char *texto);
static int leerEntero(const char *mensaje);
static double leerDouble(const char *mensaje);
static void leerCadena(const char *mensaje, char *destino, int tam);

static int buscarCliente(int id);
static int buscarPrestamo(int id);
static void crearCliente(void);
static void listarClientes(void);
static void modificarCliente(void);
static void borrarCliente(void);

static double calcularCuota(double monto, int meses, double interesAnual);
static void crearPrestamo(void);

static void mostrarTablaPagos(const Prestamo *prestamo);
static void reporteCliente(void);

static void escribirCadenaJson(FILE *archivo, const char *texto);
static void guardarDatos(void);
static void cargarDatos(void);

int main(void) {
    int opcion;

    cargarDatos();

    do {
        printf("\n=== GESTION DE PRESTAMOS DE VEHICULOS ===\n");
        printf("1. Crear cliente\n");
        printf("2. Listar clientes\n");
        printf("3. Modificar cliente\n");
        printf("4. Borrar cliente\n");
        printf("5. Crear prestamo\n");
        printf("6. Reporte por cliente\n");
        printf("7. Salir\n");

        opcion = leerEntero("Opcion: ");

        switch (opcion) {
            case 1:
                crearCliente();
                break;
            case 2:
                listarClientes();
                break;
            case 3:
                modificarCliente();
                break;
            case 4:
                borrarCliente();
                break;
            case 5:
                crearPrestamo();
                break;
            case 6:
                reporteCliente();
                break;
            case 7:
                guardarDatos();
                printf("\nDatos guardados. Hasta luego.\n");
                break;
            default:
                printf("Opcion invalida. Intente de nuevo.\n");
                break;
        }
    } while (opcion != 7);

    return 0;
}

/* ------------------------------------------------------------------ */
/* Lectura de datos por teclado                                       */
/* ------------------------------------------------------------------ */

static void leerLinea(char *linea, int tam) {
    if (fgets(linea, tam, stdin) == NULL) {
        exit(0);
    }

    /* Si la linea no cabe completa, se descarta el resto. */
    if (strchr(linea, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* descartar caracteres sobrantes */
        }
    }
}

static void quitarSaltoLinea(char *texto) {
    int n = (int)strlen(texto);

    while (n > 0 && (texto[n - 1] == '\n' || texto[n - 1] == '\r')) {
        texto[n - 1] = '\0';
        n--;
    }
}

static int leerEntero(const char *mensaje) {
    char linea[100];
    char extra;
    int valor;

    while (1) {
        printf("%s", mensaje);
        leerLinea(linea, sizeof(linea));

        if (sscanf(linea, "%d %c", &valor, &extra) == 1) {
            return valor;
        }

        printf("Entrada invalida. Debe ingresar un numero entero.\n");
    }
}

static double leerDouble(const char *mensaje) {
    char linea[100];
    char extra;
    double valor;

    while (1) {
        printf("%s", mensaje);
        leerLinea(linea, sizeof(linea));

        if (sscanf(linea, "%lf %c", &valor, &extra) == 1 && isfinite(valor)) {
            return valor;
        }

        printf("Entrada invalida. Debe ingresar un numero.\n");
    }
}

static void leerCadena(const char *mensaje, char *destino, int tam) {
    while (1) {
        printf("%s", mensaje);
        leerLinea(destino, tam);
        quitarSaltoLinea(destino);

        if (destino[0] != '\0') {
            return;
        }

        printf("El dato no puede estar vacio.\n");
    }
}

/* ------------------------------------------------------------------ */
/* Clientes                                                           */
/* ------------------------------------------------------------------ */

static int buscarCliente(int id) {
    int i;

    for (i = 0; i < numClientes; i++) {
        if (clientes[i].id == id) {
            return i;
        }
    }

    return -1;
}

static int buscarPrestamo(int id) {
    int i;

    for (i = 0; i < numPrestamos; i++) {
        if (prestamos[i].id == id) {
            return i;
        }
    }

    return -1;
}

static void crearCliente(void) {
    Cliente nuevo;

    if (numClientes >= MAX_CLIENTES) {
        printf("No se pueden registrar mas clientes. Limite alcanzado: %d.\n", MAX_CLIENTES);
        return;
    }

    printf("\n--- NUEVO CLIENTE ---\n");
    leerCadena("Nombre: ", nuevo.nombre, sizeof(nuevo.nombre));
    leerCadena("Telefono: ", nuevo.telefono, sizeof(nuevo.telefono));

    nuevo.id = siguienteIdCliente;
    siguienteIdCliente++;

    clientes[numClientes] = nuevo;
    numClientes++;
    guardarDatos();

    printf("Cliente creado con ID %d.\n", nuevo.id);
}

static void listarClientes(void) {
    int i;

    if (numClientes == 0) {
        printf("No existen clientes registrados.\n");
        return;
    }

    printf("\n%-5s %-30s %-15s\n", "ID", "NOMBRE", "TELEFONO");
    printf("-----------------------------------------------------\n");

    for (i = 0; i < numClientes; i++) {
        printf("%-5d %-30s %-15s\n",
               clientes[i].id,
               clientes[i].nombre,
               clientes[i].telefono);
    }
}

static void modificarCliente(void) {
    int id;
    int indice;

    if (numClientes == 0) {
        printf("No existen clientes registrados.\n");
        return;
    }

    listarClientes();
    id = leerEntero("ID del cliente a modificar: ");
    indice = buscarCliente(id);

    if (indice == -1) {
        printf("El cliente no existe.\n");
        return;
    }

    printf("Datos actuales: %s - %s\n",
           clientes[indice].nombre,
           clientes[indice].telefono);

    leerCadena("Nuevo nombre: ", clientes[indice].nombre, sizeof(clientes[indice].nombre));
    leerCadena("Nuevo telefono: ", clientes[indice].telefono, sizeof(clientes[indice].telefono));

    guardarDatos();
    printf("Cliente modificado.\n");
}

static void borrarCliente(void) {
    int id;
    int indice;
    int i;
    int j;
    int prestamosAsociados = 0;

    if (numClientes == 0) {
        printf("No existen clientes registrados.\n");
        return;
    }

    listarClientes();
    id = leerEntero("ID del cliente a borrar: ");
    indice = buscarCliente(id);

    if (indice == -1) {
        printf("El cliente no existe.\n");
        return;
    }

    for (i = 0; i < numPrestamos; i++) {
        if (prestamos[i].clienteId == id) {
            prestamosAsociados++;
        }
    }

    printf("El cliente %s tiene %d prestamo(s) asociado(s).\n",
           clientes[indice].nombre,
           prestamosAsociados);

    if (leerEntero("Confirma el borrado? (1 = si, 0 = no): ") != 1) {
        printf("Borrado cancelado.\n");
        return;
    }

    /* Eliminar los prestamos del cliente. */
    j = 0;
    for (i = 0; i < numPrestamos; i++) {
        if (prestamos[i].clienteId != id) {
            prestamos[j] = prestamos[i];
            j++;
        }
    }
    numPrestamos = j;

    /* Eliminar el cliente. */
    for (i = indice; i < numClientes - 1; i++) {
        clientes[i] = clientes[i + 1];
    }
    numClientes--;

    guardarDatos();
    printf("Cliente y prestamos asociados eliminados.\n");
}

/* ------------------------------------------------------------------ */
/* Prestamos                                                          */
/* ------------------------------------------------------------------ */

static double calcularCuota(double monto, int meses, double interesAnual) {
    double tasaMensual = interesAnual / 100.0 / 12.0;

    if (tasaMensual == 0.0) {
        return monto / meses;
    }

    return monto * tasaMensual /
           (1.0 - pow(1.0 + tasaMensual, (double)(-meses)));
}

static void crearPrestamo(void) {
    Prestamo nuevo;
    int idCliente;
    int indice;
    double monto;
    double cuota;

    if (numClientes == 0) {
        printf("Primero debe registrar un cliente.\n");
        return;
    }

    if (numPrestamos >= MAX_PRESTAMOS) {
        printf("No se pueden registrar mas prestamos. Limite alcanzado: %d.\n", MAX_PRESTAMOS);
        return;
    }

    listarClientes();
    idCliente = leerEntero("ID del cliente: ");
    indice = buscarCliente(idCliente);

    if (indice == -1) {
        printf("El cliente no existe.\n");
        return;
    }

    printf("\n--- NUEVO PRESTAMO ---\n");
    printf("Cliente: %s\n", clientes[indice].nombre);

    nuevo.valorVehiculo = leerDouble("Valor del vehiculo: ");

    do {
        nuevo.precio = leerDouble("Precio: ");
        if (nuevo.precio <= 0.0) {
            printf("El precio debe ser mayor que cero.\n");
        }
    } while (nuevo.precio <= 0.0);

    do {
        nuevo.avance = leerDouble("Avance del cliente: ");
        if (nuevo.avance < 0.0 || nuevo.avance >= nuevo.precio) {
            printf("El avance debe ser mayor o igual a cero y menor que el precio.\n");
        }
    } while (nuevo.avance < 0.0 || nuevo.avance >= nuevo.precio);

    do {
        nuevo.meses = leerEntero("Cantidad de meses: ");
        if (nuevo.meses <= 0) {
            printf("Los meses deben ser mayores que cero.\n");
        }
    } while (nuevo.meses <= 0);

    do {
        nuevo.interesAnual = leerDouble("Interes anual (%): ");
        if (nuevo.interesAnual < 0.0) {
            printf("El interes no puede ser negativo.\n");
        }
    } while (nuevo.interesAnual < 0.0);

    nuevo.id = siguienteIdPrestamo;
    siguienteIdPrestamo++;
    nuevo.clienteId = idCliente;

    monto = nuevo.precio - nuevo.avance;
    cuota = calcularCuota(monto, nuevo.meses, nuevo.interesAnual);

    prestamos[numPrestamos] = nuevo;
    numPrestamos++;
    guardarDatos();

    printf("Prestamo creado con ID %d.\n", nuevo.id);
    printf("Monto financiado: %.2f\n", monto);
    printf("Cuota mensual: %.2f\n", cuota);
}

/* ------------------------------------------------------------------ */
/* Reportes                                                           */
/* ------------------------------------------------------------------ */

static void mostrarTablaPagos(const Prestamo *prestamo) {
    double monto = prestamo->precio - prestamo->avance;
    double tasaMensual = prestamo->interesAnual / 100.0 / 12.0;
    double cuota = calcularCuota(monto, prestamo->meses, prestamo->interesAnual);
    double saldo = monto;
    int mes;

    printf("\n  Tabla de pagos del prestamo %d\n", prestamo->id);
    printf("  %-6s %12s %12s %12s %12s\n", "Mes", "Cuota", "Interes", "Capital", "Saldo");
    printf("  --------------------------------------------------------------------\n");

    for (mes = 1; mes <= prestamo->meses; mes++) {
        double interes = saldo * tasaMensual;
        double capital = cuota - interes;
        double cuotaDelMes = cuota;

        if (mes == prestamo->meses || capital > saldo) {
            capital = saldo;
            cuotaDelMes = saldo + interes;
        }

        saldo = saldo - capital;
        if (saldo < 0.005) {
            saldo = 0.0;
        }

        printf("  %-6d %12.2f %12.2f %12.2f %12.2f\n",
               mes, cuotaDelMes, interes, capital, saldo);
    }
}

static void reporteCliente(void) {
    int id;
    int indice;
    int i;
    int encontrados = 0;

    if (numClientes == 0) {
        printf("No existen clientes registrados.\n");
        return;
    }

    listarClientes();
    id = leerEntero("ID del cliente para el reporte: ");
    indice = buscarCliente(id);

    if (indice == -1) {
        printf("El cliente no existe.\n");
        return;
    }

    printf("\n=== REPORTE DEL CLIENTE %d: %s ===\n", clientes[indice].id, clientes[indice].nombre);

    for (i = 0; i < numPrestamos; i++) {
        if (prestamos[i].clienteId == id) {
            const Prestamo *p = &prestamos[i];
            double monto = p->precio - p->avance;

            encontrados++;

            printf("\nPrestamo %d\n", p->id);
            printf("  Valor del vehiculo: %.2f\n", p->valorVehiculo);
            printf("  Precio:             %.2f\n", p->precio);
            printf("  Avance:             %.2f\n", p->avance);
            printf("  Monto financiado:   %.2f\n", monto);
            printf("  Meses:              %d\n", p->meses);
            printf("  Interes anual:      %.2f %%\n", p->interesAnual);
            printf("  Cuota mensual:      %.2f\n",
                   calcularCuota(monto, p->meses, p->interesAnual));

            mostrarTablaPagos(p);
        }
    }

    if (encontrados == 0) {
        printf("\nEl cliente no tiene prestamos registrados.\n");
    }
}

/* ------------------------------------------------------------------ */
/* Persistencia en datos.json                                         */
/* ------------------------------------------------------------------ */

static void escribirCadenaJson(FILE *archivo, const char *texto) {
    int i;

    for (i = 0; texto[i] != '\0'; i++) {
        unsigned char c = (unsigned char)texto[i];

        if (c == '"' || c == '\\') {
            fprintf(archivo, "\\%c", c);
        } else if (c == '\n') {
            fprintf(archivo, "\\n");
        } else if (c == '\r') {
            fprintf(archivo, "\\r");
        } else if (c == '\t') {
            fprintf(archivo, "\\t");
        } else {
            fputc(c, archivo);
        }
    }
}

static void guardarDatos(void) {
    FILE *archivo;
    int i;

    archivo = fopen("datos.json", "wb");

    if (archivo == NULL) {
        printf("Error: no se pudo abrir datos.json para guardar.\n");
        return;
    }

    fprintf(archivo, "{\n  \"clientes\": [\n");

    for (i = 0; i < numClientes; i++) {
        fprintf(archivo, "    { \"id\": %d, \"nombre\": \"", clientes[i].id);
        escribirCadenaJson(archivo, clientes[i].nombre);
        fprintf(archivo, "\", \"telefono\": \"");
        escribirCadenaJson(archivo, clientes[i].telefono);
        fprintf(archivo, "\" }%s\n", (i < numClientes - 1) ? "," : "");
    }

    fprintf(archivo, "  ],\n  \"prestamos\": [\n");

    for (i = 0; i < numPrestamos; i++) {
        fprintf(archivo,
                "    { \"id\": %d, \"clienteId\": %d, \"valorVehiculo\": %.2f, "
                "\"precio\": %.2f, \"avance\": %.2f, \"meses\": %d, \"interesAnual\": %.2f }%s\n",
                prestamos[i].id,
                prestamos[i].clienteId,
                prestamos[i].valorVehiculo,
                prestamos[i].precio,
                prestamos[i].avance,
                prestamos[i].meses,
                prestamos[i].interesAnual,
                (i < numPrestamos - 1) ? "," : "");
    }

    fprintf(archivo, "  ]\n}\n");

    if (ferror(archivo)) {
        printf("Error: no se pudo escribir toda la informacion en datos.json.\n");
    }

    if (fclose(archivo) != 0) {
        printf("Error: no se pudo cerrar datos.json correctamente.\n");
    }
}

/* ------------------- Lectura del archivo JSON --------------------- */

static char *saltarEspacios(char *p) {
    while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') {
        p++;
    }
    return p;
}

static char *buscarFueraDeCadena(char *p, char objetivo) {
    int dentroCadena = 0;

    while (*p != '\0') {
        if (dentroCadena) {
            if (*p == '\\' && p[1] != '\0') {
                p++;
            } else if (*p == '"') {
                dentroCadena = 0;
            }
        } else {
            if (*p == '"') {
                dentroCadena = 1;
            } else if (*p == objetivo) {
                return p;
            }
        }
        p++;
    }

    return NULL;
}

static char *buscarArreglo(char *buffer, const char *nombre, char **finArreglo) {
    char patron[50];
    char *p;

    snprintf(patron, sizeof(patron), "\"%s\"", nombre);
    p = strstr(buffer, patron);

    if (p == NULL) {
        return NULL;
    }

    p = p + strlen(patron);
    p = saltarEspacios(p);

    if (*p != ':') {
        return NULL;
    }

    p = saltarEspacios(p + 1);

    if (*p != '[') {
        return NULL;
    }

    *finArreglo = buscarFueraDeCadena(p, ']');

    if (*finArreglo == NULL) {
        return NULL;
    }

    return p + 1;
}

static char *buscarCampo(char *inicio, char *fin, const char *campo) {
    char patron[50];
    char *p;

    snprintf(patron, sizeof(patron), "\"%s\"", campo);
    p = strstr(inicio, patron);

    if (p == NULL || p >= fin) {
        return NULL;
    }

    p = p + strlen(patron);
    p = saltarEspacios(p);

    if (*p != ':') {
        return NULL;
    }

    return saltarEspacios(p + 1);
}

static int leerCadenaJson(char **p, char *destino, int tam) {
    char *q = *p;
    int i = 0;

    if (*q != '"') {
        return 0;
    }

    q++;

    while (*q != '\0' && *q != '"') {
        char c = *q;

        if (c == '\\') {
            q++;
            if (*q == '\0') {
                return 0;
            }
            if (*q == 'n') {
                c = '\n';
            } else if (*q == 'r') {
                c = '\r';
            } else if (*q == 't') {
                c = '\t';
            } else {
                c = *q;
            }
        }

        if (i < tam - 1) {
            destino[i] = c;
            i++;
        }
        q++;
    }

    if (*q != '"') {
        return 0;
    }

    destino[i] = '\0';
    *p = q + 1;
    return 1;
}

static int leerNumeroJson(char **p, double *valor) {
    char *fin;
    double numero = strtod(*p, &fin);

    if (fin == *p || !isfinite(numero)) {
        return 0;
    }

    *valor = numero;
    *p = fin;
    return 1;
}

static int cargarClientes(char *inicio, char *fin) {
    char *p = inicio;

    while (1) {
        char *objetoInicio = buscarFueraDeCadena(p, '{');
        char *objetoFin;
        char *campo;
        double numero;
        Cliente c;

        if (objetoInicio == NULL || objetoInicio >= fin) {
            break;
        }

        objetoFin = buscarFueraDeCadena(objetoInicio, '}');

        if (objetoFin == NULL || objetoFin > fin) {
            return 0;
        }

        if (numClientes >= MAX_CLIENTES) {
            return 0;
        }

        campo = buscarCampo(objetoInicio, objetoFin, "id");
        if (campo == NULL || !leerNumeroJson(&campo, &numero) || numero != (int)numero) {
            return 0;
        }
        c.id = (int)numero;

        campo = buscarCampo(objetoInicio, objetoFin, "nombre");
        if (campo == NULL || !leerCadenaJson(&campo, c.nombre, sizeof(c.nombre))) {
            return 0;
        }

        campo = buscarCampo(objetoInicio, objetoFin, "telefono");
        if (campo == NULL || !leerCadenaJson(&campo, c.telefono, sizeof(c.telefono))) {
            return 0;
        }

        if (c.id <= 0 || c.nombre[0] == '\0' || buscarCliente(c.id) != -1) {
            return 0;
        }

        clientes[numClientes] = c;
        numClientes++;
        p = objetoFin + 1;
    }

    return 1;
}

static int cargarPrestamos(char *inicio, char *fin) {
    char *p = inicio;

    while (1) {
        char *objetoInicio = buscarFueraDeCadena(p, '{');
        char *objetoFin;
        char *campo;
        double numero;
        Prestamo prestamo;

        if (objetoInicio == NULL || objetoInicio >= fin) {
            break;
        }

        objetoFin = buscarFueraDeCadena(objetoInicio, '}');

        if (objetoFin == NULL || objetoFin > fin) {
            return 0;
        }

        if (numPrestamos >= MAX_PRESTAMOS) {
            return 0;
        }

        campo = buscarCampo(objetoInicio, objetoFin, "id");
        if (campo == NULL || !leerNumeroJson(&campo, &numero) || numero != (int)numero) {
            return 0;
        }
        prestamo.id = (int)numero;

        campo = buscarCampo(objetoInicio, objetoFin, "clienteId");
        if (campo == NULL || !leerNumeroJson(&campo, &numero) || numero != (int)numero) {
            return 0;
        }
        prestamo.clienteId = (int)numero;

        campo = buscarCampo(objetoInicio, objetoFin, "valorVehiculo");
        if (campo == NULL || !leerNumeroJson(&campo, &prestamo.valorVehiculo)) {
            return 0;
        }

        campo = buscarCampo(objetoInicio, objetoFin, "precio");
        if (campo == NULL || !leerNumeroJson(&campo, &prestamo.precio)) {
            return 0;
        }

        campo = buscarCampo(objetoInicio, objetoFin, "avance");
        if (campo == NULL || !leerNumeroJson(&campo, &prestamo.avance)) {
            return 0;
        }

        campo = buscarCampo(objetoInicio, objetoFin, "meses");
        if (campo == NULL || !leerNumeroJson(&campo, &numero) || numero != (int)numero) {
            return 0;
        }
        prestamo.meses = (int)numero;

        campo = buscarCampo(objetoInicio, objetoFin, "interesAnual");
        if (campo == NULL || !leerNumeroJson(&campo, &prestamo.interesAnual)) {
            return 0;
        }

        if (prestamo.id <= 0 || buscarPrestamo(prestamo.id) != -1) {
            return 0;
        }

        if (prestamo.clienteId <= 0 || buscarCliente(prestamo.clienteId) == -1) {
            return 0;
        }

        if (prestamo.precio <= 0.0 ||
            prestamo.avance < 0.0 ||
            prestamo.avance >= prestamo.precio ||
            prestamo.meses <= 0 ||
            prestamo.interesAnual < 0.0) {
            return 0;
        }

        prestamos[numPrestamos] = prestamo;
        numPrestamos++;
        p = objetoFin + 1;
    }

    return 1;
}

static void reiniciarDatos(void) {
    numClientes = 0;
    numPrestamos = 0;
    siguienteIdCliente = 1;
    siguienteIdPrestamo = 1;
}

static void calcularSiguientesIds(void) {
    int i;

    siguienteIdCliente = 1;
    siguienteIdPrestamo = 1;

    for (i = 0; i < numClientes; i++) {
        if (clientes[i].id >= siguienteIdCliente) {
            siguienteIdCliente = clientes[i].id + 1;
        }
    }

    for (i = 0; i < numPrestamos; i++) {
        if (prestamos[i].id >= siguienteIdPrestamo) {
            siguienteIdPrestamo = prestamos[i].id + 1;
        }
    }
}

static void cargarDatos(void) {
    FILE *archivo;
    long tam;
    size_t leidos;
    char *inicio;
    char *fin;

    reiniciarDatos();

    archivo = fopen("datos.json", "rb");

    if (archivo == NULL) {
        return;
    }

    fseek(archivo, 0, SEEK_END);
    tam = ftell(archivo);
    fseek(archivo, 0, SEEK_SET);

    if (tam <= 0 || tam >= (long)sizeof(bufferJson)) {
        fclose(archivo);
        printf("Aviso: datos.json esta vacio o no tiene un formato valido. Se inicia sin datos.\n");
        return;
    }

    leidos = fread(bufferJson, 1, (size_t)tam, archivo);
    fclose(archivo);

    if (leidos != (size_t)tam) {
        printf("Aviso: no se pudo leer datos.json. Se inicia sin datos.\n");
        return;
    }

    bufferJson[leidos] = '\0';

    inicio = buscarArreglo(bufferJson, "clientes", &fin);
    if (inicio == NULL || !cargarClientes(inicio, fin)) {
        reiniciarDatos();
        printf("Aviso: datos.json no tiene un formato valido. Se inicia sin datos.\n");
        return;
    }

    inicio = buscarArreglo(bufferJson, "prestamos", &fin);
    if (inicio == NULL || !cargarPrestamos(inicio, fin)) {
        reiniciarDatos();
        printf("Aviso: datos.json no tiene un formato valido. Se inicia sin datos.\n");
        return;
    }

    calcularSiguientesIds();
}
