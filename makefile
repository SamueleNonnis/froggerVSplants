a.out: frogger.o functions.o
	gcc  functions.o frogger.o -lncurses

frogger.o: functions.h frogger.c 
	gcc -c frogger.c -lncurses -o frogger.o

functions.o: functions.h functions.c
	gcc -c functions.c -o functions.o

clean:
	rm a.out frogger.o functions.o
