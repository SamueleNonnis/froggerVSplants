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
