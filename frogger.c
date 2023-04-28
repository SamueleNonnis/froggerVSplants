#include "frogger_lib.h"

int main(){

    int filedes[2];         /*DESCRITTORE PIPE*/
    int pid_rana;           /*PID PROCESSO RANA*/ 
    int pid_automobili;     /*PID PROCESSO PER AUTOMOBILI*/ 
    int pid_alberi;         /*PID PROCESSO PER ALBERI*/    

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
    if(pid_rana > 0){
        pid_automobili=fork();
        //PADRE
        if(pid_automobili > 0){
            pid_alberi=fork();
            //PADRE
            if(pid_alberi > 0)
                frogger(filedes);

            //FIGLIO ALBERI
            else if(pid_alberi == 0)
                alberi(filedes);

            //ERRORE FORK FIGLIO ALBERI
            else if(pid_alberi < 0 ){
                perror("Errore nell'esecuzione della fork.");
                _exit(1);
            }
        }  

        //FIGLIO AUTOMOBILI
        else if(pid_automobili == 0)
            automobili(filedes);

        //ERRORE FORK FIGLIO AUTOMOBILI
        else if(pid_automobili < 0 ){
            perror("Errore nell'esecuzione della fork.");
            _exit(1);
        }
    }

    //FIGLIO RANA
    else if(pid_rana == 0)
        rana(filedes);

    //ERRORE FORK FIGLIO RANA
    else if(pid_rana < 0 ){
        perror("Errore nell'esecuzione della fork.");
        _exit(1);
    }

    kill(pid_rana,1);          /* TERMINATO IL PROCESSO RANA*/
    kill(pid_automobili,1);    /* TERMINATO IL PROCESSO AUTOMOBILI*/
    endwin();                  /* RIPRISTINA LO SCHERMO*/
    return 0;
}
