#include "Laberinto.h"

Movimientos movimientosPosibles(Laberinto lab, Coordenada punto)
{
    Movimientos movimientos = {0,0,0,0};

    // apuntar hacia arriba
    if(punto.x > 0)
    {
        if(lab[punto.x-1][punto.y] == '*' || lab[punto.x-1][punto.y] == 'B')
            movimientos.up = 1;
    }

    // abajo
    if(punto.x < REN-1)
    {
        if(lab[punto.x+1][punto.y] == '*' || lab[punto.x+1][punto.y] == 'B')
            movimientos.down = 1;
    }

    // movere hacia la derecha
    if(punto.y < COL-1)
    {
        if(lab[punto.x][punto.y+1] == '*' || lab[punto.x][punto.y+1] == 'B')
            movimientos.right = 1;
    }

    // mover hacia la izquierda 
    if(punto.y > 0)
    {
        if(lab[punto.x][punto.y-1] == '*' || lab[punto.x][punto.y-1] == 'B')
            movimientos.left = 1;
    }
    return movimientos;
}

void imprimirMovimientos(Movimientos movimientos)
{
    printf("\n");
    if(movimientos.up == 1)
        printf(" ARRIBA");
    if(movimientos.down == 1)
        printf(" ABAJO");
    if(movimientos.right == 1)
        printf(" DERECHA");
    if(movimientos.left == 1)
        printf(" IZQUIERDA");
}

int bloqueado(Movimientos mov)
{
    return mov.up == 0 && mov.down == 0 && mov.left == 0 && mov.right == 0;
}
