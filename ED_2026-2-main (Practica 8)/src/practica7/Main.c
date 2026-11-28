
#include <stdio.h>
#include <stdlib.h>
#include <heap.h>

#define MAX_NOMBRE 50

typedef struct
{
    char nombre[MAX_NOMBRE];
    int paginas;
} Documento;

void imprimirDocumento(void *dato);
int compararDocumento(void *a, void *b);
void actualizarArbol(Heap *heap, Arbol *arbol);
void mostrarPrimerosCinco(Heap *heap);
void mostrarArchivos(Heap *heap);
void agregarArchivo(Heap *heap);
void quitarArchivo(Heap *heap, int indice);
void cambiarPrioridad(Heap *heap);
void eliminarTodos(Heap *heap, Arbol *arbol);

int main(void)
{
    Heap heap = {NULL, 0, HEAPMIN, compararDocumento};
    Arbol arbol = crearArbol(compararDocumento);
    int opcion;

    do
    {
        actualizarArbol(&heap, &arbol);
        printf("\n Menu");
        mostrarPrimerosCinco(&heap);
        printf("\n[0] CAMBIAR PRIORIDAD\n");
        printf("[1] MOSTRAR COLA DE IMPRESION\n");
        printf("[2] AGREGAR ARCHIVO\n");
        printf("[3] PROCESAR/IMPRIMIR ARCHIVO\n");
        printf("[4] ELIMINAR ARCHIVO\n");
        printf("[5] ELIMINAR TODOS LOS ARCHIVOS\n");
        printf("[6] TERMINAR PROGRAMA\n");
        printf("\n Selecciona una pcion: ");

        if (scanf("%d", &opcion) != 1)
        {
            while (getchar() != '\n');
            opcion = -1;
        }

        switch (opcion)
        {
            case 0:
                cambiarPrioridad(&heap);
                actualizarArbol(&heap, &arbol);
                break;

            case 1:
                printf("\nCOLA EN ARREGLO\n");
                imprimirHeap(&heap, imprimirDocumento);

                printf("\n\nCOLA EN ARBOL\n");

                if (heap.cant == 0)
                    printf("La cola esta vacia.\n");
                else
                    imprimirArbol(arbol, imprimirDocumento);

                printf("\n");
                break;

            case 2:
                agregarArchivo(&heap);
                actualizarArbol(&heap, &arbol);
                break;

            case 3:
                if (heap.cant == 0)
                    printf("\nNo hay archivos para procesar.\n");
                else
                {
                    Documento *documento = removerHeap(&heap);

                    printf("\nProcesando archivo: ");
                    imprimirDocumento(documento);
                    printf("\n");

                    free(documento);
                    actualizarArbol(&heap, &arbol);
                }
                break;

            case 4:
                if (heap.cant == 0)
                    printf("\nNo hay archivos para eliminar.\n");
                else
                {
                    int indice;

                    mostrarArchivos(&heap);

                    printf("Numero de archivo a eliminar: ");

                    if (scanf("%d", &indice) == 1)
                    {
                        if (indice >= 1 && (size_t)indice <= heap.cant)
                        {
                            Documento *documento = heap.datos[indice - 1];

                            printf("\nSe elimino: ");
                            imprimirDocumento(documento);
                            printf("\n");

                            quitarArchivo(&heap, indice - 1);
                            free(documento);

                            actualizarArbol(&heap, &arbol);
                        }
                        else
                            printf("\nNumero no valido.\n");
                    }
                    else
                    {
                        while (getchar() != '\n');
                        printf("\nEntrada no valida.\n");
                    }
                }
                break;

            case 5:
                eliminarTodos(&heap, &arbol);
                printf("\nSe eliminaron todos los archivos.\n");
                break;

            case 6:
                eliminarTodos(&heap, &arbol);
                printf("\nMemoria liberada. Fin del programa.\n");
                break;

            default:
                printf("\nOpcion no valida.\n");
                break;
        }

    } while (opcion != 6);

    return 0;
}

void imprimirDocumento(void *dato)
{
    Documento *documento = dato;

    printf("%s - %d paginas",
           documento->nombre,
           documento->paginas);
}

int compararDocumento(void *a, void *b)
{
    Documento *docA = a;
    Documento *docB = b;

    if (docA->paginas < docB->paginas)
        return -1;

    if (docA->paginas > docB->paginas)
        return 1;

    return 0;
}

void actualizarArbol(Heap *heap, Arbol *arbol)
{
    liberarArbolPostordenI(arbol, NULL);

    if (heap->cant == 0)
        return;

    Nodoa **nodos = calloc(heap->cant, sizeof(Nodoa*));

    if (!nodos)
        return;

    for (size_t i = 0; i < heap->cant; i++)
        nodos[i] = crearNodoa(heap->datos[i]);

    for (size_t i = 0; i < heap->cant; i++)
    {
        size_t izq = 2 * i + 1;
        size_t dch = 2 * i + 2;

        if (izq < heap->cant)
            nodos[i]->izq = nodos[izq];

        if (dch < heap->cant)
            nodos[i]->dch = nodos[dch];
    }

    arbol->raiz = nodos[0];
    arbol->cant = heap->cant;

    free(nodos);
}

void mostrarPrimerosCinco(Heap *heap)
{
    printf("\nPrimeros archivos del heap:\n");

    if (heap->cant == 0)
    {
        printf("(cola vacia)\n");
        return;
    }

    for (size_t i = 0; i < heap->cant && i < 5; i++)
    {
        printf("[%d] ", (int)i + 1);
        imprimirDocumento(heap->datos[i]);
        printf("\n");
    }
}

void mostrarArchivos(Heap *heap)
{
    printf("\nArchivos en la cola:\n");

    for (size_t i = 0; i < heap->cant; i++)
    {
        printf("[%d] ", (int)i + 1);
        imprimirDocumento(heap->datos[i]);
        printf("\n");
    }
}

void agregarArchivo(Heap *heap)
{
    char *nombres[] = {
        "Tarea",
        "Proyecto",
        "Reporte",
        "Documento",
        "Practica"
    };

    Documento *documento = calloc(1, sizeof(Documento));

    if (!documento)
        return;

    int posicion = rand() % 5;

    snprintf(documento->nombre, MAX_NOMBRE, "%s", nombres[posicion]);

    documento->paginas = rand() % 50 + 1;

    insertarHeap(heap, documento);

    printf("\nArchivo agregado: ");
    imprimirDocumento(documento);
    printf("\n");
}

void quitarArchivo(Heap *heap, int indice)
{
    if (indice < 0 || (size_t)indice >= heap->cant)
        return;

    heap->cant--;

    if ((size_t)indice < heap->cant)
        heap->datos[indice] = heap->datos[heap->cant];

    if (heap->cant == 0)
    {
        free(heap->datos);
        heap->datos = NULL;
    }
    else
        heapify_up(heap);
}

void cambiarPrioridad(Heap *heap)
{
    if (heap->type == HEAPMIN)
    {
        heap->type = HEAPMAX;

        printf("\nPrioridad cambiada: ahora se imprimen primero ");
        printf("los archivos con mas paginas.\n");
    }
    else
    {
        heap->type = HEAPMIN;

        printf("\nPrioridad cambiada: ahora se imprimen primero ");
        printf("los archivos con menos paginas.\n");
    }

    heapify_up(heap);
}

void eliminarTodos(Heap *heap, Arbol *arbol)
{
    for (size_t i = 0; i < heap->cant; i++)
        free(heap->datos[i]);

    free(heap->datos);

    heap->datos = NULL;
    heap->cant = 0;

    liberarArbolPostordenI(arbol, NULL);
}
