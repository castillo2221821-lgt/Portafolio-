#include <stdio.h>
#include <stdlib.h>
#include "Pila.h"
#include "Laberinto.h"

Pila* resolverLab(Laberinto lab, Coordenada origen, Coordenada destino);
void imprimirCamino(Pila *pila);

int main(void)
{
    Laberinto lab = crear_laberinto();
    Coordenada origen = {1,1};
    Coordenada destino = {25,24};
    unsigned int nuevasCoor = 0;

    printf("\n Coordenadas nuevas? 1:Si 0: No: ");
    scanf("%u", &nuevasCoor);

    if(nuevasCoor == 1)
    {
        printf("\n Captura Origen X: ");
        scanf("%d", &origen.x);
        printf(" Captura Origen Y: ");
        scanf("%d", &origen.y);
        printf("\n Captura Destino X: ");
        scanf("%d", &destino.x);
        printf(" Captura Destino Y: ");
        scanf("%d", &destino.y);
    }

    if(origen.x < 0 || origen.x >= REN || origen.y < 0 || origen.y >= COL ||
       destino.x < 0 || destino.x >= REN || destino.y < 0 || destino.y >= COL)
    {
        printf("\n Coordenadas ubicadas fuera del laberinto");
        liberarLaberinto(lab);
        return 1;
    }

    if(lab[origen.x][origen.y] == 'x' || lab[destino.x][destino.y] == 'x' ||
       compararCoordenada(&origen, &destino) == 1)
    {
        printf("\n El origen y destino deben ser diferentes y no pueden estar en una pared");
        liberarLaberinto(lab);
        return 1;
    }

    setOrigen(lab, origen);
    setDestino(lab, destino);

    Pila *pila = resolverLab(lab, origen, destino);

    if(pila != NULL)
    {
        if(!pilaVacia(*pila))
        {
            printf("\n Se encontro el camino de A hasta B.");
            printf("\n Coordenadas del camino %u:\n", pila->cant);
            imprimirCamino(pila);
        }
        else
        {
            printf("\n\n No se encontro un camino hasta B.\n");
        }
    }

    printf("\n\n Laberinto final:\n");
    imprimirLab(lab);
    printf("\n Terminar Programa");

    liberarLaberinto(lab);
    if(pila != NULL)
    {
        eliminarPila(pila, free);
        free(pila);
    }
    return 0;
}


Pila* resolverLab(Laberinto lab, Coordenada origen, Coordenada destino)
{
    Pila *pila = crearPila();
    if(pila == NULL)
        return NULL;

    *pila = inicializarPila(-1);
    Coordenada *punto = crearCoordenada(origen.x, origen.y);
    push(pila, punto);

    // Limpiar el Enter de la captura anterior
    int tecla;
    do
    {
        tecla = getchar();
    }
    while(tecla != '\n' && tecla != EOF);

    while(!pilaVacia(*pila))
    {
        punto = (Coordenada*)peek(*pila);

        system("cls");
        printf("\n Coordenada actual: [%d,%d]\n", punto->x, punto->y);

        imprimirLab(lab);
        printf("\n");

        if(compararCoordenada(punto, &destino) == 1)
            break;

        printf("\n Presiona Enter para continuar...");
        getchar();

        Movimientos mov = movimientosPosibles(lab, *punto);

        if(bloqueado(mov))
        {
            if(lab[punto->x][punto->y] != 'A')
                lab[punto->x][punto->y] = 'o';

            punto = (Coordenada*)pop(pila);
            free(punto);
        }
        else
        {
            int x = punto->x;
            int y = punto->y;

            if(mov.right == 1)
                y++;
            else if(mov.left == 1)
                y--;
            else if(mov.down == 1)
                x++;
            else if(mov.up == 1)
                x--;

            if(lab[x][y] == '*')
                lab[x][y] = '.';

            punto = crearCoordenada(x, y);
            push(pila, punto);
        }
    }
    return pila;
}


void imprimirCamino(Pila *pila)
{
    Pila auxiliar = inicializarPila(-1);

    while(!pilaVacia(*pila))
    {
        pushN(&auxiliar, popN(pila));
    }

    while(!pilaVacia(auxiliar))
    {
        imprimirCoordenada(peek(auxiliar));
        if(auxiliar.cant > 1)
            printf(" -> ");

        pushN(pila, popN(&auxiliar));
    }
    printf("\n");
}
