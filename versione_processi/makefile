a.out: main.o processi.o entita.o grafica.o movimenti.o logica.o
	gcc  entita.o processi.o grafica.o movimenti.o logica.o main.o -lncurses

main.o: frogger_lib.h main.c 
	gcc -c main.c -o main.o -lncurses

processi.o: frogger_lib.h processi.c
	gcc -c processi.c -o processi.o -lncurses

entita.o: frogger_lib.h entita.c
	gcc -c entita.c -o entita.o -lncurses

grafica.o: frogger_lib.h grafica.c
	gcc -c grafica.c -o grafica.o -lncurses

movimenti.o: frogger_lib.h movimenti.c
	gcc -c movimenti.c -o movimenti.o -lncurses

logica.o: frogger_lib.h logica.c
	gcc -c logica.c -o logica.o -lncurses

clean:
	rm a.out main.o processi.o entita.o grafica.o movimenti.o logica.o
