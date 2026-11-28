///main.c

#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include "Expresion.h"

int main(void)
{
    int opcion = 0;
    char cadena[MAXEXPRESION];
    double resultado;

    Expresion expresion = {0};

    do
    {
        printf("\n Menu");
        printf("\n [0] CAPTURAR EXPRESION");
        printf("\n [1] IMPRIMIR ARBOL DE EXPRESION");
        printf("\n [2] EVALUAR EXPRESION");
        printf("\n [3] TERMINAR PROGRAMA");

        inputEntero("\n Seleccione una opcion: ", &opcion);

        switch(opcion)
        {
            case 0:
                printf("\n Ingrese la expresion Infix: ");

                if(inputCadena("", cadena, MAXEXPRESION))
                {
                    if(crearExpresion(&expresion, cadena))
                    {
                        printf("\n Expresion capturada correctamente.\n");
                    }
                    else
                    {
                        printf("\n La expresion no es valida.\n");
                    }
                }
                break;

            case 1:
                imprimirExpresion(expresion);
                break;

            case 2:
                if(expresion.raiz == NULL)
                {
                    printf("\n Primero debe capturar una expresion.\n");
                }
                else
                {
                    capturarVariables(&expresion);

                    if(evaluarExpresion(expresion, &resultado))
                    {
                        printf("\n Resultado = %.4lf\n", resultado);
                    }
                    else
                    {
                        printf("\n No se pudo evaluar la expresion.");
                        printf("\n Revise si existe una division entre cero.\n");
                    }
                }
                break;

            case 3:
                liberarExpresion(&expresion);
                printf("\n Programa terminado.\n");
                break;

            default:
                printf("\n Opcion no valida.\n");
        }

    }while(opcion != 3);

    return 0;
}