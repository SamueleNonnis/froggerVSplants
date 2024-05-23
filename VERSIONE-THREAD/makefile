a.out: main.o thread.o entita.o grafica.o movimenti.o logica.o
	gcc  entita.o thread.o grafica.o movimenti.o logica.o main.o -lncurses -lpthread

main.o: frogger_lib.h main.c 
	gcc -c main.c -o main.o -lncurses -lpthread

thread.o: frogger_lib.h thread.c
	gcc -c thread.c -o thread.o -lncurses

entita.o: frogger_lib.h entita.c
	gcc -c entita.c -o entita.o -lncurses -lpthread

grafica.o: frogger_lib.h grafica.c
	gcc -c grafica.c -o grafica.o -lncurses -lpthread

movimenti.o: frogger_lib.h movimenti.c
	gcc -c movimenti.c -o movimenti.o -lncurses -lpthread

logica.o: frogger_lib.h logica.c
	gcc -c logica.c -o logica.o -lncurses -lpthread

clean:
	rm a.out main.o thread.o entita.o grafica.o movimenti.o logica.o
