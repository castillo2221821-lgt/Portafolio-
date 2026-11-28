#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>

int main(void)
{
	Arbol arbol = crearArbol(compararEnteros);
	int opcion = 0;

	do
	{
		
		printf("\n Menu");
		printf("\n [1] Insertar en Arbol");
		printf("\n [2]Eliminar dato en Arbol");
		printf("\n [3] Equilibrar el Arbol");
		printf("\n [4] Mostrar Arboles");
		printf("\n [5] Terminar programa");
		inputEntero("\n Seleccione una opcion: ", &opcion);

		switch (opcion)
		{
			case 1:
				insertarA(&arbol);
				break;
			case 2:
				eliminarA(&arbol);
				break;
			case 3:
				equilibrarA(&arbol);
				break;
			case 4:
				mostrarArboles(arbol);
				break;
			case 5:
				terminarPrograma(&arbol);
				break;
			default:
				printf("\n Opcion no valida.\n");
				break;
		}
	} while(opcion != 5);

	return 0;
}