#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Lista.h>
#include "alumno.h"

/*typedef struct
{ 
	size_t mat; //Un entero sin signo (Matricula) 
	float prom; //
}Alumno	*///Comparar promedio, comparar matricula 
void registrarAlumno(Lista *lista);
void reordenarAlumnos(Lista *lista);
void buscarAlumno(Lista *lista);
void borrarAlumno(Lista *lista);


int main(void)
{	
		Lista lista = inicializarLista();
		lista.comparar = compararMatricula; 
		lista.orden = ASCENDENTE;
		int selector=0;
		int c; 
		
	do{
		
		//Inicializar Lista 
		
		
		system("cls");
		printf("\n Menu"); 
		printf("\n [1] Registrar Alumno"); 
		printf("\n [2] Desplegar Alumnos"); 
		printf("\n [3] Reordenar"); 
		printf("\n [4] Buscar Alumno"); 
		printf("\n [5] Borrar Alumno"); 
		printf("\n [6] Terminar Programa"); 
		printf("\n Selecciona una opcion: "); 
		scanf("%d",&selector);
		clear_buffer(); 
		
		switch(selector){ 
			case 1:
				registrarAlumno(&lista);
				break;
		
			case 2:
				imprimirLista(lista,imprimirAlumno);
				break;
			case 3:
				reordenarAlumnos(&lista);
				break;
				
			case 4: 
				buscarAlumno(&lista);
				break;
			case 5: 
				borrarAlumno(&lista);
				break;
			case 6:
				printf("\n Terminar Programa");
				break;
			
			default:
				printf("\n Opcion Invalida"); 
				
		}
		
		printf("\n Presiona ENTER para continuar");
		c=getchar();
		if(c!='\n')
		while((getchar())!='\n' && c!=EOF);
	
		}while(selector!=6); 
		
	return 0; 

}


void registrarAlumno(Lista *lista)
{
		printf("\n Registrar Alumno");
		size_t mat = 0;
		Alumno auxi;
		
		printf("\n Capturar matricula: ");
		scanf("%u",&mat);
		clear_buffer();
				
		auxi.matricula = mat;
				
				//Creamos el alumno 
		while(buscarDato(*lista,&auxi,compararMatricula) == 1){
					
			printf("\n Matricula ya existente");
			printf("\n Capturar matricula: ");
			scanf("%u",&mat);
			clear_buffer();
				
			auxi.matricula = mat;
					
		}
				//Validar 
		Alumno *nuevo = crearAlumno(mat); 
				
		insertarOrdenado(lista,nuevo);
		printf("\n Se ha Registrado al alumno");
		
	
	
}
void reordenarAlumnos(Lista *lista){
	
	int seleccion=0;
	printf("\n Reordenar");
	printf("\n [1] Matricula");
	printf("\n [2] Nombre");
	printf("\n [3] Semestres");
	printf("\n [4] Promedio");
	inputEntero("\n Selecciona un criterio: ",&seleccion);
	clear_buffer();
	
	int ordenamiento = 0;
	printf("\n Seleccionar Ordenamiento");
	printf("\n [1] Ascendente");
	printf("\n [2] Descendente");
	inputEntero("\n Selecciona el orden: ",&ordenamiento);
	clear_buffer();
	
	Orden nuevoOrden = ASCENDENTE;
	
	
	if(ordenamiento == 2) nuevoOrden = DESCENDENTE;
	
	//Reordenar 
	if(seleccion == 2) lista->comparar = compararNombre;
	else if(seleccion == 3) lista->comparar = compararSemestre; 
	else if(seleccion == 4) lista->comparar = compararCompararPromedio;
	else lista->comparar = compararMatricula;
	
	ordenarLista(lista, lista->comparar,nuevoOrden);
	printf("\n Lista reordenada");
	
	
}

void buscarAlumno(Lista *lista)
{
	int seleccion = 0;
	printf("\n Buscar Alumno");
	printf("\n [1] Matricula");
	printf("\n [2] Nombre");
	printf("\n [3] Semestre");
	printf("\n [4] Promedio");
	inputEntero("\n Seleccionar Busqueda: ",&seleccion);
	
	Alumno auxi;
	fn_comparar tempBuscar; 
	if(seleccion == 2){
		tempBuscar = compararNombre;
		inputCadena("\n Capturar nombre a buscar: ",auxi.nombre, MAX);
	}else if(seleccion == 3){
		tempBuscar = compararSemestre;
		inputEntero("\n Captura el semestre a buscar: ",&auxi.semestre);
		
	}else if(seleccion == 4){
		tempBuscar = compararCompararPromedio;
		inputFloat("\n Captura el promedio a buscar: ",&auxi.promedio);
		
	}else{
		tempBuscar = compararMatricula;
		printf("\n Captura la matricula a buscar: ");
		scanf("%u", &auxi.matricula);
		clear_buffer();
	}
	
	int encontrados = 0;
	Nodo *actual = lista->inicio;
	
	while(actual != NULL){
		
		if(tempBuscar(actual->dato, &auxi) == 0){
			if(encontrados == 0) 
				printf("\n Resultado: ");
			imprimirAlumno(actual->dato);
			printf("\n");
			encontrados = 1;
			
			
			
		}
		actual = actual->sig;
		
		
		
		
		
		
	}
	
	if(encontrados == 0)
		printf("\n No se encontro ningun alumno");
	
}

void borrarAlumno(Lista *lista)
{
	printf("\n Borrar Alumno");
	Alumno auxi;
	size_t matTemp = 0;
	
	printf("\n Capturar matricula a borrar: ");
	scanf("%u",&matTemp);
	clear_buffer();
	auxi.matricula = matTemp;
	
	eliminarDato(lista,&auxi,compararMatricula);
	printf("\n Proceso de borrado terminado");
	
}

