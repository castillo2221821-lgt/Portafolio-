#include "alumno.h"
#include <iostring.h>
//mingw32-make -C




Alumno *crearAlumno(size_t matricula){
	Alumno *nuevo = calloc(1,sizeof(Alumno)); //Creamos el nodo reservando en memoria 
	nuevo->matricula = matricula; 
	
	inputCadena("Captura nombre: ",nuevo->nombre,MAX);
	inputEntero("Captura semestre: ",&nuevo->semestre);
	inputFloat("Captura promedio: ",&nuevo->promedio);
	
	return nuevo;
}	//Aqui haras tu calloc es para crear nodo //Ordenar alumno necesito comparar matricula y comparar promedio 
void imprimirAlumno(void *a){
	Alumno alumno = *(Alumno*)a;
	printf("%8u |",alumno.matricula);
	printf("%-20s |",alumno.nombre);
	printf("%3d |",alumno.semestre);
	printf("%.2f |",alumno.promedio);
	
	
}
int compararMatricula(void *a,void *b){
	
	Alumno *al1 = (Alumno*)a;
	Alumno *al2 = (Alumno*)b;
	
	if(al1->matricula < al2->matricula)
		return -1;
	else if (al1->matricula > al2->matricula)
		return 1; 
	else return 0;
	
}
int compararNombre(void *a, void *b){
	Alumno *al1 = (Alumno*)a;
	Alumno *al2 = (Alumno*)b; 
	return strcmp(al1->nombre,al2->nombre);
}	//
int compararSemestre(void *a, void *b){
	Alumno *al1 = (Alumno*)a; 
	Alumno *al2 = (Alumno*)b;
	
	if(al1->semestre < al2->semestre)
		return -1;
	if(al1->semestre > al2->semestre)
		return 1;
	return 0;

}	//
int compararCompararPromedio(void *a, void *b){
	Alumno *al1 = (Alumno*)a;
	Alumno *al2 = (Alumno*)b;
	
	if(al1->promedio < al2->promedio) 
		return -1;
	if(al1->promedio > al2->promedio) 
		return 1;
	return 0;


}	//
