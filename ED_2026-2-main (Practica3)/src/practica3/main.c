#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <Pila.h>
#include <Cola.h>


int main(void)
{
	int opcion = 0;
	char cadena[100];
	
	do
	{
		printf("\n\n MENU");
		printf("\n [1] PALINDROMO");
		printf("\n [2] VERIFICACION DE PARENTESIS");
		printf("\n [3] TERMINAR");
		
		inputEntero("\n Escoge opcion: ", &opcion);
		
		switch(opcion)
		{
			case 1:
				inputCadena("\n Captura palabra o frase: ", cadena, 100);
				
				if(esPalindromo(cadena))
					printf("\n Es palindromo");
				else
					printf("\n No es palindromo");
				
				break;
				
			case 2:
				inputCadena("\n Captura cadena: ", cadena, 100);
				
				if(validarParentesis(cadena))
					printf("\n Cadena valida");
				else
					printf("\n Cadena invalida");
				
				break;
				
			case 3:
				printf("\n Terminar Programa");
				break;
				
			default:
				printf("\n Opcion invalida");
		}
		
	}while(opcion != 3);
	
	
	printf("\n FIN DE PROGRAMA \n\r");
	return 0;
}