#include "frogger_lib.h"

int main(){

    int pid_rana;                   /*PID PROCESSO RANA*/
    int pid_frogger;                /*PID PROCESSO FROGGER*/    
    int pid_coccodrilli[8];         /*PID PROCESSI COCCODRILLO*/
    int pid_pianta[3];

    int tastoPremuto;               /*VALORE DEL TASTO PREMUTO DALL'UTENTE PER EFFETTUARE SCELTE*/
    int checkFork;
    bool finePartita=false;

    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI SUL PROGRESSO DEL GIOCATORE*/
    

    initscr();                     
    noecho();                       
    curs_set(0); 
    refresh();

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/

    struct posizione tmp;

    while (tastoPremuto != QUIT)
    {
        initRana(&tmp);
        initPlayerInfo(&playerInfo);

        stampaSfondo(gameBox, "benvenuto");    
        
        tastoPremuto = getch();   

        if(tastoPremuto == SPAZIO){  

            while (!checkPunteggio(playerInfo)){

                //^^ SIMULA I PROCESSI CHE COMUNICANO TRA LORO E CHE STAMPANO SU SCHERMO e che decrementano vite etc^^
                stampaInfo(infoWin, playerInfo);
                stampaSfondo(gameBox, "playGround"); 
                stampaSprite(gameBox, tmp);
                //playerInfo.vite--;
                playerInfo.taneRimaste--;
                tmp.y-=3;
                //^^ SIMULA I PROCESSI CHE COMUNICANO TRA LORO E CHE STAMPANO SU SCHERMO ^^

                /*terminazione dei processi entitaà e gestione grafica ogni volta che termina una manche*/

                //SIMULA QUEL CHE AVVIENE DOPO LA TERMINAZIONE DI UNA MANCHE, OPPURE QUANDO VIENE PERSA UNA VITA, OPPURE QUANDO VIENE CHIUSA UNA TANA
                napms(500);

                stampaInfo(infoWin, playerInfo);
                stampaSfondo(gameBox, "sconfitta");    //"HAI PERSO UNA VITA" OPPYURE "TANA X CHIUSA"

                napms(500);
                clear();
                refresh(); 
                //SIMULA QUEL CHE AVVIENE DOPO LA TERMINAZIONE DI UNA MANCHE, OPPURE QUANDO VIENE PERSA UNA VITA, OPPURE QUANDO VIENE CHIUSA UNA TANA

            }   

            /*QUANDO VITE TERMINATE O TANE CHIUSE SI DA IL PUNTEGGIO DI FINE PARTITA E IL GIOCO RESTARTA*/
            if(playerInfo.vite<=0){
                stampaSfondo(gameBox, "sconfitta");    
                napms(600);
            }
            else{
                stampaSfondo(gameBox, "vittoria");    
                napms(600);
            }
        }                              /* UTENTE DECIDE DI INIZIARE UNA NUOVA PARTITA*/
    }

    endwin();                                                   /* ELIMINA FINESTRE CREATE */
    exit(0);  
}
