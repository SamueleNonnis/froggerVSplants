#include "frogger_lib.h"

int main(){

    int fd_giocoAttivo[2];
    int fd_coordinate[2];           /*DESCRITTORE PIPE PER COMUNICAZIONE COORDINATE*/
    int fd_segnali[2];           /*DESCRITTORE PIPE PER COMUNICAZIONE COORDINATE PROIETTILI*/
    int fd_trasporto[2];

    int pid_rana;                   /*PID PROCESSO RANA*/
    int pid_frogger;                /*PID PROCESSO FROGGER*/    
    int pid_coccodrilli[8];         /*PID PROCESSI COCCODRILLO*/
    int pid_pianta[3];

    int tastoPremuto;               /*VALORE DEL TASTO PREMUTO DALL'UTENTE PER EFFETTUARE SCELTE*/
    int checkFork;
    
    if(pipe(fd_giocoAttivo)<0 || pipe(fd_coordinate)<0 || pipe(fd_segnali)<0 || pipe(fd_trasporto)<0 ){
        perror("Errore nella creazione della pipe!");
        exit(0);
    }
    fcntl(fd_giocoAttivo[0], F_SETFL, O_NONBLOCK);
    
    initscr();                     
    noecho();                       
    curs_set(0);                   
    refresh();                    

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/

    while (1){
        erase();
        refresh();  
        stampaSfondo(gameBox, "benvenuto");                             /* STAMPA SCHERMATA DI BENVENUTO AL GIOCO*/
        
        tastoPremuto = getch();   
                                              /* ATTENDE UNA SCELTA DELL'UTENTE*/
        if(tastoPremuto == QUIT){                                       /* UTENTE DECIDE DI TERMINARE IL GIOCO*/
            endwin();                                                   /* ELIMINA FINESTRE CREATE */
            exit(0);                                                  /* TERMINA IL PROGRAMMA */
        }

        else if(tastoPremuto == SPAZIO){                                /* UTENTE DECIDE DI INIZIARE UNA NUOVA PARTITA*/
    
            checkFork=fork();

            if (checkFork==0){

                for (int idPianta = 11; idPianta<14; idPianta++){
                    pid_coccodrilli[idPianta-11] = fork();
                    if (pid_coccodrilli[idPianta-11] == 0)
                        pianta(fd_giocoAttivo, fd_coordinate, fd_segnali, idPianta);
                }

                for (int flusso = 1; flusso<9; flusso++){
                    pid_coccodrilli[flusso-1] = fork();
                    if (pid_coccodrilli[flusso-1] == 0)
                        coccodrillo(fd_giocoAttivo, fd_coordinate, fd_segnali,fd_trasporto, flusso);
                }

                pid_rana=fork();
                if (pid_rana==0)
                    rana(fd_giocoAttivo, fd_coordinate, fd_segnali, fd_trasporto);
            }
            else{
                frogger(fd_giocoAttivo, fd_coordinate, fd_segnali, infoWin, gameBox);
            }
        }

        wait(NULL);                    /*AGGIORNA LA FINESTRA*/
                                                                    
    }
}
