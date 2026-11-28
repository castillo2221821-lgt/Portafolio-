//alumno.h
#ifndef ALUMNO_H 
#define ALUMNO_H
#define MAX 64 
#include <stdlib.h>
#include <stdio.h>
#include <string.h> 

typedef struct
{
	size_t matricula;
	char nombre[MAX];
	int semestre;
	float promedio; 
	
	
}Alumno;


Alumno *crearAlumno(size_t);  //Aqui haras tu calloc es para crear nodo //Ordenar alumno necesito comparar matricula y comparar promedio 
void imprimirAlumno(void*);
int compararMatricula(void*,void*);  
int compararNombre(void*, void*); //
int compararSemestre(void*, void*); //
int compararCompararPromedio(void*, void*); //


#endif 