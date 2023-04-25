a.out: frogger.o entita.o grafica.o movimenti.o logica.o
	gcc  entita.o grafica.o movimenti.o logica.o frogger.o -lncurses

frogger.o: frogger_lib.h frogger.c 
	gcc -c frogger.c -o frogger.o -lncurses

entita.o: frogger_lib.h entita.c
	gcc -c entita.c -o entita.o -lncurses

grafica.o: frogger_lib.h grafica.c
	gcc -c grafica.c -o grafica.o -lncurses

movimenti.o: frogger_lib.h movimenti.c
	gcc -c movimenti.c -o movimenti.o -lncurses

logica.o: frogger_lib.h logica.c
	gcc -c logica.c -o logica.o -lncurses

clean:
	rm a.out frogger.o entita.o grafica.o movimenti.o logica.o
