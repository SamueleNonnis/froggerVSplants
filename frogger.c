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

    struct posizione tmp;
    initRana(&tmp);

    while (1)
    {
        initPlayerInfo(&playerInfo);

        stampaSfondo(gameBox, "benvenuto");    
        
        tastoPremuto = getch();   
        
        if(tastoPremuto == QUIT){                                       /* UTENTE DECIDE DI TERMINARE IL GIOCO*/
            endwin();                                                   /* ELIMINA FINESTRE CREATE */
            exit(0);                                                  /* TERMINA IL PROGRAMMA */
        }
        else if(tastoPremuto == SPAZIO){  

            while (playerInfo.vite>0){
                stampaInfo(infoWin, playerInfo);
                stampaSfondo(gameBox, "playGround"); 
                stampaSprite(gameBox, tmp);

                napms(300);

                stampaInfo(infoWin, playerInfo);
                stampaSfondo(gameBox, "sconfitta");    

                playerInfo.vite--;
                tmp.y-=3;

                napms(300);
                clear();
                refresh(); 
            }   

        }                              /* UTENTE DECIDE DI INIZIARE UNA NUOVA PARTITA*/
    }
}
