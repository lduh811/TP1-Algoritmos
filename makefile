CFLAGS = -g -Wall -Werror -std=c99 -pedantic -fno-extended-identifiers
LFLAGS = -lm -lSDL2 -lSDL2_image

all: angrybirds

angrybirds: main.o poligonos.o cuerpo_rigido.o objeto.o simulacion.o EJ3.o render.o juego.o
	gcc main.o poligonos.o cuerpo_rigido.o objeto.o simulacion.o EJ3.o render.o juego.o -o angrybirds $(LFLAGS)

main.o: main.c simulacion.h render.h juego.h EJ3.h
	gcc $(CFLAGS) -c main.c

poligonos.o: poligonos.c poligonos.h
	gcc $(CFLAGS) -c poligonos.c

cuerpo_rigido.o: cuerpo_rigido.c cuerpo_rigido.h poligonos.h
	gcc $(CFLAGS) -c cuerpo_rigido.c

objeto.o: objeto.c objeto.h cuerpo_rigido.h EJ3.h
	gcc $(CFLAGS) -c objeto.c

simulacion.o: simulacion.c simulacion.h objeto.h EJ3.h
	gcc $(CFLAGS) -c simulacion.c

EJ3.o: EJ3.c EJ3.h poligonos.h
	gcc $(CFLAGS) -c EJ3.c

render.o: render.c render.h simulacion.h
	gcc $(CFLAGS) -c render.c

juego.o: juego.c juego.h simulacion.h 
	gcc $(CFLAGS) -c juego.c

clean:
	rm -f *.o angrybirds