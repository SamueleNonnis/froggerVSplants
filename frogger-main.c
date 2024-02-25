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
    fcntl(fd_segnali[0], F_SETFL, O_NONBLOCK);
    fcntl(fd_trasporto[0], F_SETFL, O_NONBLOCK);
    
    initscr();                     
    noecho();                       
    curs_set(0); 
    refresh();

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/

    while (1){
        stampaSfondo(gameBox, "benvenuto");    
        refresh();    
              
        tastoPremuto = getchar();   
                                              /* ATTENDE UNA SCELTA DELL'UTENTE*/
        if(tastoPremuto == QUIT){                                       /* UTENTE DECIDE DI TERMINARE IL GIOCO*/
            endwin();                                                   /* ELIMINA FINESTRE CREATE */
            exit(0);                                                  /* TERMINA IL PROGRAMMA */
        }

        else if(tastoPremuto == SPAZIO){                                /* UTENTE DECIDE DI INIZIARE UNA NUOVA PARTITA*/
    
            checkFork=fork();

            if (checkFork==0){

                for (int idPianta = 11; idPianta<14; idPianta++){
                    pid_pianta[idPianta-11] = fork();
                    if (pid_pianta[idPianta-11] == 0){
                        pianta(fd_giocoAttivo, fd_coordinate, fd_segnali, idPianta);
                    }

                }
                
                for (int flusso = 1; flusso<9; flusso++){
                    pid_coccodrilli[flusso-1] = fork();
                    if (pid_coccodrilli[flusso-1] == 0){
                        coccodrillo(fd_giocoAttivo, fd_coordinate, fd_segnali,fd_trasporto, flusso);
                    }

                }

                pid_rana=fork();
                if (pid_rana==0){
                    rana(fd_giocoAttivo, fd_coordinate, fd_segnali, fd_trasporto);
                }
            }
            else if (checkFork>0){
                frogger(fd_giocoAttivo, fd_coordinate, fd_segnali, infoWin, gameBox);
            }
        }
        wait(NULL);
   }
}


-----------------------------------------------------------------------------------------------------------------------------------
-----------------------------------------------------------------------------------------------------------------------------------
-----------------------------------------------------------------------------------------------------------------------------------
-----------------------------------------------------------------------------------------------------------------------------------
-----------------------------------------------------------------------------------------------------------------------------------
-----------------------------------------------------------------------------------------------------------------------------------
-----------------------------------------------------------------------------------------------------------------------------------



#include "frogger_lib.h"

int main(){

    int pid_rana;                   /*PID PROCESSO RANA*/
    int pid_frogger;                /*PID PROCESSO FROGGER*/    
    int pid_coccodrilli[8];         /*PID PROCESSI COCCODRILLO*/
    int pid_pianta[3];

    int tastoPremuto;               /*VALORE DEL TASTO PREMUTO DALL'UTENTE PER EFFETTUARE SCELTE*/
    int checkFork;

    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI SUL PROGRESSO DEL GIOCATORE*/
    

    initscr();                     
    noecho();                       
    curs_set(0); 
    refresh();

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/

    struct posizione tmp;//TEMPORANEO

    while (tastoPremuto != QUIT)
    {
        initRana(&tmp);//TEMPORANEO
        initPlayerInfo(&playerInfo);
        
        stampaSfondo(gameBox, "benvenuto");    
        
        tastoPremuto = getch();   

        if(tastoPremuto == SPAZIO){  

            while (!checkPunteggio(playerInfo)){

                initSegnaliManche(&playerInfo.segnaliManche);

                //^^ SIMULA I PROCESSI CHE COMUNICANO TRA LORO E CHE STAMPANO SU SCHERMO e che decrementano vite etc^^
                stampaInfo(infoWin, playerInfo);
                stampaSfondo(gameBox, "playGround"); 
                stampaSprite(gameBox, tmp);
                tmp.y-=3;
                playerInfo.segnaliManche.tempoScaduto=true;
                napms(700);
                //^^ SIMULA I PROCESSI CHE COMUNICANO TRA LORO E CHE STAMPANO SU SCHERMO ^^

                calcolaPunteggio(&playerInfo);
                graficaFineManche(infoWin, gameBox, playerInfo);
            }   

            /*QUANDO VITE TERMINATE, O TUTTE LE TANE CHIUSE, SI STAMPA IL PUNTEGGIO DI FINE PARTITA E IL GIOCO RIPARTE*/
            graficaFinePartita(gameBox, playerInfo);
        }                              
    }

    endwin();                                                   /* ELIMINA FINESTRE CREATE */
    exit(0);  
}