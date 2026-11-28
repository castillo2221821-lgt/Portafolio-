
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <HashQ.h>
#include <arbol.h>
#include "Libro.h"

#define TAM_TABLA 101
#define ISBN 1
#define TITULO 2
#define AUTOR 3
#define FECHA 4

int compararSinMayusculas(const char *a, const char *b);
int foldingCadena(const char *cadena);
int foldingISBN(void *dato);
int foldingTitulo(void *dato);
int foldingAutor(void *dato);
int foldingFecha(void *dato);
int foldingInicialTitulo(void *dato);
int foldingInicialAutor(void *dato);
int compararISBN(void *a, void *b);
int compararTituloTabla(void *a, void *b);
int compararLibroTitulo(void *a, void *b);
int compararAutor(void *a, void *b);
int compararFecha(void *a, void *b);
int compararFechaTitulo(void *a, void *b);
void inicializarTabla(HashQTable *tabla,fn_folding folding,fn_comparar comparar);
void cargarTabla(HashQTable *tabla, Acervo acervo);
void buscarPorISBN(HashQTable *tabla);
void buscarPorTitulo(HashQTable *tabla,HashQTable *rango);
void buscarPorAutor(HashQTable *tabla,HashQTable *rango);
void buscarPorFecha(HashQTable *tabla);
void buscarRango(HashQTable *tabla,char inferior,char superior,int tipo);
void buscarAutorExacto(HashQTable *tabla,char *autor);
void buscarAnio(HashQTable *tabla, int anio);
void buscarRangoFechas(HashQTable *tabla,int inferior,int superior);
void eliminarPorISBN(HashQTable *tablas, int cantidad);
void imprimirResultados(Arbol *arbol);
void imprimirLibroLinea(void *dato);
void liberarTablas(HashQTable *tablas, int cantidad);
void limpiarEntrada(void);
void leerCadena(char *cadena, int tamano);


int main(void)
{
    HashQTable tablas[6];

    Acervo acervo = obtener_libros();

    int opcion = -1;
    int i;

    inicializarTabla(&tablas[0],foldingISBN,compararISBN);
    inicializarTabla(&tablas[1],foldingTitulo,compararTituloTabla);
    inicializarTabla(&tablas[2],foldingAutor,compararISBN);
    inicializarTabla(&tablas[3],foldingFecha,compararISBN);
    inicializarTabla(&tablas[4],foldingInicialTitulo,compararISBN);
    inicializarTabla(&tablas[5],foldingInicialAutor,compararISBN);

    for (i = 0; i < 6; i++)
        cargarTabla(&tablas[i], acervo);

    for (i = 0; i < 6; i++)
        remap(&tablas[i]);

    while (opcion != 0)
    {
        printf("\n Motor de busqueda de libros");

        printf("\n [1] BUSQUEDA POR ISBN\n");
        printf("[2] BUSQUEDA POR TITULO\n");
        printf("[3] BUSQUEDA POR AUTOR\n");
        printf("[4] BUSQUEDA POR FECHA\n");
        printf("[5] ELIMINAR LIBRO POR ISBN\n");
        printf("[0] TERMINAR PROGRAMA\n");

        printf("\n Selecciona una opcion: ");

        if (scanf("%d", &opcion) != 1)
        {
            limpiarEntrada();
            opcion = -1;
            continue;
        }

        limpiarEntrada();

        switch (opcion)
        {
            case 1:
                buscarPorISBN(&tablas[0]);
                break;

            case 2:
                buscarPorTitulo(&tablas[1], &tablas[4]);
                break;

            case 3:
                buscarPorAutor(&tablas[2], &tablas[5]);
                break;

            case 4:
                buscarPorFecha(&tablas[3]);
                break;

            case 5:
                eliminarPorISBN(tablas, 6);
                break;

            case 0:
                printf("\nFin del programa.\n");
                break;

            default:
                printf("\nOpcion no valida.\n");
        }
    }

    liberarTablas(tablas, 6);

    return 0;
}



void limpiarEntrada(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF);
}



void leerCadena(char *cadena, int tamano)
{
    if (fgets(cadena, tamano, stdin) != NULL)
        cadena[strcspn(cadena, "\n")] = '\0';
    else
        cadena[0] = '\0';
}



int compararSinMayusculas(const char *a, const char *b)
{
    int ca, cb;

    while (*a && *b)
    {
        ca = (unsigned char)*a;
        cb = (unsigned char)*b;

        if (ca >= 'A' && ca <= 'Z')
            ca += 32;

        if (cb >= 'A' && cb <= 'Z')
            cb += 32;

        if (ca != cb)
            return ca - cb;

        a++;
        b++;
    }

    return (unsigned char)*a - (unsigned char)*b;
}



int foldingCadena(const char *cadena)
{
    int key = 0;
    int sector = 1;
    int sumatoria = 0;
    int i;

    for (i = 0; cadena[i] != '\0'; i++)
    {
        int c = (unsigned char)cadena[i];

        if (c >= 'A' && c <= 'Z')
            c += 32;

        sumatoria += c;

        if (i != 0 && (i + 1) % 3 == 0)
        {
            key += sector * sumatoria;

            sumatoria = 0;
            sector++;
        }
    }

    key += sector * sumatoria;

    return key;
}



int foldingISBN(void *dato)
{
    return foldingCadena(((Libro *)dato)->isbn);
}

int foldingTitulo(void *dato)
{
    return foldingCadena(((Libro *)dato)->titulo);
}

int foldingAutor(void *dato)
{
    return foldingCadena(((Libro *)dato)->autor);
}

int foldingFecha(void *dato)
{
    return ((Libro *)dato)->fecha;
}

int foldingInicialTitulo(void *dato)
{
    int c = (unsigned char)((Libro *)dato)->titulo[0];

    if (c >= 'A' && c <= 'Z')
        c += 32;

    return c;
}

int foldingInicialAutor(void *dato)
{
    int c = (unsigned char)((Libro *)dato)->autor[0];

    if (c >= 'A' && c <= 'Z')
        c += 32;

    return c;
}



int compararISBN(void *a, void *b)
{
    return strcmp(((Libro *)a)->isbn,
                  ((Libro *)b)->isbn);
}

int compararTituloTabla(void *a, void *b)
{
    return compararSinMayusculas(
        ((Libro *)a)->titulo,
        ((Libro *)b)->titulo
    );
}

int compararLibroTitulo(void *a, void *b)
{
    int r;

    r = compararSinMayusculas(
        ((Libro *)a)->titulo,
        ((Libro *)b)->titulo
    );

    if (r == 0)
        r = strcmp(((Libro *)a)->isbn,
                   ((Libro *)b)->isbn);

    return r;
}

int compararAutor(void *a, void *b)
{
    int r;

    r = compararSinMayusculas(
        ((Libro *)a)->autor,
        ((Libro *)b)->autor
    );

    if (r == 0)
        r = compararLibroTitulo(a, b);

    return r;
}

int compararFecha(void *a, void *b)
{
    Libro *la = a;
    Libro *lb = b;

    if (la->fecha < lb->fecha)
        return -1;

    if (la->fecha > lb->fecha)
        return 1;

    return compararLibroTitulo(a, b);
}

int compararFechaTitulo(void *a, void *b)
{
    return compararFecha(a, b);
}



void inicializarTabla(HashQTable *tabla,fn_folding folding,fn_comparar comparar)
{
    tabla->len = TAM_TABLA;
    tabla->cant = 0;

    tabla->table = calloc(
        tabla->len, sizeof(void *)
    );

    tabla->imprimir = imprimirLibro;
    tabla->folding = folding;
    tabla->comparar = comparar;

    tabla->verbose = 0;

    tabla->min = 30;
    tabla->max = 60;
    tabla->fixed = 60;
}



void cargarTabla(HashQTable *tabla, Acervo acervo)
{
    size_t i;

    for (i = 0; i < acervo.cantidad; i++)
        fn_insertKey(tabla, &acervo.libros[i]);
}



void imprimirLibroLinea(void *dato)
{
    imprimirLibro(dato);
    printf("\n");
}




void imprimirResultados(Arbol *arbol)
{
    if (arbol->cant == 0)
    {
        printf("\nNo se encontraron libros.\n");
    }
    else
    {
        printf("\nISBN               | TITULO                                    | AUTOR                     | ANIO | ESTADO\n");

        //printf("---------------------------------------------------------------------------------------------------------------\n");

        ordenI(*arbol, imprimirLibroLinea);

        printf("\n");
    }

    liberarArbolPostordenI(arbol, NULL);
}



void buscarPorISBN(HashQTable *tabla)
{
    char isbn[MAX_ISBN];

    Libro consulta;
    Libro *libro;

    printf("ISBN: ");

    leerCadena(isbn, MAX_ISBN);

    memset(&consulta, 0, sizeof(Libro));

    strcpy(consulta.isbn, isbn);

    libro = fn_searchKey(tabla, &consulta);

    if (libro)
    {
        printf("\n");
        imprimirLibroLinea(libro);
    }
    else
    {
        printf("\nNo se encontro el ISBN.\n");
    }
}



void buscarPorTitulo(HashQTable *tablaTitulo,HashQTable *tablaRango)
{
    int opcion;

    char titulo[MAX_TITULO];
    char inferior, superior;

    Libro consulta;
    Libro *libro;

    printf("\n[1] BUSCAR TITULO ESPECIFICO\n");
    printf("[2] BUSCAR POR RANGO DE INICIALES\n");
    printf("[0] REGRESAR\n");

    printf("Opcion: ");

    if (scanf("%d", &opcion) != 1)
    {
        limpiarEntrada();
        return;
    }

    limpiarEntrada();

    if (opcion == 1)
    {
        printf("Titulo: ");

        leerCadena(titulo, MAX_TITULO);

        memset(&consulta, 0, sizeof(Libro));

        strcpy(consulta.titulo, titulo);

        libro = fn_searchKey(tablaTitulo, &consulta);

        if (libro)
            imprimirLibroLinea(libro);
        else
            printf("\nNo se encontro el titulo.\n");
    }

    else if (opcion == 2)
    {
        printf("Inicial inferior: ");
        scanf(" %c", &inferior);

        printf("Inicial superior: ");
        scanf(" %c", &superior);

        limpiarEntrada();

        buscarRango(tablaRango, inferior,superior, TITULO);
    }
}



void buscarPorAutor(HashQTable *tablaAutor,HashQTable *tablaRango)
{
    int opcion;

    char autor[MAX_AUTOR];
    char inferior, superior;

    printf("\n[1] BUSCAR AUTOR\n");
    printf("[2] BUSCAR POR RANGO INICIALES\n");
    printf("[0]. VOLVER\n");

    printf("Opcion: ");

    if (scanf("%d", &opcion) != 1)
    {
        limpiarEntrada();
        return;
    }

    limpiarEntrada();

    if (opcion == 1)
    {
        printf("Nombre del autor: ");

        leerCadena(autor, MAX_AUTOR);

        buscarAutorExacto(tablaAutor, autor);
    }

    else if (opcion == 2)
    {
        printf("Inicial inferior: ");
        scanf(" %c", &inferior);

        printf("Inicial superior: ");
        scanf(" %c", &superior);

        limpiarEntrada();

        buscarRango(tablaRango, inferior,superior, AUTOR);
    }
}



void buscarPorFecha(HashQTable *tablaFecha)
{
    int opcion;
    int anio;
    int inferior, superior;

    printf("[1] BUSCAR POR ANIO\n");
    printf("[2]. BUSCAR POR RANGO DE ANIOS\n");
    printf("[0]. VOLVER\n");

    printf("Opcion: ");

    if (scanf("%d", &opcion) != 1)
    {
        limpiarEntrada();
        return;
    }

    if (opcion == 1)
    {
        printf("Anio: ");
        scanf("%d", &anio);

        buscarAnio(tablaFecha, anio);
    }

    else if (opcion == 2)
    {
        printf("Anio inicial: ");
        scanf("%d", &inferior);

        printf("Anio final: ");
        scanf("%d", &superior);

        buscarRangoFechas(tablaFecha,
                          inferior, superior);
    }

    limpiarEntrada();
}



void buscarRango(HashQTable *tabla,char inferior,char superior,int tipo)
{
    Arbol arbol;

    unsigned int i;

    char inicial;
    if (inferior >= 'A' && inferior <= 'Z')
        inferior += 32;

    if (superior >= 'A' && superior <= 'Z')
        superior += 32;

    if (tipo == TITULO)
        arbol = crearArbol(compararLibroTitulo);
    else
        arbol = crearArbol(compararAutor);

    for (i = 0; i < tabla->len; i++)
    {
        Libro *libro = tabla->table[i];

        if (libro != NULL &&
            libro != (Libro *)tabla)
        {
            if (tipo == TITULO)
                inicial = libro->titulo[0];
            else
                inicial = libro->autor[0];

            if (inicial >= 'A' && inicial <= 'Z')
                inicial += 32;

            if (inicial >= inferior &&
                inicial <= superior)
            {
                insertarArbolO(&arbol, libro);
            }
        }
    }

    imprimirResultados(&arbol);
}



void buscarAutorExacto(HashQTable *tabla, char *autor)
{
    Arbol arbol = crearArbol(compararFechaTitulo);

    unsigned int i;

    for (i = 0; i < tabla->len; i++)
    {
        Libro *libro = tabla->table[i];

        if (libro != NULL &&
            libro != (Libro *)tabla &&
            compararSinMayusculas(
                libro->autor, autor) == 0)
        {
            insertarArbolO(&arbol, libro);
        }
    }

    imprimirResultados(&arbol);
}



void buscarAnio(HashQTable *tabla, int anio)
{
    Arbol arbol = crearArbol(compararLibroTitulo);

    unsigned int i;

    for (i = 0; i < tabla->len; i++)
    {
        Libro *libro = tabla->table[i];

        if (libro != NULL &&
            libro != (Libro *)tabla &&
            libro->fecha == anio)
        {
            insertarArbolO(&arbol, libro);
        }
    }

    imprimirResultados(&arbol);
}



void buscarRangoFechas(HashQTable *tabla,
                       int inferior,
                       int superior)
{
    Arbol arbol = crearArbol(compararFechaTitulo);

    unsigned int i;

    for (i = 0; i < tabla->len; i++)
    {
        Libro *libro = tabla->table[i];

        if (libro != NULL &&
            libro != (Libro *)tabla &&
            libro->fecha >= inferior &&
            libro->fecha <= superior)
        {
            insertarArbolO(&arbol, libro);
        }
    }

    imprimirResultados(&arbol);
}



void eliminarPorISBN(HashQTable *tablas, int cantidad)
{
    char isbn[MAX_ISBN];

    Libro consulta;
    Libro *libro;

    int i;

    printf("ISBN del libro que desea eliminar: ");

    leerCadena(isbn, MAX_ISBN);

    memset(&consulta, 0, sizeof(Libro));

    strcpy(consulta.isbn, isbn);

    libro = fn_searchKey(&tablas[0], &consulta);

    if (!libro)
    {
        printf("\nNo se encontro el libro.\n");
        return;
    }

    for (i = 0; i < cantidad; i++)
    {
        fn_deleteKey(&tablas[i], libro);

        remap(&tablas[i]);
    }

    printf("\nLibro eliminado correctamente de todas las tablas.\n");
}

void liberarTablas(HashQTable *tablas, int cantidad)
{
    int i;

    for (i = 0; i < cantidad; i++)
        free(tablas[i].table);
}
