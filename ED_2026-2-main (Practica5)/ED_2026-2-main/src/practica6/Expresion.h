#ifndef EXPRESION_H
#define EXPRESION_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Nodo.h>

#define MAXEXPRESION 256
#define MAXPOSTFIX 1024
#define MAXVARIABLES 50

typedef struct
{
    char nombre;
    double valor;
} Variable;

typedef struct
{
    char infix[MAXEXPRESION];
    char postfix[MAXPOSTFIX];
    Nodoa *raiz;
    Variable variables[MAXVARIABLES];
    int cantVariables;
}Expresion;

int crearExpresion(Expresion *expresion, char *cadena);
void imprimirExpresion(Expresion expresion);
void capturarVariables(Expresion *expresion);
int evaluarExpresion(Expresion expresion, double *resultado);
void liberarExpresion(Expresion *expresion);

#endif