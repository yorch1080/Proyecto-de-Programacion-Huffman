
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------------
 *  1) ESTRUCTURA DEL NODO DEL ARBOL DE HUFFMAN
 * --------------------------------------------------------------------- */
typedef struct NodoHuffman {
    unsigned char caracter;        
    unsigned long frecuencia;
    struct NodoHuffman *izquierda; 
    struct NodoHuffman *derecha;   
} NodoHuffman;

/* ---------------------------------------------------------------------
 *  2) MANEJO DE BITS: escritura y lectura bit a bit sobre un FILE*
 * --------------------------------------------------------------------- */
typedef struct {
    FILE *archivo;
    unsigned char buffer;
    int contador; 
} EscritorBits;

typedef struct {
    FILE *archivo;
    unsigned char buffer;
    int contador; 
} LectorBits;

static void inicializarEscritorBits(EscritorBits *eb, FILE *archivo) {
    eb->archivo = archivo;
    eb->buffer = 0;
    eb->contador = 0;
}

static void escribirBit(EscritorBits *eb, int bit) {
    eb->buffer = (unsigned char)((eb->buffer << 1) | (bit & 1));
    eb->contador++;
    if (eb->contador == 8) {
        fputc(eb->buffer, eb->archivo);
        eb->buffer = 0;
        eb->contador = 0;
    }
}


static void vaciarEscritorBits(EscritorBits *eb) {
    if (eb->contador > 0) {
        eb->buffer = (unsigned char)(eb->buffer << (8 - eb->contador));
        fputc(eb->buffer, eb->archivo);
        eb->buffer = 0;
        eb->contador = 0;
    }
}

static void inicializarLectorBits(LectorBits *lb, FILE *archivo) {
    lb->archivo = archivo;
    lb->buffer = 0;
    lb->contador = 0;
}

static int leerBit(LectorBits *lb) {
    if (lb->contador == 0) {
        int c = fgetc(lb->archivo);
        if (c == EOF) return -1; 
        lb->buffer = (unsigned char)c;
        lb->contador = 8;
    }
    lb->contador--;
    return (lb->buffer >> lb->contador) & 1;
}

/* ---------------------------------------------------------------------
 *  3) CREACION Y LIBERACION DE NODOS
 * --------------------------------------------------------------------- */
static NodoHuffman *crearNodoHoja(unsigned char c, unsigned long frecuencia) {
    NodoHuffman *nodo = (NodoHuffman *)malloc(sizeof(NodoHuffman));
    if (!nodo) {
        fprintf(stderr, "Error: no hay memoria suficiente (malloc).\n");
        exit(EXIT_FAILURE);
    }
    nodo->caracter = c;
    nodo->frecuencia = frecuencia;
    nodo->izquierda = NULL;
    nodo->derecha = NULL;
    return nodo;
}

static NodoHuffman *crearNodoInterno(NodoHuffman *izq, NodoHuffman *der) {
    NodoHuffman *nodo = (NodoHuffman *)malloc(sizeof(NodoHuffman));
    if (!nodo) {
        fprintf(stderr, "Error: no hay memoria suficiente (malloc).\n");
        exit(EXIT_FAILURE);
    }
    nodo->caracter = 0;
    nodo->frecuencia = izq->frecuencia + der->frecuencia;
    nodo->izquierda = izq;
    nodo->derecha = der;
    return nodo;
}


static void liberarArbol(NodoHuffman *raiz) {
    if (raiz == NULL) return;
    liberarArbol(raiz->izquierda);
    liberarArbol(raiz->derecha);
    free(raiz);
}

/* ---------------------------------------------------------------------
 *  4) ALGORITMO DE ORDENAMIENTO PROPIO: MERGE SORT
 * --------------------------------------------------------------------- */
static void mezclar(NodoHuffman **arreglo, int inicio, int medio, int fin) {
    int n1 = medio - inicio + 1;
    int n2 = fin - medio;

    NodoHuffman **izq = (NodoHuffman **)malloc(sizeof(NodoHuffman *) * (size_t)n1);
    NodoHuffman **der = (NodoHuffman **)malloc(sizeof(NodoHuffman *) * (size_t)n2);
    if (!izq || !der) {
        fprintf(stderr, "Error: no hay memoria suficiente (mergesort).\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n1; i++) izq[i] = arreglo[inicio + i];
    for (int j = 0; j < n2; j++) der[j] = arreglo[medio + 1 + j];

    int i = 0, j = 0, k = inicio;
    while (i < n1 && j < n2) {
        if (izq[i]->frecuencia <= der[j]->frecuencia) {
            arreglo[k++] = izq[i++];
        } else {
            arreglo[k++] = der[j++];
        }
    }
    while (i < n1) arreglo[k++] = izq[i++];
    while (j < n2) arreglo[k++] = der[j++];

    free(izq);
    free(der);
}

static void mergeSort(NodoHuffman **arreglo, int inicio, int fin) {
    if (inicio >= fin) return;
    int medio = inicio + (fin - inicio) / 2;
    mergeSort(arreglo, inicio, medio);
    mergeSort(arreglo, medio + 1, fin);
    mezclar(arreglo, inicio, medio, fin);
}

/* ---------------------------------------------------------------------
 *  5) CONSTRUCCION DEL ARBOL DE HUFFMAN (tecnica de las 2 colas)
 * --------------------------------------------------------------------- */
static NodoHuffman *construirArbolHuffman(NodoHuffman **hojasOrdenadas, int n) {
    if (n == 0) return NULL;

    if (n == 1) {

        NodoHuffman *raiz = crearNodoHoja(0, hojasOrdenadas[0]->frecuencia);
        raiz->izquierda = hojasOrdenadas[0];
        raiz->derecha = NULL;
        return raiz;
    }

    NodoHuffman **cola2 = (NodoHuffman **)malloc(sizeof(NodoHuffman *) * (size_t)(n - 1));
    if (!cola2) {
        fprintf(stderr, "Error: no hay memoria suficiente (arbol).\n");
        exit(EXIT_FAILURE);
    }

    int frente1 = 0, frente2 = 0, final2 = 0; 

    #define HAY_EN_COLA1 (frente1 < n)
    #define HAY_EN_COLA2 (frente2 < final2)

    while ((n - frente1) + (final2 - frente2) > 1) {
        NodoHuffman *a, *b;

        
        if (HAY_EN_COLA1 && (!HAY_EN_COLA2 ||
            hojasOrdenadas[frente1]->frecuencia <= cola2[frente2]->frecuencia)) {
            a = hojasOrdenadas[frente1++];
        } else {
            a = cola2[frente2++];
        }

        
        if (HAY_EN_COLA1 && (!HAY_EN_COLA2 ||
            hojasOrdenadas[frente1]->frecuencia <= cola2[frente2]->frecuencia)) {
            b = hojasOrdenadas[frente1++];
        } else {
            b = cola2[frente2++];
        }

        cola2[final2++] = crearNodoInterno(a, b);
    }

    NodoHuffman *raiz = cola2[final2 - 1];
    free(cola2);
    return raiz;
}

/* ---------------------------------------------------------------------
 *  6) GENERACION DE LOS CODIGOS BINARIOS (recorrido del arbol)
 * --------------------------------------------------------------------- */
static void generarCodigos(NodoHuffman *nodo, char *codigoActual, int profundidad,
                            char *tablaCodigos[256]) {
    if (nodo == NULL) return;

    if (nodo->izquierda == NULL && nodo->derecha == NULL) {
       
        char *codigo = (char *)malloc((size_t)profundidad + 1);
        if (!codigo) {
            fprintf(stderr, "Error: no hay memoria suficiente (codigos).\n");
            exit(EXIT_FAILURE);
        }
        if (profundidad == 0) {
            
            codigo[0] = '0';
            codigo[1] = '\0';
        } else {
            memcpy(codigo, codigoActual, (size_t)profundidad);
            codigo[profundidad] = '\0';
        }
        tablaCodigos[nodo->caracter] = codigo;
        return;
    }

    codigoActual[profundidad] = '0';
    generarCodigos(nodo->izquierda, codigoActual, profundidad + 1, tablaCodigos);

    codigoActual[profundidad] = '1';
    generarCodigos(nodo->derecha, codigoActual, profundidad + 1, tablaCodigos);
}

/* ---------------------------------------------------------------------
 *  7) FUNCIONES AUXILIARES DE ENTRADA DE TEXTO POR CONSOLA
 * --------------------------------------------------------------------- */
static void leerLinea(char *destino, int tamano) {
    if (fgets(destino, tamano, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') destino[len - 1] = '\0';
    } else {
        destino[0] = '\0';
    }
}

/* ---------------------------------------------------------------------
 *  8) COMPRESION
 * --------------------------------------------------------------------- */
static void comprimirArchivo(const char *rutaEntrada, const char *rutaSalida) {
    FILE *entrada = fopen(rutaEntrada, "rb");
    if (!entrada) {
        printf("No se pudo abrir el archivo '%s'.\n", rutaEntrada);
        return;
    }

    fseek(entrada, 0, SEEK_END);
    long tamanoArchivo = ftell(entrada);
    fseek(entrada, 0, SEEK_SET);

    if (tamanoArchivo <= 0) {
        printf("El archivo esta vacio o no se pudo leer.\n");
        fclose(entrada);
        return;
    }

    unsigned char *contenido = (unsigned char *)malloc((size_t)tamanoArchivo);
    if (!contenido) {
        fprintf(stderr, "Error: no hay memoria suficiente para leer el archivo.\n");
        fclose(entrada);
        return;
    }
    size_t leidos = fread(contenido, 1, (size_t)tamanoArchivo, entrada);
    fclose(entrada);

    if ((long)leidos != tamanoArchivo) {
        printf("Error al leer el contenido completo del archivo.\n");
        free(contenido);
        return;
    }

    unsigned long frecuencias[256] = {0};
    for (long i = 0; i < tamanoArchivo; i++) {
        frecuencias[contenido[i]]++;
    }

    int numSimbolos = 0;
    for (int i = 0; i < 256; i++) {
        if (frecuencias[i] > 0) numSimbolos++;
    }

    NodoHuffman **hojas = (NodoHuffman **)malloc(sizeof(NodoHuffman *) * (size_t)numSimbolos);
    if (!hojas) {
        fprintf(stderr, "Error: no hay memoria suficiente (hojas).\n");
        free(contenido);
        return;
    }
    int idx = 0;
    for (int i = 0; i < 256; i++) {
        if (frecuencias[i] > 0) {
            hojas[idx++] = crearNodoHoja((unsigned char)i, frecuencias[i]);
        }
    }

    mergeSort(hojas, 0, numSimbolos - 1);

    NodoHuffman *raiz = construirArbolHuffman(hojas, numSimbolos);

    char *tablaCodigos[256];
    for (int i = 0; i < 256; i++) tablaCodigos[i] = NULL;
    char codigoTemporal[256];
    generarCodigos(raiz, codigoTemporal, 0, tablaCodigos);

    FILE *salida = fopen(rutaSalida, "wb");
    if (!salida) {
        printf("No se pudo crear el archivo de salida '%s'.\n", rutaSalida);
        free(contenido);
        free(hojas);
        liberarArbol(raiz);
        for (int i = 0; i < 256; i++) if (tablaCodigos[i]) free(tablaCodigos[i]);
        return;
    }

    fwrite(&numSimbolos, sizeof(int), 1, salida);
    for (int i = 0; i < 256; i++) {
        if (frecuencias[i] > 0) {
            unsigned char c = (unsigned char)i;
            fwrite(&c, sizeof(unsigned char), 1, salida);
            fwrite(&frecuencias[i], sizeof(unsigned long), 1, salida);
        }
    }
    unsigned long longitudOriginal = (unsigned long)tamanoArchivo;
    fwrite(&longitudOriginal, sizeof(unsigned long), 1, salida);

    EscritorBits eb;
    inicializarEscritorBits(&eb, salida);
    for (long i = 0; i < tamanoArchivo; i++) {
        char *codigo = tablaCodigos[contenido[i]];
        for (int b = 0; codigo[b] != '\0'; b++) {
            escribirBit(&eb, codigo[b] - '0');
        }
    }
    vaciarEscritorBits(&eb);

    long tamanoComprimido = ftell(salida);
    fclose(salida);

    double porcentaje = 100.0 * (1.0 - ((double)tamanoComprimido / (double)tamanoArchivo));
    printf("\n===== COMPRESION FINALIZADA =====\n");
    printf("Archivo original   : %ld bytes\n", tamanoArchivo);
    printf("Archivo comprimido : %ld bytes\n", tamanoComprimido);
    if (porcentaje >= 0)
        printf("Archivo reducido en un %.2f%%\n", porcentaje);
    else
        printf("El archivo comprimido crecio un %.2f%% (archivo original muy chico/variado)\n", -porcentaje);
    printf("Simbolos distintos : %d\n", numSimbolos);
    printf("==================================\n\n");

    free(contenido);
    free(hojas);
    liberarArbol(raiz);
    for (int i = 0; i < 256; i++) {
        if (tablaCodigos[i]) free(tablaCodigos[i]);
    }
}

/* ---------------------------------------------------------------------
 *  9) DESCOMPRESION
 * --------------------------------------------------------------------- */
static void descomprimirArchivo(const char *rutaEntrada, const char *rutaSalida) {
    FILE *entrada = fopen(rutaEntrada, "rb");
    if (!entrada) {
        printf("No se pudo abrir el archivo '%s'.\n", rutaEntrada);
        return;
    }

    int numSimbolos = 0;
    if (fread(&numSimbolos, sizeof(int), 1, entrada) != 1 || numSimbolos <= 0) {
        printf("El archivo no tiene un formato .huff valido.\n");
        fclose(entrada);
        return;
    }

    NodoHuffman **hojas = (NodoHuffman **)malloc(sizeof(NodoHuffman *) * (size_t)numSimbolos);
    if (!hojas) {
        fprintf(stderr, "Error: no hay memoria suficiente (hojas).\n");
        fclose(entrada);
        return;
    }

    for (int i = 0; i < numSimbolos; i++) {
        unsigned char c;
        unsigned long f;
        if (fread(&c, sizeof(unsigned char), 1, entrada) != 1 ||
            fread(&f, sizeof(unsigned long), 1, entrada) != 1) {
            printf("Error: cabecera del archivo .huff corrupta.\n");
            for (int j = 0; j < i; j++) free(hojas[j]);
            free(hojas);
            fclose(entrada);
            return;
        }
        hojas[i] = crearNodoHoja(c, f);
    }

    unsigned long longitudOriginal = 0;
    if (fread(&longitudOriginal, sizeof(unsigned long), 1, entrada) != 1) {
        printf("Error: cabecera del archivo .huff corrupta.\n");
        for (int j = 0; j < numSimbolos; j++) free(hojas[j]);
        free(hojas);
        fclose(entrada);
        return;
    }

    mergeSort(hojas, 0, numSimbolos - 1);
    NodoHuffman *raiz = construirArbolHuffman(hojas, numSimbolos);

    FILE *salida = fopen(rutaSalida, "wb");
    if (!salida) {
        printf("No se pudo crear el archivo de salida '%s'.\n", rutaSalida);
        free(hojas);
        liberarArbol(raiz);
        fclose(entrada);
        return;
    }

    LectorBits lb;
    inicializarLectorBits(&lb, entrada);

    unsigned long decodificados = 0;
    NodoHuffman *actual = raiz;

    if (numSimbolos == 1) {
        for (unsigned long i = 0; i < longitudOriginal; i++) {
            int bit = leerBit(&lb);
            (void)bit;
            fputc(raiz->izquierda->caracter, salida);
        }
        decodificados = longitudOriginal;
    } else {
        while (decodificados < longitudOriginal) {
            int bit = leerBit(&lb);
            if (bit == -1) break;

            actual = (bit == 0) ? actual->izquierda : actual->derecha;

            if (actual->izquierda == NULL && actual->derecha == NULL) {
                fputc(actual->caracter, salida);
                decodificados++;
                actual = raiz;
            }
        }
    }

    fclose(salida);
    fclose(entrada);

    printf("\n===== DESCOMPRESION FINALIZADA =====\n");
    printf("Caracteres recuperados: %lu de %lu\n", decodificados, longitudOriginal);
    if (decodificados == longitudOriginal)
        printf("Archivo restaurado con 100%% de fidelidad.\n");
    else
        printf("ADVERTENCIA: el archivo .huff podria estar incompleto o corrupto.\n");
    printf("=====================================\n\n");

    free(hojas);
    liberarArbol(raiz);
}

/* ---------------------------------------------------------------------
 *  10) MENU PRINCIPAL
 * --------------------------------------------------------------------- */
int main(void) {
    int opcion;
    char rutaEntrada[512];
    char rutaSalida[512];
    char lineaAux[16];

    do {
        printf("==========================================\n");
        printf("   COMPRESOR/DESCOMPRESOR HUFFMAN (C)\n");
        printf("==========================================\n");
        printf(" 1. Comprimir un archivo .txt\n");
        printf(" 2. Descomprimir un archivo .huff\n");
        printf(" 3. Salir\n");
        printf("------------------------------------------\n");
        printf("Elija una opcion: ");

        leerLinea(lineaAux, sizeof(lineaAux));
        opcion = atoi(lineaAux);

        switch (opcion) {
            case 1:
                printf("Ruta del archivo .txt a comprimir: ");
                leerLinea(rutaEntrada, sizeof(rutaEntrada));
                printf("Nombre del archivo de salida (.huff): ");
                leerLinea(rutaSalida, sizeof(rutaSalida));
                comprimirArchivo(rutaEntrada, rutaSalida);
                break;

            case 2:
                printf("Ruta del archivo .huff a descomprimir: ");
                leerLinea(rutaEntrada, sizeof(rutaEntrada));
                printf("Nombre del archivo de salida (.txt): ");
                leerLinea(rutaSalida, sizeof(rutaSalida));
                descomprimirArchivo(rutaEntrada, rutaSalida);
                break;

            case 3:
                printf("Saliendo del programa. Memoria liberada correctamente.\n");
                break;

            default:
                printf("Opcion invalida. Intente nuevamente.\n\n");
        }

    } while (opcion != 3);

    return 0;
}
