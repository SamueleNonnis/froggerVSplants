a.out: frogger.o functions.o grafica.o
	gcc  functions.o grafica.o frogger.o -lncurses

frogger.o: frogger_lib.h frogger.c 
	gcc -c frogger.c -o frogger.o -lncurses

functions.o: frogger_lib.h functions.c
	gcc -c functions.c -o functions.o -lncurses

grafica.o: frogger_lib.h grafica.c
	gcc -c grafica.c -o grafica.o -lncurses

clean:
	rm a.out frogger.o functions.o grafica.o
