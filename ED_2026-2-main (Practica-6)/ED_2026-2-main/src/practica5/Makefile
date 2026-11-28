cflags = -Wall -Werror -std=c99 -O2
includes = -I ../iostring -I ../datastructures/nodo -I ../datastructures/lista -I ../datastructures/arbol
libs = -L ../../lib -lArbol -lLista -liostring
source = $(wildcard *.c) 
output = ../../bin/practica5

build :
	gcc $(cflags) $(source) -o $(output) $(includes) $(libs)
	@echo "Compilo Exitosamente!!!"
run:
	$(output)
rebuild:
	make -C ..\iostring
	make -C ..\datastructures\nodo
	make -C ..\datastructures\lista
	make -C ..\datastructures\arbol
	gcc $(cflags) $(source) -o $(output) $(includes) $(libs)
	@echo "Compilo Exitosamente!!!"