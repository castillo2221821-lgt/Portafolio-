cflags = -Wall -Werror -std=c99 -O2 -c
includes = -I ../nodo -I ../lista -I ../../iostring
source = $(wildcard *.c)
source_o = $(wildcard *.o)
output = ../../../lib/libArbol.a

build :
	gcc $(cflags) $(source) $(includes)
	ar rcs $(output) $(source_o)
	@echo "Compilo Exitosamente!!!"