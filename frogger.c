#include "frogger_lib.h"

int main(){

    int filedes[2];         /*DESCRITTORE PIPE*/
    int pid_rana;           /*PID PROCESSO RANA*/   

    initscr();              /*INIZIALIZZAZIONE SCHERMO*/
    noecho();               /*INIBISCE VISUALIZZAZIONE SU SCHERMO DEI TASTI PREMUTI*/
    //srand((int)time(0));    /*INIZIALIZZA GENERATORE NUMERI RANDOM*/
    curs_set(0);            /*INIBISCE VISUALIZZAZIONE DEL CURSORE*/
    refresh();

    //ERRORE PIPE
    if(pipe(filedes) == -1){
        perror("Errore nella creazione della pipe!");
        _exit(1);
    }

    pid_rana=fork();
    //PADRE
    if(pid_rana > 0)
        frogger(filedes);

    //FIGLIO RANA
    else if(pid_rana == 0)
        rana(filedes);

    //ERRORE FORK FIGLIO RANA
    else if(pid_rana < 0 ){
        perror("Errore nell'esecuzione della fork.");
        _exit(1);
    }

    kill(pid_rana,1);          /* viene terminato il processo rana*/
    endwin();                  /* si ripristina lo schermo*/
    return 0;
}
