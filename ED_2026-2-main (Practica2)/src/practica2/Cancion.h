#ifndef CANCION_H
#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <string.h>
#include <ListaD.h>

#define MAXCADENA 20

typedef struct 
{
    char nombre[MAXCADENA];
    char autor[MAXCADENA];
    short int release_date;
}Cancion;

typedef struct
{
	Cancion *cancion;
	size_t cant;
}Canciones;


Canciones cargarCanciones(void); 
void imprimirCanciones(Canciones);
void imprimirCancion(void*);
void imprimirNombre(void*);
void cambiarBucle(ListaD *reproduccion);
void anteriorCancion(ListaD reproduccion,int *actual);
void siguienteCancion(ListaD reproduccion,int *actual);
void agregarCancion(ListaD *reproduccion,Canciones canciones,int *actual);
void mostrarListaReproduccion(ListaD reproduccion,int actual);
void mostrarEstado(ListaD reproduccion, int actual);
void quitarCancion(ListaD *reproduccion,int *actual);
void reiniciarReproduccion(ListaD reproduccion,int *actual);

#endif