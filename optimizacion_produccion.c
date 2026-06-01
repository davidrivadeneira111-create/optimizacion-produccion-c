#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 50

/*
    Sistema: Optimizacion de Produccion en Fabrica de Componentes Electronicos
    Restricciones cumplidas:
    - No usa estructuras.
    - No usa archivos para persistir datos.
    - Usa arreglos paralelos y punteros.
    - Usa busqueda propia.
    - Valida letras en nombres y numeros en datos numericos.
*/

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void quitarSaltoLinea(char *cadena) {
    size_t longitud = strlen(cadena);
    if (longitud > 0 && cadena[longitud - 1] == '\n') {
        cadena[longitud - 1] = '\0';
    }
}

int esNombreValido(const char *texto) {
    int i, tieneLetra = 0;

    if (texto[0] == '\0') {
        return 0;
    }

    for (i = 0; texto[i] != '\0'; i++) {
        unsigned char caracter = (unsigned char) texto[i];

        if (isalpha(caracter)) {
            tieneLetra = 1;
        } else if (texto[i] == ' ' || texto[i] == '-' || texto[i] == '_') {
            /* Se permiten espacios, guiones y guion bajo en nombres compuestos */
        } else {
            return 0;
        }
    }

    return tieneLetra;
}

void leerNombre(char *mensaje, char *destino, int tamano) {
    int valido = 0;

    do {
        printf("%s", mensaje);

        if (fgets(destino, tamano, stdin) == NULL) {
            destino[0] = '\0';
            clearerr(stdin);
        }

        quitarSaltoLinea(destino);

        if (esNombreValido(destino)) {
            valido = 1;
        } else {
            printf("Error: ingrese solo letras. No se permiten numeros ni simbolos.\n");
        }
    } while (!valido);
}

int leerEnteroPositivo(char *mensaje) {
    char linea[100];
    int numero, valido, i;

    do {
        valido = 1;
        printf("%s", mensaje);

        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            clearerr(stdin);
            valido = 0;
            continue;
        }

        quitarSaltoLinea(linea);

        if (linea[0] == '\0') {
            valido = 0;
        }

        for (i = 0; linea[i] != '\0'; i++) {
            if (!isdigit((unsigned char) linea[i])) {
                valido = 0;
                break;
            }
        }

        if (valido) {
            numero = atoi(linea);
            if (numero <= 0) {
                valido = 0;
            }
        }

        if (!valido) {
            printf("Error: ingrese solo numeros enteros positivos.\n");
        }

    } while (!valido);

    return numero;
}

float leerFloatPositivo(char *mensaje) {
    char linea[100];
    float numero;
    int valido, i, puntos;

    do {
        valido = 1;
        puntos = 0;
        printf("%s", mensaje);

        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            clearerr(stdin);
            valido = 0;
            continue;
        }

        quitarSaltoLinea(linea);

        if (linea[0] == '\0') {
            valido = 0;
        }

        for (i = 0; linea[i] != '\0'; i++) {
            if (linea[i] == '.') {
                puntos++;
                if (puntos > 1) {
                    valido = 0;
                    break;
                }
            } else if (!isdigit((unsigned char) linea[i])) {
                valido = 0;
                break;
            }
        }

        if (valido) {
            numero = atof(linea);
            if (numero <= 0) {
                valido = 0;
            }
        }

        if (!valido) {
            printf("Error: ingrese solo numeros positivos. Use punto para decimales.\n");
        }

    } while (!valido);

    return numero;
}

int leerOpcionMenu(int minimo, int maximo) {
    char linea[100];
    int opcion, valido, i;

    do {
        valido = 1;
        printf("Seleccione una opcion: ");

        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            clearerr(stdin);
            valido = 0;
            continue;
        }

        quitarSaltoLinea(linea);

        if (linea[0] == '\0') {
            valido = 0;
        }

        for (i = 0; linea[i] != '\0'; i++) {
            if (!isdigit((unsigned char) linea[i])) {
                valido = 0;
                break;
            }
        }

        if (valido) {
            opcion = atoi(linea);
            if (opcion < minimo || opcion > maximo) {
                valido = 0;
            }
        }

        if (!valido) {
            printf("Error: opcion invalida. Ingrese un numero entre %d y %d.\n", minimo, maximo);
        }
    } while (!valido);

    return opcion;
}

int buscarProducto(char nombres[][MAX_NOMBRE], int total, char *nombreBuscado) {
    int i;

    for (i = 0; i < total; i++) {
        if (strcmp(nombres[i], nombreBuscado) == 0) {
            return i;
        }
    }

    return -1;
}

void ingresarProductos(char nombres[][MAX_NOMBRE], int cantidades[], float tiempos[], int recursos[], int *total) {
    int i;

    *total = MAX_PRODUCTOS;

    printf("\n=== INGRESO DE PRODUCTOS ===\n");

    for (i = 0; i < MAX_PRODUCTOS; i++) {
        printf("\nProducto %d\n", i + 1);
        leerNombre("Nombre del producto: ", nombres[i], MAX_NOMBRE);
        cantidades[i] = leerEnteroPositivo("Cantidad demandada: ");
        tiempos[i] = leerFloatPositivo("Tiempo de fabricacion por unidad en horas: ");
        recursos[i] = leerEnteroPositivo("Recursos requeridos por unidad: ");
    }

    printf("\nProductos ingresados correctamente.\n");
}

void mostrarProductos(char nombres[][MAX_NOMBRE], int cantidades[], float tiempos[], int recursos[], int total) {
    int i;

    if (total == 0) {
        printf("\nNo existen productos registrados.\n");
        return;
    }

    printf("\n================ PRODUCTOS REGISTRADOS ================\n");
    printf("%-5s %-20s %-12s %-15s %-12s\n", "No.", "Nombre", "Cantidad", "Tiempo/u", "Recurso/u");
    printf("--------------------------------------------------------\n");

    for (i = 0; i < total; i++) {
        printf("%-5d %-20s %-12d %-15.2f %-12d\n",
               i + 1, nombres[i], cantidades[i], tiempos[i], recursos[i]);
    }
}

void calcularProduccion(char nombres[][MAX_NOMBRE], int cantidades[], float tiempos[], int recursos[], int total) {
    int i;
    float tiempoTotal = 0;
    int recursosTotales = 0;
    float tiempoDisponible;
    int recursosDisponibles;

    if (total == 0) {
        printf("\nNo existen productos para calcular.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        tiempoTotal += cantidades[i] * tiempos[i];
        recursosTotales += cantidades[i] * recursos[i];
    }

    printf("\n=== CALCULO DE PRODUCCION ===\n");
    printf("Tiempo total requerido: %.2f horas\n", tiempoTotal);
    printf("Recursos totales requeridos: %d unidades\n", recursosTotales);

    tiempoDisponible = leerFloatPositivo("Ingrese el tiempo disponible de produccion en horas: ");
    recursosDisponibles = leerEnteroPositivo("Ingrese los recursos disponibles: ");

    if (tiempoDisponible >= tiempoTotal && recursosDisponibles >= recursosTotales) {
        printf("\nResultado: La fabrica SI puede cumplir con la demanda.\n");
    } else {
        printf("\nResultado: La fabrica NO puede cumplir con la demanda.\n");

        if (tiempoDisponible < tiempoTotal) {
            printf("Faltan %.2f horas de produccion.\n", tiempoTotal - tiempoDisponible);
        }

        if (recursosDisponibles < recursosTotales) {
            printf("Faltan %d recursos.\n", recursosTotales - recursosDisponibles);
        }
    }
}

void editarProducto(char nombres[][MAX_NOMBRE], int cantidades[], float tiempos[], int recursos[], int total) {
    char nombreBuscado[MAX_NOMBRE];
    int posicion;

    if (total == 0) {
        printf("\nNo existen productos para editar.\n");
        return;
    }

    printf("\n=== EDITAR PRODUCTO ===\n");
    leerNombre("Ingrese el nombre exacto del producto a editar: ", nombreBuscado, MAX_NOMBRE);

    posicion = buscarProducto(nombres, total, nombreBuscado);

    if (posicion == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    printf("\nProducto encontrado: %s\n", nombres[posicion]);
    leerNombre("Nuevo nombre del producto: ", nombres[posicion], MAX_NOMBRE);
    cantidades[posicion] = leerEnteroPositivo("Nueva cantidad demandada: ");
    tiempos[posicion] = leerFloatPositivo("Nuevo tiempo de fabricacion por unidad en horas: ");
    recursos[posicion] = leerEnteroPositivo("Nuevos recursos requeridos por unidad: ");

    printf("Producto editado correctamente.\n");
}

void eliminarProducto(char nombres[][MAX_NOMBRE], int cantidades[], float tiempos[], int recursos[], int *total) {
    char nombreBuscado[MAX_NOMBRE];
    int posicion, i;

    if (*total == 0) {
        printf("\nNo existen productos para eliminar.\n");
        return;
    }

    printf("\n=== ELIMINAR PRODUCTO ===\n");
    leerNombre("Ingrese el nombre exacto del producto a eliminar: ", nombreBuscado, MAX_NOMBRE);

    posicion = buscarProducto(nombres, *total, nombreBuscado);

    if (posicion == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    for (i = posicion; i < *total - 1; i++) {
        strcpy(nombres[i], nombres[i + 1]);
        cantidades[i] = cantidades[i + 1];
        tiempos[i] = tiempos[i + 1];
        recursos[i] = recursos[i + 1];
    }

    (*total)--;
    printf("Producto eliminado correctamente.\n");
}

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int cantidades[MAX_PRODUCTOS];
    float tiempos[MAX_PRODUCTOS];
    int recursos[MAX_PRODUCTOS];
    int totalProductos = 0;
    int opcion;

    do {
        printf("\n=============================================\n");
        printf(" SISTEMA DE OPTIMIZACION DE PRODUCCION\n");
        printf("=============================================\n");
        printf("1. Ingresar productos\n");
        printf("2. Mostrar productos\n");
        printf("3. Calcular produccion\n");
        printf("4. Editar producto\n");
        printf("5. Eliminar producto\n");
        printf("6. Salir\n");

        opcion = leerOpcionMenu(1, 6);

        switch (opcion) {
            case 1:
                ingresarProductos(nombres, cantidades, tiempos, recursos, &totalProductos);
                break;
            case 2:
                mostrarProductos(nombres, cantidades, tiempos, recursos, totalProductos);
                break;
            case 3:
                calcularProduccion(nombres, cantidades, tiempos, recursos, totalProductos);
                break;
            case 4:
                editarProducto(nombres, cantidades, tiempos, recursos, totalProductos);
                break;
            case 5:
                eliminarProducto(nombres, cantidades, tiempos, recursos, &totalProductos);
                break;
            case 6:
                printf("\nPrograma finalizado correctamente.\n");
                break;
        }

    } while (opcion != 6);

    return 0;
}
