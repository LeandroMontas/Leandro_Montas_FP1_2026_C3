#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ANCHO_MENU 32
#define ANCHO_FORM 54
#define ANCHO_REPORTE 78

typedef struct {
    int id;
    char titulo[100];
    char autor[80];
    int anio;
    int disponible;
} Libro;

typedef struct {
    int id;
    char nombre[100];
    char carrera[80];
} Estudiante;

typedef struct {
    int id;
    char nombre[100];
    char cargo[80];
} Empleado;

typedef struct {
    int id;
    int idLibro;
    int idEstudiante;
    int idEmpleado;
    char fechaPrestamo[11];
    char fechaDevolucion[11];
    char fechaDevuelta[11];
    int activo;
} Prestamo;

typedef struct {
    Libro *libros;
    int numLibros;
    int capLibros;

    Estudiante *estudiantes;
    int numEstudiantes;
    int capEstudiantes;

    Empleado *empleados;
    int numEmpleados;
    int capEmpleados;

    Prestamo *prestamos;
    int numPrestamos;
    int capPrestamos;
} Biblioteca;

/* =========================== Interfaz =========================== */

void limpiarPantalla(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar(void) {
    int c;
    printf("\n  Presione Enter para continuar...");
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void imprimirBorde(int ancho) {
    int i;
    printf("+");
    for (i = 0; i < ancho; i++) {
        printf("-");
    }
    printf("+\n");
}

void imprimirTitulo(int ancho, const char *titulo) {
    int longitud = (int) strlen(titulo);
    int espacios;
    int izquierda;
    int derecha;
    int i;

    if (longitud > ancho) {
        printf("|%.*s|\n", ancho, titulo);
        return;
    }

    espacios = ancho - longitud;
    izquierda = espacios / 2;
    derecha = espacios - izquierda;

    printf("|");
    for (i = 0; i < izquierda; i++) {
        printf(" ");
    }
    printf("%s", titulo);
    for (i = 0; i < derecha; i++) {
        printf(" ");
    }
    printf("|\n");
}

void imprimirLinea(int ancho, const char *texto) {
    printf("| %-*.*s |\n", ancho - 2, ancho - 2, texto);
}

void imprimirOpcion(int ancho, const char *texto) {
    printf("|  %-*.*s  |\n", ancho - 4, ancho - 4, texto);
}

void mostrarMenuPrincipal(void) {
    limpiarPantalla();
    printf("+--------------------------------+\n");
    printf("|     SISTEMA DE BIBLIOTECA      |\n");
    printf("+--------------------------------+\n");
    printf("|  1. Gestionar libros           |\n");
    printf("|  2. Gestionar estudiantes      |\n");
    printf("|  3. Gestionar empleados        |\n");
    printf("|  4. Registrar prestamo         |\n");
    printf("|  5. Registrar devolucion       |\n");
    printf("|  6. Listar prestamos           |\n");
    printf("|  0. Salir                      |\n");
    printf("+--------------------------------+\n");
}

void mostrarMenuGestion(const char *titulo, const char *singular, const char *plural) {
    char linea[100];

    limpiarPantalla();
    imprimirBorde(ANCHO_MENU);
    imprimirTitulo(ANCHO_MENU, titulo);
    imprimirBorde(ANCHO_MENU);

    snprintf(linea, sizeof linea, "1. Agregar %s", singular);
    imprimirOpcion(ANCHO_MENU, linea);
    snprintf(linea, sizeof linea, "2. Listar %s", plural);
    imprimirOpcion(ANCHO_MENU, linea);
    snprintf(linea, sizeof linea, "3. Modificar %s", singular);
    imprimirOpcion(ANCHO_MENU, linea);
    snprintf(linea, sizeof linea, "4. Eliminar %s", singular);
    imprimirOpcion(ANCHO_MENU, linea);
    imprimirOpcion(ANCHO_MENU, "0. Volver");

    imprimirBorde(ANCHO_MENU);
}

void mostrarFormulario(const char *titulo, const char *campos[], int total) {
    int i;

    limpiarPantalla();
    imprimirBorde(ANCHO_FORM);
    imprimirTitulo(ANCHO_FORM, titulo);
    imprimirBorde(ANCHO_FORM);
    for (i = 0; i < total; i++) {
        imprimirLinea(ANCHO_FORM, campos[i]);
    }
    imprimirBorde(ANCHO_FORM);
    printf("\n");
}

void mostrarTituloPantalla(const char *titulo) {
    limpiarPantalla();
    imprimirBorde(ANCHO_FORM);
    imprimirTitulo(ANCHO_FORM, titulo);
    imprimirBorde(ANCHO_FORM);
    printf("\n");
}

/* =========================== Entrada de datos =========================== */

void leerLinea(char *destino, int tam) {
    int c;
    size_t longitud;

    if (fgets(destino, tam, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }

    longitud = strlen(destino);
    if (longitud > 0 && destino[longitud - 1] == '\n') {
        destino[longitud - 1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
}

int leerEntero(const char *mensaje) {
    char linea[100];
    char *fin;
    long valor;

    while (1) {
        printf("%s", mensaje);
        leerLinea(linea, sizeof linea);

        if (linea[0] == '\0') {
            printf("  Error: ingrese un numero.\n");
            continue;
        }

        valor = strtol(linea, &fin, 10);
        while (*fin == ' ' || *fin == '\t') {
            fin++;
        }

        if (fin != linea && *fin == '\0' && valor >= 0 && valor <= 1000000) {
            return (int) valor;
        }
        printf("  Error: ingrese un numero valido.\n");
    }
}

int leerId(const char *mensaje) {
    int id;

    do {
        id = leerEntero(mensaje);
        if (id <= 0) {
            printf("  Error: el ID debe ser mayor que cero.\n");
        }
    } while (id <= 0);

    return id;
}

int leerAnio(const char *mensaje) {
    int anio;

    do {
        anio = leerEntero(mensaje);
        if (anio < 1000 || anio > 2200) {
            printf("  Error: el anio debe estar entre 1000 y 2200.\n");
        }
    } while (anio < 1000 || anio > 2200);

    return anio;
}

void leerTexto(const char *mensaje, char *destino, int tam) {
    char linea[220];
    int i;
    int valido;

    while (1) {
        printf("%s", mensaje);
        leerLinea(linea, sizeof linea);

        if (linea[0] == '\0') {
            printf("  Error: el campo no puede estar vacio.\n");
            continue;
        }

        if ((int) strlen(linea) >= tam) {
            printf("  Error: el texto es demasiado largo (maximo %d caracteres).\n", tam - 1);
            continue;
        }

        valido = 1;
        for (i = 0; linea[i] != '\0'; i++) {
            if ((unsigned char) linea[i] < 32 || linea[i] == '"' || linea[i] == '\\') {
                valido = 0;
            }
        }
        if (!valido) {
            printf("  Error: no use comillas, barras invertidas ni caracteres de control.\n");
            continue;
        }

        strcpy(destino, linea);
        return;
    }
}

int esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

int esFechaValida(const char *fecha) {
    int anio;
    int mes;
    int dia;
    int diasMes;
    int i;
    static const int diasPorMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if ((int) strlen(fecha) != 10) {
        return 0;
    }
    if (fecha[4] != '-' || fecha[7] != '-') {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && !isdigit((unsigned char) fecha[i])) {
            return 0;
        }
    }

    if (sscanf(fecha, "%d-%d-%d", &anio, &mes, &dia) != 3) {
        return 0;
    }
    if (anio < 1900 || anio > 2200 || mes < 1 || mes > 12 || dia < 1) {
        return 0;
    }

    diasMes = diasPorMes[mes - 1];
    if (mes == 2 && esBisiesto(anio)) {
        diasMes = 29;
    }

    return dia <= diasMes;
}

void leerFecha(const char *mensaje, char *destino) {
    char linea[50];

    while (1) {
        printf("%s (AAAA-MM-DD): ", mensaje);
        leerLinea(linea, sizeof linea);

        if (esFechaValida(linea)) {
            strcpy(destino, linea);
            return;
        }
        printf("  Error: fecha invalida. Use el formato AAAA-MM-DD.\n");
    }
}

/* =========================== Memoria dinamica =========================== */

int agregarLibro(Biblioteca *b, Libro libro) {
    if (b->numLibros == b->capLibros) {
        Libro *nuevos;
        int nuevaCapacidad;

        if (b->capLibros == 0) {
            nuevaCapacidad = 4;
            nuevos = (Libro *) malloc(nuevaCapacidad * sizeof(Libro));
        } else {
            nuevaCapacidad = b->capLibros * 2;
            nuevos = (Libro *) realloc(b->libros, nuevaCapacidad * sizeof(Libro));
        }

        if (nuevos == NULL) {
            return 0;
        }
        b->libros = nuevos;
        b->capLibros = nuevaCapacidad;
    }

    b->libros[b->numLibros] = libro;
    b->numLibros++;
    return 1;
}

int agregarEstudiante(Biblioteca *b, Estudiante estudiante) {
    if (b->numEstudiantes == b->capEstudiantes) {
        Estudiante *nuevos;
        int nuevaCapacidad;

        if (b->capEstudiantes == 0) {
            nuevaCapacidad = 4;
            nuevos = (Estudiante *) malloc(nuevaCapacidad * sizeof(Estudiante));
        } else {
            nuevaCapacidad = b->capEstudiantes * 2;
            nuevos = (Estudiante *) realloc(b->estudiantes, nuevaCapacidad * sizeof(Estudiante));
        }

        if (nuevos == NULL) {
            return 0;
        }
        b->estudiantes = nuevos;
        b->capEstudiantes = nuevaCapacidad;
    }

    b->estudiantes[b->numEstudiantes] = estudiante;
    b->numEstudiantes++;
    return 1;
}

int agregarEmpleado(Biblioteca *b, Empleado empleado) {
    if (b->numEmpleados == b->capEmpleados) {
        Empleado *nuevos;
        int nuevaCapacidad;

        if (b->capEmpleados == 0) {
            nuevaCapacidad = 4;
            nuevos = (Empleado *) malloc(nuevaCapacidad * sizeof(Empleado));
        } else {
            nuevaCapacidad = b->capEmpleados * 2;
            nuevos = (Empleado *) realloc(b->empleados, nuevaCapacidad * sizeof(Empleado));
        }

        if (nuevos == NULL) {
            return 0;
        }
        b->empleados = nuevos;
        b->capEmpleados = nuevaCapacidad;
    }

    b->empleados[b->numEmpleados] = empleado;
    b->numEmpleados++;
    return 1;
}

int agregarPrestamo(Biblioteca *b, Prestamo prestamo) {
    if (b->numPrestamos == b->capPrestamos) {
        Prestamo *nuevos;
        int nuevaCapacidad;

        if (b->capPrestamos == 0) {
            nuevaCapacidad = 4;
            nuevos = (Prestamo *) malloc(nuevaCapacidad * sizeof(Prestamo));
        } else {
            nuevaCapacidad = b->capPrestamos * 2;
            nuevos = (Prestamo *) realloc(b->prestamos, nuevaCapacidad * sizeof(Prestamo));
        }

        if (nuevos == NULL) {
            return 0;
        }
        b->prestamos = nuevos;
        b->capPrestamos = nuevaCapacidad;
    }

    b->prestamos[b->numPrestamos] = prestamo;
    b->numPrestamos++;
    return 1;
}

Libro *buscarLibro(Biblioteca *b, int id) {
    int i;
    for (i = 0; i < b->numLibros; i++) {
        if (b->libros[i].id == id) {
            return &b->libros[i];
        }
    }
    return NULL;
}

Estudiante *buscarEstudiante(Biblioteca *b, int id) {
    int i;
    for (i = 0; i < b->numEstudiantes; i++) {
        if (b->estudiantes[i].id == id) {
            return &b->estudiantes[i];
        }
    }
    return NULL;
}

Empleado *buscarEmpleado(Biblioteca *b, int id) {
    int i;
    for (i = 0; i < b->numEmpleados; i++) {
        if (b->empleados[i].id == id) {
            return &b->empleados[i];
        }
    }
    return NULL;
}

Prestamo *buscarPrestamo(Biblioteca *b, int id) {
    int i;
    for (i = 0; i < b->numPrestamos; i++) {
        if (b->prestamos[i].id == id) {
            return &b->prestamos[i];
        }
    }
    return NULL;
}

int indiceLibro(Biblioteca *b, int id) {
    int i;
    for (i = 0; i < b->numLibros; i++) {
        if (b->libros[i].id == id) {
            return i;
        }
    }
    return -1;
}

int indiceEstudiante(Biblioteca *b, int id) {
    int i;
    for (i = 0; i < b->numEstudiantes; i++) {
        if (b->estudiantes[i].id == id) {
            return i;
        }
    }
    return -1;
}

int indiceEmpleado(Biblioteca *b, int id) {
    int i;
    for (i = 0; i < b->numEmpleados; i++) {
        if (b->empleados[i].id == id) {
            return i;
        }
    }
    return -1;
}

void eliminarLibro(Biblioteca *b, int indice) {
    int i;
    for (i = indice; i < b->numLibros - 1; i++) {
        b->libros[i] = b->libros[i + 1];
    }
    b->numLibros--;
}

void eliminarEstudiante(Biblioteca *b, int indice) {
    int i;
    for (i = indice; i < b->numEstudiantes - 1; i++) {
        b->estudiantes[i] = b->estudiantes[i + 1];
    }
    b->numEstudiantes--;
}

void eliminarEmpleado(Biblioteca *b, int indice) {
    int i;
    for (i = indice; i < b->numEmpleados - 1; i++) {
        b->empleados[i] = b->empleados[i + 1];
    }
    b->numEmpleados--;
}

int libroTienePrestamoActivo(Biblioteca *b, int idLibro) {
    int i;
    for (i = 0; i < b->numPrestamos; i++) {
        if (b->prestamos[i].idLibro == idLibro && b->prestamos[i].activo) {
            return 1;
        }
    }
    return 0;
}

int estudianteTienePrestamoActivo(Biblioteca *b, int idEstudiante) {
    int i;
    for (i = 0; i < b->numPrestamos; i++) {
        if (b->prestamos[i].idEstudiante == idEstudiante && b->prestamos[i].activo) {
            return 1;
        }
    }
    return 0;
}

int empleadoTienePrestamoActivo(Biblioteca *b, int idEmpleado) {
    int i;
    for (i = 0; i < b->numPrestamos; i++) {
        if (b->prestamos[i].idEmpleado == idEmpleado && b->prestamos[i].activo) {
            return 1;
        }
    }
    return 0;
}

int nuevoIdPrestamo(Biblioteca *b) {
    int i;
    int maximo = 0;
    for (i = 0; i < b->numPrestamos; i++) {
        if (b->prestamos[i].id > maximo) {
            maximo = b->prestamos[i].id;
        }
    }
    return maximo + 1;
}

void liberarBiblioteca(Biblioteca *b) {
    free(b->libros);
    free(b->estudiantes);
    free(b->empleados);
    free(b->prestamos);
    b->libros = NULL;
    b->estudiantes = NULL;
    b->empleados = NULL;
    b->prestamos = NULL;
}

/* =========================== Persistencia JSON =========================== */

int guardarDatos(Biblioteca *b) {
    FILE *archivo;
    int i;

    archivo = fopen("datos.json", "w");
    if (archivo == NULL) {
        printf("\n  Error: no se pudo abrir datos.json para guardar.\n");
        return 0;
    }

    fprintf(archivo, "{\n");
    fprintf(archivo, "  \"libros\": [\n");
    for (i = 0; i < b->numLibros; i++) {
        fprintf(archivo,
                "    {\"id\": %d, \"titulo\": \"%s\", \"autor\": \"%s\", \"anio\": %d, \"disponible\": %d}%s\n",
                b->libros[i].id, b->libros[i].titulo, b->libros[i].autor,
                b->libros[i].anio, b->libros[i].disponible,
                (i < b->numLibros - 1) ? "," : "");
    }
    fprintf(archivo, "  ],\n");

    fprintf(archivo, "  \"estudiantes\": [\n");
    for (i = 0; i < b->numEstudiantes; i++) {
        fprintf(archivo,
                "    {\"id\": %d, \"nombre\": \"%s\", \"carrera\": \"%s\"}%s\n",
                b->estudiantes[i].id, b->estudiantes[i].nombre, b->estudiantes[i].carrera,
                (i < b->numEstudiantes - 1) ? "," : "");
    }
    fprintf(archivo, "  ],\n");

    fprintf(archivo, "  \"empleados\": [\n");
    for (i = 0; i < b->numEmpleados; i++) {
        fprintf(archivo,
                "    {\"id\": %d, \"nombre\": \"%s\", \"cargo\": \"%s\"}%s\n",
                b->empleados[i].id, b->empleados[i].nombre, b->empleados[i].cargo,
                (i < b->numEmpleados - 1) ? "," : "");
    }
    fprintf(archivo, "  ],\n");

    fprintf(archivo, "  \"prestamos\": [\n");
    for (i = 0; i < b->numPrestamos; i++) {
        fprintf(archivo,
                "    {\"id\": %d, \"idLibro\": %d, \"idEstudiante\": %d, \"idEmpleado\": %d, "
                "\"fechaPrestamo\": \"%s\", \"fechaDevolucion\": \"%s\", "
                "\"fechaDevuelta\": \"%s\", \"activo\": %d}%s\n",
                b->prestamos[i].id, b->prestamos[i].idLibro,
                b->prestamos[i].idEstudiante, b->prestamos[i].idEmpleado,
                b->prestamos[i].fechaPrestamo, b->prestamos[i].fechaDevolucion,
                b->prestamos[i].fechaDevuelta, b->prestamos[i].activo,
                (i < b->numPrestamos - 1) ? "," : "");
    }
    fprintf(archivo, "  ]\n");
    fprintf(archivo, "}\n");

    fclose(archivo);
    return 1;
}

int leerEnteroJson(const char *linea, const char *clave, int *valor) {
    char patron[80];
    const char *posicion;

    snprintf(patron, sizeof patron, "\"%s\"", clave);
    posicion = strstr(linea, patron);
    if (posicion == NULL) {
        return 0;
    }

    posicion = strchr(posicion + strlen(patron), ':');
    if (posicion == NULL) {
        return 0;
    }

    *valor = atoi(posicion + 1);
    return 1;
}

int leerCadenaJson(const char *linea, const char *clave, char *destino, int tam) {
    char patron[80];
    const char *posicion;
    const char *inicio;
    const char *fin;
    int longitud;

    snprintf(patron, sizeof patron, "\"%s\"", clave);
    posicion = strstr(linea, patron);
    if (posicion == NULL) {
        return 0;
    }

    posicion = strchr(posicion + strlen(patron), ':');
    if (posicion == NULL) {
        return 0;
    }
    posicion++;

    while (*posicion == ' ' || *posicion == '\t') {
        posicion++;
    }
    if (*posicion != '"') {
        return 0;
    }

    inicio = posicion + 1;
    fin = strchr(inicio, '"');
    if (fin == NULL) {
        return 0;
    }

    longitud = (int) (fin - inicio);
    if (longitud >= tam) {
        longitud = tam - 1;
    }
    strncpy(destino, inicio, longitud);
    destino[longitud] = '\0';
    return 1;
}

void cargarDatos(Biblioteca *b) {
    FILE *archivo;
    char linea[2048];
    int seccion = 0;

    archivo = fopen("datos.json", "r");
    if (archivo == NULL) {
        return;
    }

    while (fgets(linea, sizeof linea, archivo) != NULL) {
        if (strstr(linea, "\"libros\":") != NULL) {
            seccion = 1;
            continue;
        }
        if (strstr(linea, "\"estudiantes\":") != NULL) {
            seccion = 2;
            continue;
        }
        if (strstr(linea, "\"empleados\":") != NULL) {
            seccion = 3;
            continue;
        }
        if (strstr(linea, "\"prestamos\":") != NULL) {
            seccion = 4;
            continue;
        }
        if (strchr(linea, '{') == NULL) {
            continue;
        }

        if (seccion == 1) {
            Libro libro;
            libro.id = 0;
            libro.titulo[0] = '\0';
            libro.autor[0] = '\0';
            libro.anio = 0;
            libro.disponible = 1;

            if (leerEnteroJson(linea, "id", &libro.id) &&
                leerCadenaJson(linea, "titulo", libro.titulo, sizeof libro.titulo) &&
                leerCadenaJson(linea, "autor", libro.autor, sizeof libro.autor)) {
                leerEnteroJson(linea, "anio", &libro.anio);
                leerEnteroJson(linea, "disponible", &libro.disponible);
                if (libro.id > 0 && buscarLibro(b, libro.id) == NULL) {
                    agregarLibro(b, libro);
                }
            }
        } else if (seccion == 2) {
            Estudiante estudiante;
            estudiante.id = 0;
            estudiante.nombre[0] = '\0';
            estudiante.carrera[0] = '\0';

            if (leerEnteroJson(linea, "id", &estudiante.id) &&
                leerCadenaJson(linea, "nombre", estudiante.nombre, sizeof estudiante.nombre) &&
                leerCadenaJson(linea, "carrera", estudiante.carrera, sizeof estudiante.carrera)) {
                if (estudiante.id > 0 && buscarEstudiante(b, estudiante.id) == NULL) {
                    agregarEstudiante(b, estudiante);
                }
            }
        } else if (seccion == 3) {
            Empleado empleado;
            empleado.id = 0;
            empleado.nombre[0] = '\0';
            empleado.cargo[0] = '\0';

            if (leerEnteroJson(linea, "id", &empleado.id) &&
                leerCadenaJson(linea, "nombre", empleado.nombre, sizeof empleado.nombre) &&
                leerCadenaJson(linea, "cargo", empleado.cargo, sizeof empleado.cargo)) {
                if (empleado.id > 0 && buscarEmpleado(b, empleado.id) == NULL) {
                    agregarEmpleado(b, empleado);
                }
            }
        } else if (seccion == 4) {
            Prestamo prestamo;
            prestamo.id = 0;
            prestamo.idLibro = 0;
            prestamo.idEstudiante = 0;
            prestamo.idEmpleado = 0;
            prestamo.fechaPrestamo[0] = '\0';
            prestamo.fechaDevolucion[0] = '\0';
            prestamo.fechaDevuelta[0] = '\0';
            prestamo.activo = 0;

            if (leerEnteroJson(linea, "id", &prestamo.id) &&
                leerEnteroJson(linea, "idLibro", &prestamo.idLibro) &&
                leerEnteroJson(linea, "idEstudiante", &prestamo.idEstudiante) &&
                leerEnteroJson(linea, "idEmpleado", &prestamo.idEmpleado) &&
                leerCadenaJson(linea, "fechaPrestamo", prestamo.fechaPrestamo, sizeof prestamo.fechaPrestamo) &&
                leerCadenaJson(linea, "fechaDevolucion", prestamo.fechaDevolucion, sizeof prestamo.fechaDevolucion)) {
                leerCadenaJson(linea, "fechaDevuelta", prestamo.fechaDevuelta, sizeof prestamo.fechaDevuelta);
                leerEnteroJson(linea, "activo", &prestamo.activo);

                if (prestamo.id > 0 && prestamo.idLibro > 0 && prestamo.idEstudiante > 0 &&
                    prestamo.idEmpleado > 0 && esFechaValida(prestamo.fechaPrestamo) &&
                    esFechaValida(prestamo.fechaDevolucion) &&
                    buscarPrestamo(b, prestamo.id) == NULL) {
                    agregarPrestamo(b, prestamo);
                }
            }
        }
    }

    fclose(archivo);

    for (int i = 0; i < b->numPrestamos; i++) {
        if (b->prestamos[i].activo) {
            Libro *libro = buscarLibro(b, b->prestamos[i].idLibro);
            if (libro != NULL) {
                libro->disponible = 0;
            }
        }
    }
}

/* =========================== Gestion de libros =========================== */

void interfazAgregarLibro(Biblioteca *b) {
    Libro libro;
    const char *campos[] = {
        "ID: numero entero positivo",
        "Titulo: texto obligatorio",
        "Autor: texto obligatorio",
        "Anio de publicacion: 1000 a 2200"
    };

    mostrarFormulario("AGREGAR LIBRO", campos, 4);

    libro.id = leerId("  ID: ");
    if (buscarLibro(b, libro.id) != NULL) {
        printf("\n  Error: ya existe un libro con ese ID.\n");
        pausar();
        return;
    }

    leerTexto("  Titulo: ", libro.titulo, sizeof libro.titulo);
    leerTexto("  Autor: ", libro.autor, sizeof libro.autor);
    libro.anio = leerAnio("  Anio de publicacion: ");
    libro.disponible = 1;

    if (!agregarLibro(b, libro)) {
        printf("\n  Error: no hay memoria disponible para agregar el libro.\n");
        pausar();
        return;
    }

    guardarDatos(b);
    printf("\n  Libro agregado correctamente.\n");
    pausar();
}

void interfazListarLibros(Biblioteca *b) {
    char fila[220];
    int i;

    limpiarPantalla();
    imprimirBorde(ANCHO_REPORTE);
    imprimirTitulo(ANCHO_REPORTE, "LISTA DE LIBROS");
    imprimirBorde(ANCHO_REPORTE);

    if (b->numLibros == 0) {
        imprimirLinea(ANCHO_REPORTE, "No existen libros registrados.");
    } else {
        snprintf(fila, sizeof fila, "%-4s %-26s %-28s %-4s %-10s",
                 "ID", "TITULO", "AUTOR", "ANIO", "ESTADO");
        imprimirLinea(ANCHO_REPORTE, fila);
        imprimirBorde(ANCHO_REPORTE);

        for (i = 0; i < b->numLibros; i++) {
            snprintf(fila, sizeof fila, "%-4d %-26.26s %-28.28s %-4d %-10s",
                     b->libros[i].id, b->libros[i].titulo, b->libros[i].autor,
                     b->libros[i].anio,
                     b->libros[i].disponible ? "Disponible" : "Prestado");
            imprimirLinea(ANCHO_REPORTE, fila);
        }
    }

    imprimirBorde(ANCHO_REPORTE);
    pausar();
}

void interfazModificarLibro(Biblioteca *b) {
    int id;
    Libro *libro;
    char titulo[100];
    char autor[80];
    int anio;

    mostrarTituloPantalla("MODIFICAR LIBRO");
    id = leerId("  ID del libro a modificar: ");
    libro = buscarLibro(b, id);

    if (libro == NULL) {
        printf("\n  Error: no existe un libro con ese ID.\n");
        pausar();
        return;
    }

    printf("\n  Datos actuales: %s | %s | %d | %s\n",
           libro->titulo, libro->autor, libro->anio,
           libro->disponible ? "Disponible" : "Prestado");

    leerTexto("  Nuevo titulo: ", titulo, sizeof titulo);
    leerTexto("  Nuevo autor: ", autor, sizeof autor);
    anio = leerAnio("  Nuevo anio de publicacion: ");

    strcpy(libro->titulo, titulo);
    strcpy(libro->autor, autor);
    libro->anio = anio;

    guardarDatos(b);
    printf("\n  Libro modificado correctamente.\n");
    pausar();
}

void interfazEliminarLibro(Biblioteca *b) {
    int id;
    int indice;
    Libro *libro;
    char respuesta[10];

    mostrarTituloPantalla("ELIMINAR LIBRO");
    id = leerId("  ID del libro a eliminar: ");
    libro = buscarLibro(b, id);

    if (libro == NULL) {
        printf("\n  Error: no existe un libro con ese ID.\n");
        pausar();
        return;
    }
    if (libroTienePrestamoActivo(b, id)) {
        printf("\n  Error: el libro tiene un prestamo activo. Registre la devolucion primero.\n");
        pausar();
        return;
    }

    printf("\n  Libro: %s\n", libro->titulo);
    printf("  Confirma la eliminacion? (s/n): ");
    leerLinea(respuesta, sizeof respuesta);

    if (respuesta[0] == 's' || respuesta[0] == 'S') {
        indice = indiceLibro(b, id);
        eliminarLibro(b, indice);
        guardarDatos(b);
        printf("\n  Libro eliminado correctamente.\n");
    } else {
        printf("\n  Operacion cancelada.\n");
    }
    pausar();
}

void gestionarLibros(Biblioteca *b) {
    int opcion;

    do {
        mostrarMenuGestion("GESTION DE LIBROS", "libro", "libros");
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1:
                interfazAgregarLibro(b);
                break;
            case 2:
                interfazListarLibros(b);
                break;
            case 3:
                interfazModificarLibro(b);
                break;
            case 4:
                interfazEliminarLibro(b);
                break;
            case 0:
                break;
            default:
                printf("\n  Opcion invalida. Intente de nuevo.\n");
                pausar();
                break;
        }
    } while (opcion != 0);
}

/* =========================== Gestion de estudiantes =========================== */

void interfazAgregarEstudiante(Biblioteca *b) {
    Estudiante estudiante;
    const char *campos[] = {
        "ID: numero entero positivo",
        "Nombre: texto obligatorio",
        "Carrera: texto obligatorio"
    };

    mostrarFormulario("AGREGAR ESTUDIANTE", campos, 3);

    estudiante.id = leerId("  ID: ");
    if (buscarEstudiante(b, estudiante.id) != NULL) {
        printf("\n  Error: ya existe un estudiante con ese ID.\n");
        pausar();
        return;
    }

    leerTexto("  Nombre: ", estudiante.nombre, sizeof estudiante.nombre);
    leerTexto("  Carrera: ", estudiante.carrera, sizeof estudiante.carrera);

    if (!agregarEstudiante(b, estudiante)) {
        printf("\n  Error: no hay memoria disponible para agregar el estudiante.\n");
        pausar();
        return;
    }

    guardarDatos(b);
    printf("\n  Estudiante agregado correctamente.\n");
    pausar();
}

void interfazListarEstudiantes(Biblioteca *b) {
    char fila[220];
    int i;

    limpiarPantalla();
    imprimirBorde(ANCHO_REPORTE);
    imprimirTitulo(ANCHO_REPORTE, "LISTA DE ESTUDIANTES");
    imprimirBorde(ANCHO_REPORTE);

    if (b->numEstudiantes == 0) {
        imprimirLinea(ANCHO_REPORTE, "No existen estudiantes registrados.");
    } else {
        snprintf(fila, sizeof fila, "%-4s %-30s %-30s", "ID", "NOMBRE", "CARRERA");
        imprimirLinea(ANCHO_REPORTE, fila);
        imprimirBorde(ANCHO_REPORTE);

        for (i = 0; i < b->numEstudiantes; i++) {
            snprintf(fila, sizeof fila, "%-4d %-30.30s %-30.30s",
                     b->estudiantes[i].id, b->estudiantes[i].nombre,
                     b->estudiantes[i].carrera);
            imprimirLinea(ANCHO_REPORTE, fila);
        }
    }

    imprimirBorde(ANCHO_REPORTE);
    pausar();
}

void interfazModificarEstudiante(Biblioteca *b) {
    int id;
    Estudiante *estudiante;
    char nombre[100];
    char carrera[80];

    mostrarTituloPantalla("MODIFICAR ESTUDIANTE");
    id = leerId("  ID del estudiante a modificar: ");
    estudiante = buscarEstudiante(b, id);

    if (estudiante == NULL) {
        printf("\n  Error: no existe un estudiante con ese ID.\n");
        pausar();
        return;
    }

    printf("\n  Datos actuales: %s | %s\n", estudiante->nombre, estudiante->carrera);

    leerTexto("  Nuevo nombre: ", nombre, sizeof nombre);
    leerTexto("  Nueva carrera: ", carrera, sizeof carrera);

    strcpy(estudiante->nombre, nombre);
    strcpy(estudiante->carrera, carrera);

    guardarDatos(b);
    printf("\n  Estudiante modificado correctamente.\n");
    pausar();
}

void interfazEliminarEstudiante(Biblioteca *b) {
    int id;
    int indice;
    Estudiante *estudiante;
    char respuesta[10];

    mostrarTituloPantalla("ELIMINAR ESTUDIANTE");
    id = leerId("  ID del estudiante a eliminar: ");
    estudiante = buscarEstudiante(b, id);

    if (estudiante == NULL) {
        printf("\n  Error: no existe un estudiante con ese ID.\n");
        pausar();
        return;
    }
    if (estudianteTienePrestamoActivo(b, id)) {
        printf("\n  Error: el estudiante tiene un prestamo activo. Registre la devolucion primero.\n");
        pausar();
        return;
    }

    printf("\n  Estudiante: %s\n", estudiante->nombre);
    printf("  Confirma la eliminacion? (s/n): ");
    leerLinea(respuesta, sizeof respuesta);

    if (respuesta[0] == 's' || respuesta[0] == 'S') {
        indice = indiceEstudiante(b, id);
        eliminarEstudiante(b, indice);
        guardarDatos(b);
        printf("\n  Estudiante eliminado correctamente.\n");
    } else {
        printf("\n  Operacion cancelada.\n");
    }
    pausar();
}

void gestionarEstudiantes(Biblioteca *b) {
    int opcion;

    do {
        mostrarMenuGestion("GESTION DE ESTUDIANTES", "estudiante", "estudiantes");
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1:
                interfazAgregarEstudiante(b);
                break;
            case 2:
                interfazListarEstudiantes(b);
                break;
            case 3:
                interfazModificarEstudiante(b);
                break;
            case 4:
                interfazEliminarEstudiante(b);
                break;
            case 0:
                break;
            default:
                printf("\n  Opcion invalida. Intente de nuevo.\n");
                pausar();
                break;
        }
    } while (opcion != 0);
}

/* =========================== Gestion de empleados =========================== */

void interfazAgregarEmpleado(Biblioteca *b) {
    Empleado empleado;
    const char *campos[] = {
        "ID: numero entero positivo",
        "Nombre: texto obligatorio",
        "Cargo: texto obligatorio"
    };

    mostrarFormulario("AGREGAR EMPLEADO", campos, 3);

    empleado.id = leerId("  ID: ");
    if (buscarEmpleado(b, empleado.id) != NULL) {
        printf("\n  Error: ya existe un empleado con ese ID.\n");
        pausar();
        return;
    }

    leerTexto("  Nombre: ", empleado.nombre, sizeof empleado.nombre);
    leerTexto("  Cargo: ", empleado.cargo, sizeof empleado.cargo);

    if (!agregarEmpleado(b, empleado)) {
        printf("\n  Error: no hay memoria disponible para agregar el empleado.\n");
        pausar();
        return;
    }

    guardarDatos(b);
    printf("\n  Empleado agregado correctamente.\n");
    pausar();
}

void interfazListarEmpleados(Biblioteca *b) {
    char fila[220];
    int i;

    limpiarPantalla();
    imprimirBorde(ANCHO_REPORTE);
    imprimirTitulo(ANCHO_REPORTE, "LISTA DE EMPLEADOS");
    imprimirBorde(ANCHO_REPORTE);

    if (b->numEmpleados == 0) {
        imprimirLinea(ANCHO_REPORTE, "No existen empleados registrados.");
    } else {
        snprintf(fila, sizeof fila, "%-4s %-30s %-30s", "ID", "NOMBRE", "CARGO");
        imprimirLinea(ANCHO_REPORTE, fila);
        imprimirBorde(ANCHO_REPORTE);

        for (i = 0; i < b->numEmpleados; i++) {
            snprintf(fila, sizeof fila, "%-4d %-30.30s %-30.30s",
                     b->empleados[i].id, b->empleados[i].nombre,
                     b->empleados[i].cargo);
            imprimirLinea(ANCHO_REPORTE, fila);
        }
    }

    imprimirBorde(ANCHO_REPORTE);
    pausar();
}

void interfazModificarEmpleado(Biblioteca *b) {
    int id;
    Empleado *empleado;
    char nombre[100];
    char cargo[80];

    mostrarTituloPantalla("MODIFICAR EMPLEADO");
    id = leerId("  ID del empleado a modificar: ");
    empleado = buscarEmpleado(b, id);

    if (empleado == NULL) {
        printf("\n  Error: no existe un empleado con ese ID.\n");
        pausar();
        return;
    }

    printf("\n  Datos actuales: %s | %s\n", empleado->nombre, empleado->cargo);

    leerTexto("  Nuevo nombre: ", nombre, sizeof nombre);
    leerTexto("  Nuevo cargo: ", cargo, sizeof cargo);

    strcpy(empleado->nombre, nombre);
    strcpy(empleado->cargo, cargo);

    guardarDatos(b);
    printf("\n  Empleado modificado correctamente.\n");
    pausar();
}

void interfazEliminarEmpleado(Biblioteca *b) {
    int id;
    int indice;
    Empleado *empleado;
    char respuesta[10];

    mostrarTituloPantalla("ELIMINAR EMPLEADO");
    id = leerId("  ID del empleado a eliminar: ");
    empleado = buscarEmpleado(b, id);

    if (empleado == NULL) {
        printf("\n  Error: no existe un empleado con ese ID.\n");
        pausar();
        return;
    }
    if (empleadoTienePrestamoActivo(b, id)) {
        printf("\n  Error: el empleado tiene un prestamo activo. Registre la devolucion primero.\n");
        pausar();
        return;
    }

    printf("\n  Empleado: %s\n", empleado->nombre);
    printf("  Confirma la eliminacion? (s/n): ");
    leerLinea(respuesta, sizeof respuesta);

    if (respuesta[0] == 's' || respuesta[0] == 'S') {
        indice = indiceEmpleado(b, id);
        eliminarEmpleado(b, indice);
        guardarDatos(b);
        printf("\n  Empleado eliminado correctamente.\n");
    } else {
        printf("\n  Operacion cancelada.\n");
    }
    pausar();
}

void gestionarEmpleados(Biblioteca *b) {
    int opcion;

    do {
        mostrarMenuGestion("GESTION DE EMPLEADOS", "empleado", "empleados");
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1:
                interfazAgregarEmpleado(b);
                break;
            case 2:
                interfazListarEmpleados(b);
                break;
            case 3:
                interfazModificarEmpleado(b);
                break;
            case 4:
                interfazEliminarEmpleado(b);
                break;
            case 0:
                break;
            default:
                printf("\n  Opcion invalida. Intente de nuevo.\n");
                pausar();
                break;
        }
    } while (opcion != 0);
}

/* =========================== Prestamos =========================== */

void interfazRegistrarPrestamo(Biblioteca *b) {
    Prestamo prestamo;
    Libro *libro;
    Estudiante *estudiante;
    Empleado *empleado;
    const char *campos[] = {
        "ID del libro",
        "ID del estudiante",
        "ID del empleado",
        "Fecha de prestamo (AAAA-MM-DD)",
        "Fecha prevista de devolucion (AAAA-MM-DD)"
    };

    mostrarFormulario("REGISTRAR PRESTAMO", campos, 5);

    prestamo.idLibro = leerId("  ID del libro: ");
    libro = buscarLibro(b, prestamo.idLibro);
    if (libro == NULL) {
        printf("\n  Error: no existe un libro con ese ID.\n");
        pausar();
        return;
    }
    if (!libro->disponible) {
        printf("\n  Error: el libro no esta disponible.\n");
        pausar();
        return;
    }

    prestamo.idEstudiante = leerId("  ID del estudiante: ");
    estudiante = buscarEstudiante(b, prestamo.idEstudiante);
    if (estudiante == NULL) {
        printf("\n  Error: no existe un estudiante con ese ID.\n");
        pausar();
        return;
    }

    prestamo.idEmpleado = leerId("  ID del empleado: ");
    empleado = buscarEmpleado(b, prestamo.idEmpleado);
    if (empleado == NULL) {
        printf("\n  Error: no existe un empleado con ese ID.\n");
        pausar();
        return;
    }

    do {
        leerFecha("  Fecha de prestamo", prestamo.fechaPrestamo);
        leerFecha("  Fecha prevista de devolucion", prestamo.fechaDevolucion);
        if (strcmp(prestamo.fechaDevolucion, prestamo.fechaPrestamo) < 0) {
            printf("\n  Error: la devolucion prevista no puede ser anterior al prestamo.\n");
        }
    } while (strcmp(prestamo.fechaDevolucion, prestamo.fechaPrestamo) < 0);

    prestamo.id = nuevoIdPrestamo(b);
    prestamo.fechaDevuelta[0] = '\0';
    prestamo.activo = 1;

    if (!agregarPrestamo(b, prestamo)) {
        printf("\n  Error: no hay memoria disponible para registrar el prestamo.\n");
        pausar();
        return;
    }

    libro->disponible = 0;
    guardarDatos(b);

    printf("\n  Prestamo registrado correctamente con ID %d.\n", prestamo.id);
    printf("  Libro: %s\n", libro->titulo);
    printf("  Estudiante: %s\n", estudiante->nombre);
    printf("  Empleado: %s\n", empleado->nombre);
    printf("  Fecha de prestamo: %s\n", prestamo.fechaPrestamo);
    printf("  Devolucion prevista: %s\n", prestamo.fechaDevolucion);
    pausar();
}

void interfazRegistrarDevolucion(Biblioteca *b) {
    int id;
    Prestamo *prestamo;
    Libro *libro;
    char fechaDevuelta[11];
    const char *campos[] = {
        "ID del prestamo",
        "Fecha de devolucion (AAAA-MM-DD)"
    };

    mostrarFormulario("REGISTRAR DEVOLUCION", campos, 2);

    id = leerId("  ID del prestamo: ");
    prestamo = buscarPrestamo(b, id);

    if (prestamo == NULL) {
        printf("\n  Error: no existe un prestamo con ese ID.\n");
        pausar();
        return;
    }
    if (!prestamo->activo) {
        printf("\n  Error: el prestamo ya fue devuelto.\n");
        pausar();
        return;
    }

    do {
        leerFecha("  Fecha de devolucion", fechaDevuelta);
        if (strcmp(fechaDevuelta, prestamo->fechaPrestamo) < 0) {
            printf("\n  Error: la devolucion no puede ser anterior al prestamo.\n");
        }
    } while (strcmp(fechaDevuelta, prestamo->fechaPrestamo) < 0);

    strcpy(prestamo->fechaDevuelta, fechaDevuelta);
    prestamo->activo = 0;

    libro = buscarLibro(b, prestamo->idLibro);
    if (libro != NULL) {
        libro->disponible = 1;
    }

    guardarDatos(b);
    printf("\n  Devolucion registrada correctamente.\n");
    if (libro != NULL) {
        printf("  Libro disponible nuevamente: %s\n", libro->titulo);
    }
    pausar();
}

void interfazListarPrestamos(Biblioteca *b) {
    char linea[220];
    int i;

    limpiarPantalla();
    imprimirBorde(ANCHO_REPORTE);
    imprimirTitulo(ANCHO_REPORTE, "LISTA DE PRESTAMOS");
    imprimirBorde(ANCHO_REPORTE);

    if (b->numPrestamos == 0) {
        imprimirLinea(ANCHO_REPORTE, "No existen prestamos registrados.");
    } else {
        for (i = 0; i < b->numPrestamos; i++) {
            Libro *libro = buscarLibro(b, b->prestamos[i].idLibro);
            Estudiante *estudiante = buscarEstudiante(b, b->prestamos[i].idEstudiante);
            Empleado *empleado = buscarEmpleado(b, b->prestamos[i].idEmpleado);

            snprintf(linea, sizeof linea, "ID: %d    Estado: %s",
                     b->prestamos[i].id,
                     b->prestamos[i].activo ? "Activo" : "Devuelto");
            imprimirLinea(ANCHO_REPORTE, linea);

            if (libro != NULL) {
                snprintf(linea, sizeof linea, "Libro: %d - %s",
                         b->prestamos[i].idLibro, libro->titulo);
            } else {
                snprintf(linea, sizeof linea, "Libro: %d - (registro eliminado)",
                         b->prestamos[i].idLibro);
            }
            imprimirLinea(ANCHO_REPORTE, linea);

            if (estudiante != NULL) {
                snprintf(linea, sizeof linea, "Estudiante: %d - %s",
                         b->prestamos[i].idEstudiante, estudiante->nombre);
            } else {
                snprintf(linea, sizeof linea, "Estudiante: %d - (registro eliminado)",
                         b->prestamos[i].idEstudiante);
            }
            imprimirLinea(ANCHO_REPORTE, linea);

            if (empleado != NULL) {
                snprintf(linea, sizeof linea, "Empleado: %d - %s",
                         b->prestamos[i].idEmpleado, empleado->nombre);
            } else {
                snprintf(linea, sizeof linea, "Empleado: %d - (registro eliminado)",
                         b->prestamos[i].idEmpleado);
            }
            imprimirLinea(ANCHO_REPORTE, linea);

            snprintf(linea, sizeof linea, "Prestamo: %s   Devolucion prevista: %s",
                     b->prestamos[i].fechaPrestamo, b->prestamos[i].fechaDevolucion);
            imprimirLinea(ANCHO_REPORTE, linea);

            if (b->prestamos[i].fechaDevuelta[0] != '\0') {
                snprintf(linea, sizeof linea, "Devolucion real: %s",
                         b->prestamos[i].fechaDevuelta);
            } else {
                snprintf(linea, sizeof linea, "Devolucion real: -");
            }
            imprimirLinea(ANCHO_REPORTE, linea);

            if (i < b->numPrestamos - 1) {
                imprimirLinea(ANCHO_REPORTE, "");
            }
        }
    }

    imprimirBorde(ANCHO_REPORTE);
    pausar();
}

/* =========================== Principal =========================== */

int main(void) {
    Biblioteca biblioteca;
    int opcion;

    biblioteca.libros = NULL;
    biblioteca.numLibros = 0;
    biblioteca.capLibros = 0;

    biblioteca.estudiantes = NULL;
    biblioteca.numEstudiantes = 0;
    biblioteca.capEstudiantes = 0;

    biblioteca.empleados = NULL;
    biblioteca.numEmpleados = 0;
    biblioteca.capEmpleados = 0;

    biblioteca.prestamos = NULL;
    biblioteca.numPrestamos = 0;
    biblioteca.capPrestamos = 0;

    cargarDatos(&biblioteca);

    do {
        mostrarMenuPrincipal();
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1:
                gestionarLibros(&biblioteca);
                break;
            case 2:
                gestionarEstudiantes(&biblioteca);
                break;
            case 3:
                gestionarEmpleados(&biblioteca);
                break;
            case 4:
                interfazRegistrarPrestamo(&biblioteca);
                break;
            case 5:
                interfazRegistrarDevolucion(&biblioteca);
                break;
            case 6:
                interfazListarPrestamos(&biblioteca);
                break;
            case 0:
                guardarDatos(&biblioteca);
                printf("\n  Gracias por usar el sistema de biblioteca. Hasta pronto.\n");
                break;
            default:
                printf("\n  Opcion invalida. Intente de nuevo.\n");
                pausar();
                break;
        }
    } while (opcion != 0);

    liberarBiblioteca(&biblioteca);
    return 0;
}
