#include "Expresion.h"
#include <Pila.h>
#include <arbol.h>
#include <iostring.h>
#include <math.h>

int esLetra(char caracter)
{
    if((caracter >= 'A' && caracter <= 'Z') ||
       (caracter >= 'a' && caracter <= 'z'))
        return 1;

    return 0;
}

int esNumero(char caracter)
{
    return caracter >= '0' && caracter <= '9';
}

int esOperador(char caracter)
{
    return caracter == '+' || caracter == '-' ||
           caracter == '*' || caracter == '/' ||
           caracter == '^';
}

int prioridad(char operador)
{
    switch(operador)
    {
        case '^':
            return 3;

        case '*':
        case '/':
            return 2;

        case '+':
        case '-':
            return 1;
    }

    return 0;
}

void agregarPostfix(char *postfix, char *token)
{
    if(postfix[0] != '\0')
        strcat(postfix, " ");

    strcat(postfix, token);
}

int agregarVariable(Expresion *expresion, char nombre)
{
    int i;

    for(i = 0; i < expresion->cantVariables; i++)
    {
        if(expresion->variables[i].nombre == nombre)
            return 1;
    }

    if(expresion->cantVariables >= MAXVARIABLES)
        return 0;

    expresion->variables[expresion->cantVariables].nombre = nombre;
    expresion->variables[expresion->cantVariables].valor = 0;

    expresion->cantVariables++;

    return 1;
}

int convertirPostfix(Expresion *expresion)
{
    Pila pila = inicializarPila(-1);
    char token[64];
    char operador;
    int i = 0;
    int j;
    int esperaOperando = 1;
    int puntos;

    expresion->postfix[0] = '\0';

    while(expresion->infix[i] != '\0')
    {
        if(expresion->infix[i] == ' ' ||
           expresion->infix[i] == '\t')
        {
            i++;
            continue;
        }

        if(esLetra(expresion->infix[i]))
        {
            if(!esperaOperando)
                return 0;

            token[0] = expresion->infix[i];
            token[1] = '\0';

            if(!agregarVariable(expresion, expresion->infix[i]))
                return 0;

            agregarPostfix(expresion->postfix, token);

            esperaOperando = 0;
            i++;
        }

        else if(esNumero(expresion->infix[i]) ||
                expresion->infix[i] == '.')
        {
            if(!esperaOperando)
                return 0;

            j = 0;
            puntos = 0;

            while(esNumero(expresion->infix[i]) ||
                  expresion->infix[i] == '.')
            {
                if(expresion->infix[i] == '.')
                    puntos++;

                if(puntos > 1 || j >= 62)
                    return 0;

                token[j++] = expresion->infix[i++];
            }

            if(j == 0 || (j == 1 && token[0] == '.'))
                return 0;

            token[j] = '\0';

            agregarPostfix(expresion->postfix, token);

            esperaOperando = 0;
        }

        else if(expresion->infix[i] == '(')
        {
            if(!esperaOperando)
                return 0;

            push(&pila, &expresion->infix[i]);
            i++;
        }

        else if(expresion->infix[i] == ')')
        {
            if(esperaOperando || pilaVacia(pila))
                return 0;

            while(!pilaVacia(pila) &&
                  *(char*)peek(pila) != '(')
            {
                operador = *(char*)pop(&pila);

                token[0] = operador;
                token[1] = '\0';

                agregarPostfix(expresion->postfix, token);
            }

            if(pilaVacia(pila))
                return 0;

            pop(&pila);
            i++;
        }

        else if(esOperador(expresion->infix[i]))
        {
            if(esperaOperando)
                return 0;

            operador = expresion->infix[i];

            while(!pilaVacia(pila) &&
                  *(char*)peek(pila) != '(' &&
                  (prioridad(*(char*)peek(pila)) > prioridad(operador) ||
                  (prioridad(*(char*)peek(pila)) == prioridad(operador) &&
                   operador != '^')))
            {
                char aux = *(char*)pop(&pila);

                token[0] = aux;
                token[1] = '\0';

                agregarPostfix(expresion->postfix, token);
            }

            push(&pila, &expresion->infix[i]);

            esperaOperando = 1;
            i++;
        }

        else
        {
            eliminarPila(&pila, NULL);
            return 0;
        }
    }

    if(esperaOperando)
    {
        eliminarPila(&pila, NULL);
        return 0;
    }

    while(!pilaVacia(pila))
    {
        operador = *(char*)pop(&pila);

        if(operador == '(')
        {
            eliminarPila(&pila, NULL);
            return 0;
        }

        token[0] = operador;
        token[1] = '\0';

        agregarPostfix(expresion->postfix, token);
    }

    return 1;
}

Nodoa* crearArbolExpresion(char *postfix)
{
    Pila pila = inicializarPila(-1);
    Nodoa *nuevo;
    Nodoa *izquierdo;
    Nodoa *derecho;
    char copia[MAXPOSTFIX];
    char *token;
    char *dato;
    int cantidad = 0;

    strcpy(copia, postfix);

    token = strtok(copia, " ");

    while(token != NULL)
    {
        dato = malloc(strlen(token) + 1);

        if(dato == NULL)
            return NULL;

        strcpy(dato, token);

        nuevo = crearNodoa(dato);

        if(esOperador(token[0]) && token[1] == '\0')
        {
            if(pila.cant < 2)
            {
                free(dato);
                free(nuevo);
                return NULL;
            }

            derecho = pop(&pila);
            izquierdo = pop(&pila);

            nuevo->izq = izquierdo;
            nuevo->dch = derecho;
        }

        push(&pila, nuevo);

        cantidad++;
        token = strtok(NULL, " ");
    }

    if(cantidad == 0 || pila.cant != 1)
        return NULL;

    return pop(&pila);
}

int crearExpresion(Expresion *expresion, char *cadena)
{
    Expresion nueva = {0};

    if(cadena == NULL || expresion == NULL)
        return 0;

    if(!validarParentesis(cadena))
        return 0;

    strcpy(nueva.infix, cadena);

    if(!convertirPostfix(&nueva))
        return 0;

    nueva.raiz = crearArbolExpresion(nueva.postfix);

    if(nueva.raiz == NULL)
        return 0;

    liberarExpresion(expresion);
    *expresion = nueva;

    return 1;
}

void imprimirToken(void *dato)
{
    printf("%s", (char*)dato);
}

void imprimirExpresion(Expresion expresion)
{
    Arbol arbol = crearArbol(NULL);

    if(expresion.raiz == NULL)
    {
        printf("\n No hay una expresion capturada.\n");
        return;
    }

    arbol.raiz = expresion.raiz;

    printf("\n Expresion Infix: %s", expresion.infix);
    printf("\n Expresion Postfix: %s\n", expresion.postfix);

    printf("\n Arbol de expresion:\n");
    imprimirArbol(arbol, imprimirToken);

    printf("\n PREORDEN:");
    imprimirOrden(arbol, imprimirToken, PREORDEN);

    printf("\n ORDEN:");
    imprimirOrden(arbol, imprimirToken, ORDEN);

    printf("\n POSTORDEN:");
    imprimirOrden(arbol, imprimirToken, POSTORDEN);

    printf("\n");
}

void capturarVariables(Expresion *expresion)
{
    int i;

    for(i = 0; i < expresion->cantVariables; i++)
    {
        printf("\n Variable %c", expresion->variables[i].nombre);

        inputDouble(" = ", &expresion->variables[i].valor);
    }
}

double obtenerValor(Expresion expresion, char nombre)
{
    int i;

    for(i = 0; i < expresion.cantVariables; i++)
    {
        if(expresion.variables[i].nombre == nombre)
            return expresion.variables[i].valor;
    }

    return 0;
}

double evaluarNodo(Nodoa *nodo, Expresion expresion, int *valido)
{
    double izquierdo;
    double derecho;
    char *token;

    if(nodo == NULL)
    {
        *valido = 0;
        return 0;
    }

    token = (char*)nodo->dato;

    if(nodo->izq == NULL && nodo->dch == NULL)
    {
        if(esLetra(token[0]) && token[1] == '\0')
            return obtenerValor(expresion, token[0]);

        return atof(token);
    }

    izquierdo = evaluarNodo(nodo->izq, expresion, valido);
    derecho = evaluarNodo(nodo->dch, expresion, valido);

    if(!*valido)
        return 0;

    switch(token[0])
    {
        case '+':
            return izquierdo + derecho;

        case '-':
            return izquierdo - derecho;

        case '*':
            return izquierdo * derecho;

        case '/':
            if(derecho == 0)
            {
                *valido = 0;
                return 0;
            }

            return izquierdo / derecho;

        case '^':
            return pow(izquierdo, derecho);
    }

    *valido = 0;
    return 0;
}

int evaluarExpresion(Expresion expresion, double *resultado)
{
    int valido = 1;

    if(expresion.raiz == NULL)
        return 0;

    *resultado = evaluarNodo(expresion.raiz, expresion, &valido);

    return valido;
}

void liberarNodoExpresion(Nodoa *nodo)
{
    if(nodo == NULL)
        return;

    liberarNodoExpresion(nodo->izq);
    liberarNodoExpresion(nodo->dch);

    free(nodo->dato);
    free(nodo);
}

void liberarExpresion(Expresion *expresion)
{
    if(expresion == NULL)
        return;

    liberarNodoExpresion(expresion->raiz);

    expresion->raiz = NULL;
    expresion->cantVariables = 0;
    expresion->infix[0] = '\0';
    expresion->postfix[0] = '\0';
}