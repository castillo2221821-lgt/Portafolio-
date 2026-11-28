#include "ListaD.h"

ListaD inicializarListaD(void)
{
	return (ListaD){.inicio=NULL,.fin=NULL,.cant=0,.orden=NINGUNO,.comparar=NULL};
}
void insertarOrdenadoD(ListaD *lista,void *dato)
{
	if(!lista->inicio || lista->comparar(dato,lista->inicio->dato) < 0)
		insertarInicioD(lista,dato);
	else if( lista->comparar(dato,lista->fin->dato) > 0)
		insertarFinalD(lista,dato);
	else
	{
		Nodod *nuevo = crearNodod(dato);
		Nodod *q = lista->inicio;
		Nodod *p = q->sig;
		while( lista->comparar(dato,p->dato) > 0) 
		{
			q = p;
			p = p->sig;
		}
		q->sig = nuevo;
		nuevo->ant = q;
		nuevo->sig = p;
		p->ant = nuevo;
		lista->cant++;
	}	
}

void imprimirListaIFD(ListaD lista,fn_imprimir imprimir)
{
	Nodod *aux;
	if(!lista.inicio) 
		return;
	aux = lista.inicio;
	
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->sig;
	}while( aux && aux!= lista.inicio);
}
void imprimirListaFID(ListaD lista,fn_imprimir imprimir)
{
	Nodod *aux;
	if(!lista.inicio) 
		return;
	aux = lista.fin;
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->ant;
	}while( aux && aux!= lista.fin);
}





void eliminarListaD(ListaD *lista,fn_free liberar)
{
	Nodod *aux; 

	if(!lista->inicio)
		return;
	
	if(lista->fin->sig == lista->inicio)
	{
		lista->fin->sig = NULL;
		lista->inicio->ant = NULL;
	}
	
	while(lista->inicio)
	{
		aux = lista->inicio;
		lista->inicio = lista->inicio->sig;
		
		if(liberar)
			liberar(aux->dato);
		
		free(aux);
		
	}
	
	lista->fin = NULL;
	lista->cant = 0;
		
}	
		


void insertarInicioD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
		lista->inicio = lista->fin = nuevo;
	else
	{
		nuevo->sig = lista->inicio;
		lista->inicio->ant = nuevo;
		lista->inicio = nuevo;
	}
	lista->cant++;
}

void insertarFinalD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
		lista->inicio = lista->fin = nuevo;
	else
	{
		nuevo->ant = lista->fin;
		lista->fin->sig = nuevo;
		lista->fin = nuevo;
	}
	lista->cant++;
	
}
void eliminarDatoD(ListaD *lista,void *dato,fn_comparar comparar)
{

	int circular = 0;
	if(!lista->inicio)
		return; 
	
	if(lista->fin->sig == lista->inicio)
	{
		circular = 1;
		lista->fin->sig = NULL;
		lista->inicio->ant = NULL;
	}
	
	for(Nodod *elim = lista->inicio; elim ;elim = elim->sig)
	{
		if(comparar(dato,elim->dato) == 0 )
		{
			if(lista->inicio == elim)
				lista->inicio = elim->sig; 
			else 
				elim->ant->sig = elim->sig; 
			
			if(lista->fin == elim)
				lista->fin = elim->ant;
			else 
				elim->sig->ant = elim->ant; 
			free(elim);
			lista->cant--;
			
			if(lista->cant == 0)
			{
				lista->inicio = NULL;
				lista->fin = NULL;
			}
			else if(circular)
			{
				lista->fin->sig = lista->inicio;
				lista->inicio->ant = lista->fin;
			}
			return;
		}
	}
	if(circular)
	{
		lista->fin->sig = lista->inicio;
		lista->inicio->ant = lista->fin;
	}
}
		
int buscarDatoD(ListaD lista,void *dato,fn_comparar comparar)
{
	Nodod *aux;

	if(!lista.inicio)
		return 0;

	aux = lista.inicio;

	do
	{
		if(comparar(dato,aux->dato) == 0)
			return 1;

		aux = aux->sig;

	}while(aux && aux != lista.inicio);

	return 0;
}

void ordenarListaD(ListaD *lista,fn_comparar comparar,Orden orden)
{
	Nodod *i;
	Nodod *j;
	Nodod *cmp;
	int circular = 0;

	lista->comparar = comparar;
	lista->orden = orden;

	if(orden == NINGUNO)
		return;

	if(!lista->inicio)
		return;

	if(lista->fin->sig == lista->inicio)
	{
		circular = 1;
		lista->fin->sig = NULL;
		lista->inicio->ant = NULL;
	}

	for(i=lista->inicio;i;i=i->sig)
	{
		cmp = i;

		for(j=i->sig;j;j=j->sig)
		{
			if(orden == ASCENDENTE && comparar(cmp->dato,j->dato) > 0)
				cmp = j;
			else if(orden == DESCENDENTE && comparar(cmp->dato,j->dato) < 0)
				cmp = j;
		}

		if(cmp != i)
			swapNodod(i,cmp);
	}

	if(circular)
	{
		lista->fin->sig = lista->inicio;
		lista->inicio->ant = lista->fin;
	}
}

