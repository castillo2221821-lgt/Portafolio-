#include "arbol.h"
#include <iostring.h>

Arbol crearArbol(fn_comparar comparar)
{
	Arbol arbol;
	arbol.raiz = NULL;
	arbol.cant = 0;
	arbol.orden = ASCENDENTE;
	arbol.comparar = comparar;
	return arbol;
}

size_t alturaI(Arbol arbol)
{
	size_t max_altura = 0;
	
	if (!arbol.raiz)
		return max_altura;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			if (pila.cant > max_altura)
				max_altura = pila.cant;
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
			{
				actual = padre->dch;
			}
			else
			{
				ultimo_visitado = pop(&pila);
			}
		}
	}

	return max_altura;
}

size_t altura(Arbol arbol)
{
	return alturaI(arbol);
}

void insertarArbolO(Arbol *arbol, void *dato)
{
	if (arbol == NULL) return;

	Nodoa *nuevo = crearNodoa(dato);

	if (arbol->raiz == NULL) {
		arbol->raiz = nuevo;
		arbol->cant++;
		return;
	}

	Nodoa *actual = arbol->raiz;
	Nodoa *padre = NULL;

	while (actual != NULL) {
		padre = actual;
		if (arbol->comparar(dato, actual->dato) < 0) {
			actual = actual->izq;
		} else {
			actual = actual->dch;
		}
	}

	if (arbol->comparar(dato, padre->dato) < 0) {
		padre->izq = nuevo;
	} else {
		padre->dch = nuevo;
	}

	arbol->cant++;
}

void* buscarArbol(Arbol *arbol, void *dato)
{
	if (arbol == NULL || arbol->raiz == NULL) return NULL;

	Nodoa *actual = arbol->raiz;

	while (actual != NULL) {
		if (arbol->comparar(dato, actual->dato) < 0) {
			actual = actual->izq;
		} else if (arbol->comparar(dato, actual->dato) == 0) {
			return actual->dato;
		} else {
			actual = actual->dch;
		}
	}

	return NULL;
}

void eliminarDato(Arbol *arbol, void *dato)
{
	if (arbol == NULL || arbol->raiz == NULL) return;

	Nodoa *actual = arbol->raiz;
	Nodoa *padre = NULL;

	while (actual != NULL) {
		if (arbol->comparar(dato, actual->dato) == 0) {
			break;
		}
		padre = actual;
		if (arbol->comparar(dato, actual->dato) < 0) {
			actual = actual->izq;
		} else {
			actual = actual->dch;
		}
	}

	if (actual == NULL) return;

	if (actual->izq != NULL && actual->dch != NULL) {
		Nodoa *padreSucesor = actual;
		Nodoa *sucesor = actual->dch;

		while (sucesor->izq != NULL) {
			padreSucesor = sucesor;
			sucesor = sucesor->izq;
		}

		free(actual->dato);
		actual->dato = sucesor->dato;

		if (padreSucesor == actual) {
			padreSucesor->dch = sucesor->dch;
		} else {
			padreSucesor->izq = sucesor->dch;
		}

		free(sucesor);
	} 
	else {
		Nodoa *hijo = (actual->izq != NULL) ? actual->izq : actual->dch;

		if (padre == NULL) {
			arbol->raiz = hijo;
		} else if (padre->izq == actual) {
			padre->izq = hijo;
		} else {
			padre->dch = hijo;
		}

		free(actual->dato);
		free(actual);
	}

	arbol->cant--;
}

void preordenI(Arbol arbol, fn_imprimir imprimir)
{
	if (!arbol.raiz) return;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			printf(" ");
			imprimir(actual->dato);
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = pop(&pila);
		}
	}
}

void ordenI(Arbol arbol, fn_imprimir imprimir)
{
	if (!arbol.raiz) return;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			actual = pop(&pila);			
			printf(" ");
			imprimir(actual->dato);
			actual = actual->dch;
		}
	}
}

void inversoI(Arbol arbol, fn_imprimir imprimir)
{
	if (!arbol.raiz) return;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->dch;
		}
		else
		{
			actual = pop(&pila);
			printf(" ");
			imprimir(actual->dato);
			actual = actual->izq;
		}
	}
}

void postordenI(Arbol arbol, fn_imprimir imprimir)
{
	if (!arbol.raiz) return;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
			{
				printf(" ");
				imprimir(padre->dato);
				ultimo_visitado = pop(&pila);
			}
		}
	}
}

void imprimirOrden(Arbol arbol, fn_imprimir imprimir, int opcion)
{
	switch(opcion)
	{
		case PREORDEN: 
			preordenI(arbol, imprimir);
			break;
		case ORDEN: 
			ordenI(arbol, imprimir);
			break;
		case INVERSO: 
			inversoI(arbol, imprimir);
			break;
		case POSTORDEN: 
			postordenI(arbol, imprimir);
			break;
	}
}

void imprimir_arbol(Nodoa* nodo, int nivel, fn_imprimir imprimir)
{
	int i;
	if (nodo != NULL)
	{
		printf(" ");
		imprimir(nodo->dato);
		if (nodo->dch)
		{
			printf("\n");
			for (i = 0; i < nivel + 1; i++)
			{
				if (i == nivel)
					printf(" |____R ");
				else
					printf(" |      ");
			}
			imprimir_arbol(nodo->dch, nivel + 1, imprimir);
		}
		if (nodo->izq)
		{
			printf("\n");
			for (i = 0; i < nivel + 1; i++)
			{
				printf(" |      ");
			}
			printf("\n");
			for (i = 0; i < nivel + 1; i++)
			{
				if (i == nivel)
					printf(" |____L ");
				else
					printf(" |      ");
			}
			imprimir_arbol(nodo->izq, nivel + 1, imprimir);
		}
	}
}

void imprimirArbol(Arbol arbol, fn_imprimir imprimir)
{
	if (arbol.raiz == NULL) return;
	imprimir_arbol(arbol.raiz, 0, imprimir);
	printf("\n");
}

typedef struct {
	int i;
	int f;
} Rango;

void equilibrarArbol(Arbol *arbol, fn_imprimir imprimir)
{
	if (!arbol || !arbol->raiz) return;

	Arbol sub_izq = {arbol->raiz->izq, 0, ASCENDENTE, arbol->comparar};
	Arbol sub_dch = {arbol->raiz->dch, 0, ASCENDENTE, arbol->comparar};

	int hi = (int)alturaI(sub_izq);
	int hd = (int)alturaI(sub_dch);
	int B = hd - hi;

	printf("\n H_I = %d, H_D = %d", hi, hd);
	printf("\n Factor de equilibrio B = %d\n", B);

	if (B >= -1 && B <= 1)
	{
		printf(" El arbol ya esta equilibrado.\n");
		return;
	}

	void **arreglo = malloc(sizeof(void*) * arbol->cant);
	size_t count = 0;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol->raiz;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			actual = pop(&pila);
			arreglo[count++] = actual->dato;
			actual = actual->dch;
		}
	}

	Pila pila_lib = inicializarPila(-1);
	actual = arbol->raiz;
	Nodoa *ultimo = NULL;

	while (actual != NULL || !pilaVacia(pila_lib))
	{
		if (actual != NULL)
		{
			push(&pila_lib, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila_lib);
			if (padre->dch != NULL && ultimo != padre->dch)
			{
				actual = padre->dch;
			}
			else
			{
				ultimo = pop(&pila_lib);
				free(ultimo);
			}
		}
	}

	arbol->raiz = NULL;
	size_t total = arbol->cant;
	arbol->cant = 0;

	Pila pila_rangos = inicializarPila(-1);

	Rango *r_ini = malloc(sizeof(Rango));
	r_ini->i = 0;
	r_ini->f = (int)total - 1;
	push(&pila_rangos, r_ini);

	printf("\n Generar arreglo de insercion equilibrado:\n ");

	while (!pilaVacia(pila_rangos))
	{
		Rango *r = (Rango*)pop(&pila_rangos);
		int I = r->i;
		int F = r->f;
		free(r);

		if (I <= F)
		{
			int C = (I + F) / 2;

			insertarArbolO(arbol, arreglo[C]);

			if (imprimir) {
				imprimir(arreglo[C]);
				printf(" ");
			}

			int PDI = C + 1;
			int PDF = F;
			if (PDI <= PDF) {
				Rango *r_dch = malloc(sizeof(Rango));
				r_dch->i = PDI;
				r_dch->f = PDF;
				push(&pila_rangos, r_dch);
			}

			int PII = I;
			int PIF = C - 1;
			if (PII <= PIF) {
				Rango *r_izq = malloc(sizeof(Rango));
				r_izq->i = PII;
				r_izq->f = PIF;
				push(&pila_rangos, r_izq);
			}
		}
	}

	free(arreglo);
	printf("\n Arbol equilibrado correctamente.\n");
}

void liberarArbolPostordenI(Arbol *arbol, fn_free free_dato)
{
	if (!arbol || !arbol->raiz) return;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol->raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
			{
				actual = padre->dch;
			}
			else
			{
				ultimo_visitado = pop(&pila);
				if (free_dato && ultimo_visitado->dato)
				{
					free_dato(ultimo_visitado->dato);
				}
				free(ultimo_visitado);
			}
		}
	}

	arbol->raiz = NULL;
	arbol->cant = 0;
}


int* crearEntero(int num)
{
	int *dato = calloc(1, sizeof(int));
	if (dato) *dato = num;
	return dato;
}

void imprimir(void *dato)
{
	if (dato) printf("%d", *(int*)dato);
}

int compararEnteros(void *a, void *b)
{
	int valA = *(int*)a;
	int valB = *(int*)b;
	if (valA < valB) return -1;
	if (valA > valB) return 1;
	return 0;
}

void insertarA(Arbol *arbol)
{
	int num;
	if (inputEntero("\n Ingrese valor entero a insertar: ", &num)) {
		int *nuevo = crearEntero(num);
		insertarArbolO(arbol, nuevo);
		printf(" Elemento %d insertado.\n", num);
	}
}

void eliminarA(Arbol *arbol)
{
	int num;
	if (!arbol->raiz) {
		printf("\n El arbol esta vacio.\n");
		return;
	}
	if (inputEntero("\n Ingrese valor entero a eliminar: ", &num)) {
		if (buscarArbol(arbol, &num) != NULL) {
			eliminarDato(arbol, &num);
			printf(" Elemento %d eliminado y arbol reestructurado.\n", num);
		} else {
			printf(" El elemento %d no existe en el arbol.\n", num);
		}
	}
}

void equilibrarA(Arbol *arbol)
{
	if (!arbol->raiz) {
		printf("\n El arbol esta vacio.\n");
		return;
	}
	equilibrarArbol(arbol, imprimir);
}

void mostrarArboles(Arbol arbol)
{
	if (!arbol.raiz) {
		printf("\n El arbol esta vacio.\n");
		return;
	}
	printf("\n Arbol\n");
	imprimirArbol(arbol, imprimir);

	printf("\n PREORDEN :");
	imprimirOrden(arbol, imprimir, PREORDEN);
	printf("\n ORDEN    :");
	imprimirOrden(arbol, imprimir, ORDEN);
	printf("\n POSTORDEN:");
	imprimirOrden(arbol, imprimir, POSTORDEN);
	printf("\n ALTURA   : %d\n", (int)alturaI(arbol));
}

void terminarPrograma(Arbol *arbol)
{
	printf("\n Liberando memoria del arbol en POSTORDEN...\n");
	liberarArbolPostordenI(arbol, free);
	printf("\n FIN DE PROGRAMA\n\n");
}