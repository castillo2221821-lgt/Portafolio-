#include "heap.h"

void insertarHeap(Heap *heap, void *dato)
{
    void **aux;

    if (heap->cant == 0)
        aux = calloc(1, sizeof(void*));
    else
        aux = realloc(heap->datos, (heap->cant + 1) * sizeof(void*));

    if (!aux)
        return;

    heap->datos = aux;
    heap->datos[heap->cant++] = dato;

    heapify_up(heap);
}

void* removerHeap(Heap *heap)
{
    void *dato = NULL;

    if (heap->cant > 0)
    {
        dato = heap->datos[0];
        heap->cant--;

        if (heap->cant == 0)
        {
            free(heap->datos);
            heap->datos = NULL;
        }
        else
        {
            heap->datos[0] = heap->datos[heap->cant];
            heapify_down(heap);
        }
    }

    return dato;
}

void imprimirHeap(Heap *heap, fn_imprimir imprimir)
{
    printf("\n HEAP:");

    for (size_t i = 0; i < heap->cant; i++)
    {
        printf(" ");
        imprimir(heap->datos[i]);
    }
}

void intercambios(Heap *heap, Pila pila, int *arrNum)
{
    while (!pilaVacia(pila))
    {
        int padre = *(int*)pop(&pila);
        int cambio = padre;

        int izq = 2 * padre + 1;
        int dch = 2 * padre + 2;

        if (dch < heap->cant &&
            heap->comparar(heap->datos[dch],
                           heap->datos[cambio]) == heap->type)
            cambio = dch;

        if (heap->comparar(heap->datos[izq],
                           heap->datos[cambio]) == heap->type)
            cambio = izq;

        if (cambio != padre)
        {
            void *aux = heap->datos[padre];

            heap->datos[padre] = heap->datos[cambio];
            heap->datos[cambio] = aux;

            if (cambio < heap->cant / 2)
                push(&pila, &arrNum[cambio]);
        }
    }
}

void heapify_up(Heap *heap)
{
    if (heap->cant < 2)
        return;

    int *arrNum = calloc(heap->cant / 2, sizeof(int));
    Pila pila = inicializarPila(-1);

    if (!arrNum)
        return;

    for (size_t i = 0; i < heap->cant / 2; i++)
    {
        arrNum[i] = (int)i;
        push(&pila, &arrNum[i]);
    }

    intercambios(heap, pila, arrNum);

    free(arrNum);
}

void heapify_down(Heap *heap)
{
    if (heap->cant < 2)
        return;

    int *arrNum = calloc(heap->cant / 2, sizeof(int));
    Pila pila = inicializarPila(-1);

    if (!arrNum)
        return;

    for (size_t i = 0; i < heap->cant / 2; i++)
        arrNum[i] = (int)i;

    push(&pila, &arrNum[0]);

    intercambios(heap, pila, arrNum);

    free(arrNum);
}
