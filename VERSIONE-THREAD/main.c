#include"frogger_lib.h"

int main(){

    int tastoPremuto;               //TASTO PREMUTO DALL'UTENTE
    
    initscr();     
    gameColors();
    noecho();                       
    curs_set(0); 
    refresh();

    infoWin=newwin(MAXY, MAXX, 0, 0);                       //FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO
    gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            //FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO

    while (tastoPremuto != QUIT)
    {
        initPlayerInfo();
        
        stampaSfondo("benvenuto", NULL);    
        
        tastoPremuto = getch();   

        if(tastoPremuto == SPAZIO){  

            while (!checkFinePartita()){

                initSegnaliManche();
                
                gestoreThread();

                calcolaPunteggio();

                graficaFineManche();
            }   

            //QUANDO VITE TERMINATE, O TUTTE LE TANE CHIUSE, SI STAMPA IL PUNTEGGIO DI FINE PARTITA E IL GIOCO RIPARTE
            graficaFinePartita();
        }                              
    }

    endwin();                                                 
    exit(0);  
}

