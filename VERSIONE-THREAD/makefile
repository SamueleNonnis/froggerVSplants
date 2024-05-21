a.out: main.o entita.o grafica.o movimenti.o logica.o
	gcc  entita.o grafica.o movimenti.o logica.o main.o -lncurses -lpthread

main.o: frogger_lib.h main.c 
	gcc -g -c main.c -o main.o -lncurses -lpthread

entita.o: frogger_lib.h entita.c
	gcc -g -c entita.c -o entita.o -lncurses -lpthread

grafica.o: frogger_lib.h grafica.c
	gcc -g -c grafica.c -o grafica.o -lncurses -lpthread

movimenti.o: frogger_lib.h movimenti.c
	gcc -g -c movimenti.c -o movimenti.o -lncurses -lpthread

logica.o: frogger_lib.h logica.c
	gcc -g -c logica.c -o logica.o -lncurses -lpthread

clean:
	rm a.out main.o entita.o grafica.o movimenti.o logica.o
