#include "frogger_lib.h"

int main(){

    int tastoPremuto;               /*VALORE DEL TASTO PREMUTO DALL'UTENTE PER EFFETTUARE SCELTE*/
    int checkFork;

    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI SUL PROGRESSO DEL GIOCATORE*/

    initscr();                     
    noecho();                       
    curs_set(0); 
    refresh();

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/

    while (tastoPremuto != QUIT)
    {
        initPlayerInfo(&playerInfo);
        
        stampaSfondo(gameBox, "benvenuto", NULL);    
        
        tastoPremuto = getch();   

        if(tastoPremuto == SPAZIO){  

            while (!checkPunteggio(playerInfo)){

                initSegnaliManche(&playerInfo.segnaliManche);
                
                gestoreProcessi(&playerInfo, infoWin, gameBox);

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