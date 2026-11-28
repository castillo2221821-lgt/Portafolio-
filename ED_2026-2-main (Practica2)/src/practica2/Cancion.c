#include "Cancion.h"


Canciones cargarCanciones(void)
{
	static Cancion biblioteca[] = 
	{
		(Cancion){"Despacito","Luis Fonsi",2017},
		(Cancion){"Gangnam Style","PSY",2012},
		(Cancion){"Fein","Travis Scott",2023},	
		(Cancion){"Geese","Magnolian",2023},	
		(Cancion){"Idle","Winslow House",2021},	
		(Cancion){"Nest","Hania Rani",2025},	
		(Cancion){"Mom","Low Roar",2025},	
		(Cancion){"Cliffhanger","Grimm Grimm",2025},	
		(Cancion){"Flower Man","Toby Fox",2026},	
		(Cancion){"Minus Sixty One","Woodkid",2026},		
		(Cancion){"Duet","Omori",2020},		
		(Cancion){"iPod Touch","Ninajirachi",2025},		
		(Cancion){"Shelter","Porter Robinson",2020},		
		(Cancion){"Changes","Joey Valence",2025},		
		(Cancion){"Almost Nothing","Silent Poets",2017},		
	};	
	static Canciones canciones;
	canciones.cancion = biblioteca;
	canciones.cant = sizeof(biblioteca)/sizeof(Cancion);
	return canciones;
}

void imprimirCanciones(Canciones canciones)
{
	
	printf("\n Canciones TOTAL:%d",(int)canciones.cant);
	for(int i = 0 ; i< canciones.cant; i++)
	{
		printf("\n[%d]",i);
		imprimirCancion(&canciones.cancion[i]);
	}
}

void imprimirCancion(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);
	printf("| %-20s ",cancion->autor);
	printf("| %hu ",cancion->release_date);
}
void imprimirNombre(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);	
}

void cambiarBucle(ListaD *reproduccion)
{
	if(!reproduccion->inicio)
	{
		printf("\n Lista de reproduccion vacia");
		return;
	}

	if(reproduccion->fin->sig == reproduccion->inicio)
	{
		reproduccion->fin->sig = NULL;
		reproduccion->inicio->ant = NULL;

		printf("\n Bucle DESACTIVADO");
	}
	else
	{
		reproduccion->fin->sig = reproduccion->inicio;
		reproduccion->inicio->ant = reproduccion->fin;

		printf("\n Bucle ACTIVADO");
	}
}

void anteriorCancion(ListaD reproduccion,int *actual)
{
	Nodod *aux;
	int i;

	if(!reproduccion.inicio)
	{
		printf("\n Lista de reproduccion vacia");
		return;
	}

	if(*actual < 0)
		*actual = 0;

	if(*actual > 0)
	{
		(*actual)--;
	}
	else
	{
		if(reproduccion.inicio->ant == reproduccion.fin)
			*actual = (int)reproduccion.cant-1;
		else
			printf("\n Ya estas en la primera cancion");
	}

	aux = reproduccion.inicio;

	for(i=0;i<*actual;i++)
		aux = aux->sig;

	printf("\n Cancion actual: ");
	imprimirCancion(aux->dato);
}

void siguienteCancion(ListaD reproduccion,int *actual)
{
	Nodod *aux;
	int i;

	if(!reproduccion.inicio)
	{
		printf("\n Lista de reproduccion vacia");
		return;
	}

	if(*actual < 0)
		*actual = 0;

	if(*actual < (int)reproduccion.cant-1)
	{
		(*actual)++;
	}
	else
	{
		if(reproduccion.fin->sig == reproduccion.inicio)
			*actual = 0;
		else
			printf("\n Ya estas en la ultima cancion");
	}

	aux = reproduccion.inicio;

	for(i=0;i<*actual;i++)
		aux = aux->sig;

	printf("\n Cancion actual: ");
	imprimirCancion(aux->dato);
}

void agregarCancion(ListaD *reproduccion,Canciones canciones,int *actual)
{
	int seleccion,posicion,i,circular;
	Nodod *aux;
	Nodod *nuevo;

	imprimirCanciones(canciones);

	printf("\n\n Selecciona una cancion: ");
	scanf("%d",&seleccion);
	clear_buffer();

	if(seleccion < 0 || seleccion >= (int)canciones.cant)
	{
		printf("\n Seleccion invalida");
		return;
	}

	printf("\n\n LISTA DE REPRODUCCION");

	if(!reproduccion->inicio)
		printf("\n Lista vacia");
	else
		imprimirListaIFD(*reproduccion,imprimirNombre);

	printf("\n\n Posicion para agregar [0 - %d]: ",(int)reproduccion->cant);
	scanf("%d",&posicion);
	clear_buffer();

	if(posicion < 0 || posicion > (int)reproduccion->cant)
	{
		printf("\n Posicion invalida");
		return;
	}

	circular = 0;

	if(reproduccion->inicio && reproduccion->fin->sig == reproduccion->inicio)
	{
		circular = 1;
		reproduccion->fin->sig = NULL;
		reproduccion->inicio->ant = NULL;
	}

	if(*actual >= 0 && posicion <= *actual)
		(*actual)++;

	if(posicion == 0)
	{
		insertarInicioD(reproduccion,&canciones.cancion[seleccion]);
	}
	else if(posicion == (int)reproduccion->cant)
	{
		insertarFinalD(reproduccion,&canciones.cancion[seleccion]);
	}
	else
	{
		nuevo = crearNodod(&canciones.cancion[seleccion]);

		aux = reproduccion->inicio;

		for(i=0;i<posicion;i++)
			aux = aux->sig;

		nuevo->sig = aux;
		nuevo->ant = aux->ant;

		aux->ant->sig = nuevo;
		aux->ant = nuevo;

		reproduccion->cant++;
	}

	if(circular)
	{
		reproduccion->fin->sig = reproduccion->inicio;
		reproduccion->inicio->ant = reproduccion->fin;
	}

	if(*actual == -1)
		*actual = 0;

	printf("\n Cancion agregada");
}

void mostrarListaReproduccion(ListaD reproduccion,int actual)
{
	Nodod *aux;
	int i;

	if(!reproduccion.inicio)
	{
		printf("\n Lista de reproduccion vacia");
		return;
	}

	aux = reproduccion.inicio;
	i = 0;

	printf("\n LISTA DE REPRODUCCION");

	do
	{
		printf("\n[%d] ",i);

		if(i == actual)
			printf("-> ");
		else
			printf("   ");

		imprimirCancion(aux->dato);

		aux = aux->sig;
		i++;

	}while(aux && aux != reproduccion.inicio);
}

void mostrarEstado(ListaD reproduccion, int actual){

	Nodod *aux;
	if(!reproduccion.inicio)
	{
		printf("Ninguna <<-- Ninguna -->> Ninguna");
		return;
	}

	aux = reproduccion.inicio;
	for(int i = 0;i<actual;i++){
		aux= aux->sig; 
		
	}
	

	printf("\n ");

    if(aux->ant)
        imprimirNombre(aux->ant->dato);
    else
        printf("Ninguna");

    printf(" <<-- ");

    imprimirNombre(aux->dato);

    printf(" -->> ");

    if(aux->sig)
        imprimirNombre(aux->sig->dato);
    else
        printf("Ninguna");

    printf("\n");
	
}
void quitarCancion(ListaD *reproduccion,int *actual)
{
	int seleccion,i,circular;
	Nodod *elim;
	Nodod *siguiente;

	if(!reproduccion->inicio)
	{
		printf("\n Lista de reproduccion vacia");
		return;
	}

	mostrarListaReproduccion(*reproduccion,*actual);

	printf("\n\n Selecciona la cancion que deseas eliminar: ");
	scanf("%d",&seleccion);
	clear_buffer();

	if(seleccion < 0 || seleccion >= (int)reproduccion->cant)
	{
		printf("\n Seleccion invalida");
		return;
	}

	circular = 0;

	if(reproduccion->fin->sig == reproduccion->inicio)
	{
		circular = 1;
		reproduccion->fin->sig = NULL;
		reproduccion->inicio->ant = NULL;
	}

	elim = reproduccion->inicio;

	for(i=0;i<seleccion;i++)
		elim = elim->sig;

	siguiente = elim->sig;

	if(seleccion < *actual)
	{
		(*actual)--;
	}
	else if(seleccion == *actual)
	{
		if(siguiente)
			*actual = seleccion;
		else if(circular && reproduccion->cant > 1)
			*actual = 0;
		else
			*actual = -1;
	}

	if(elim == reproduccion->inicio)
	{
		reproduccion->inicio = elim->sig;

		if(reproduccion->inicio)
			reproduccion->inicio->ant = NULL;
	}
	else
	{
		elim->ant->sig = elim->sig;
	}

	if(elim == reproduccion->fin)
	{
		reproduccion->fin = elim->ant;

		if(reproduccion->fin)
			reproduccion->fin->sig = NULL;
	}
	else
	{
		elim->sig->ant = elim->ant;
	}

	free(elim);

	reproduccion->cant--;

	if(reproduccion->cant == 0)
	{
		reproduccion->inicio = NULL;
		reproduccion->fin = NULL;
		*actual = -1;
	}
	else
	{
		if(*actual == -1)
			*actual = 0;

		if(circular)
		{
			reproduccion->fin->sig = reproduccion->inicio;
			reproduccion->inicio->ant = reproduccion->fin;
		}
	}

	printf("\n Cancion eliminada");
}

void reiniciarReproduccion(ListaD reproduccion,int *actual)
{
	if(!reproduccion.inicio)
	{
		printf("\n Lista de reproduccion vacia");
		return;
	}

	*actual = 0;

	printf("\n Reproduccion reiniciada");
	printf("\n Cancion actual: ");

	imprimirCancion(reproduccion.inicio->dato);
}


