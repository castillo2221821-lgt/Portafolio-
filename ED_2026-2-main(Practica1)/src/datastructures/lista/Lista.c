#include "Lista.h"

Lista inicializarLista(void){
	return (Lista){.inicio=NULL,.fin=NULL,.cant=0,.orden=NINGUNO};
}
void insertarOrdenado(Lista *lista, void *dato){
	Nodo *nuevo = crearNodo(dato);
	Nodo *ant = NULL;
	Nodo *aux = lista->inicio;
	if(lista->inicio==NULL){
		lista->inicio = lista -> fin = nuevo;
		lista->cant++;
		return;
	}
	while(aux){
	int res = lista->comparar(dato,aux->dato);
	if(lista->orden == ASCENDENTE && res < 0){
		break;
	}
	else if(lista->orden == DESCENDENTE && res > 0){
		break;
	}
	ant = aux;
	aux = aux->sig;
}	
	//validaciones en casdo de que sean null
	
	if(ant == NULL){
		nuevo->sig = lista->inicio;
		lista->inicio = nuevo;
	}
	else if(aux == NULL){
		ant->sig = nuevo;
		lista->fin = nuevo;
	}
	else{
		ant ->sig = nuevo;
		nuevo->sig = aux;
	}
	//avanza
	lista->cant++;
	
}
void imprimirLista(Lista lista,fn_imprimir imprimir)
{
	Nodo *aux;
	if(!lista.inicio)
	{
		printf("\n Lista vacia");
		return;
	}	
	printf("[CANT %d]Lista:\n",lista.cant);
	aux = lista.inicio;
	while( aux )
	{
		imprimir(aux->dato);
		printf(" \n ");
		aux = aux->sig;
	}
}

void eliminarLista(Lista *lista,fn_free liberar)
{
	if( !lista->inicio) return;
	Nodo *aux;
	while( lista->inicio)
	{
		aux = lista->inicio;
		lista->inicio = lista->inicio->sig;
		liberar(aux->dato); //Liberamos el dato 
		free(aux); //Liberamos el nodo
	}
	lista->fin = lista->inicio;
	lista->cant = 0;
}

void insertarFinal(Lista *lista,void *dato)
{
	if(!lista->inicio)
	{
		lista->inicio = lista->fin = crearNodo(dato);
		lista->cant++;
		return;
	}
	lista->fin->sig = crearNodo(dato);
	lista->fin = lista->fin->sig;
	lista->cant++;
}

void eliminarDato(Lista *lista,void *dato,fn_comparar comparar)
{	
	if(!lista->inicio)
		return;
	
	for(Nodo *ant=NULL,*elim=lista->inicio ; elim ; ant = elim , elim = elim->sig)
	{
		if( comparar( dato , elim->dato ) == 0)
		{
			if( lista->inicio == elim)
				lista->inicio = elim->sig;
			else
				ant->sig = elim->sig;
			if( lista->fin == elim)
				lista->fin = ant;
			free(elim->dato); //Liberar el dato 
			free(elim);
			lista->cant--;
			return;
		}
	}	
}

int buscarDato(Lista lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio)
		return 0;
	while(lista.inicio)
	{
		if(comparar( dato, lista.inicio->dato ) == 0)
			return 1;
		lista.inicio = lista.inicio->sig;
	}
	
	return 0;
}


void ordenarLista(Lista *lista,fn_comparar comparar,Orden orden)
{
	lista->orden = orden;
	if(orden == NINGUNO)
		return;
	for( Nodo *i = lista->inicio ; i ; i = i->sig)
	{
		Nodo *cmp = i;
		for( Nodo *j = i->sig ; j ; j = j->sig)
		{
			if(orden == ASCENDENTE && comparar(cmp->dato,j->dato)>0)
				cmp = j;
			else if(orden == DESCENDENTE && comparar(cmp->dato,j->dato)<0)
				cmp = j;			
		}
		if(cmp!=i)
			swapNodo(i,cmp);
	}
}