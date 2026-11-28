#ifndef ARBOL_H
#define ARBOL_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>

#define PREORDEN 1
#define ORDEN 2
#define POSTORDEN 3
#define INVERSO 4
#define IZQUIERDA 0
#define DERECHA 1

typedef struct
{
    Nodoa *raiz;
    size_t cant;
    Orden orden;
    fn_comparar comparar;
}Arbol;

Arbol crearArbol(fn_comparar comparar);
size_t altura(Arbol arbol);
size_t alturaI(Arbol arbol);
void insertarArbolO(Arbol *arbol, void *dato);
void* buscarArbol(Arbol *arbol, void *dato);
void eliminarDato(Arbol *arbol, void *dato);
void preordenI(Arbol arbol, fn_imprimir imprimir);
void ordenI(Arbol arbol, fn_imprimir imprimir);
void postordenI(Arbol arbol, fn_imprimir imprimir);
void inversoI(Arbol arbol, fn_imprimir imprimir);
void imprimirOrden(Arbol arbol, fn_imprimir imprimir, int opcion);
void imprimir_arbol(Nodoa* nodo, int nivel, fn_imprimir imprimir);
void imprimirArbol(Arbol arbol, fn_imprimir imprimir);
void equilibrarArbol(Arbol *arbol, fn_imprimir imprimir);
void liberarArbolPostordenI(Arbol *arbol, fn_free free_dato);
int* crearEntero(int num);
void imprimir(void *dato);
int compararEnteros(void *a, void *b);
void insertarA(Arbol *arbol);
void eliminarA(Arbol *arbol);
void equilibrarA(Arbol *arbol);
void mostrarArboles(Arbol arbol);
void terminarPrograma(Arbol *arbol);
void insertarArbolO(Arbol *arbol, void *dato);

#endif
