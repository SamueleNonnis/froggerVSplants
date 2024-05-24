#include"frogger_lib.h"

int main(){

    int tastoPremuto;                                               //CONTIENE IL VALORE DEL TASTO PREMUTO DALL'UTENTE
    
    initscr();                                                      //INIZIALIZZA SCHERMO NCURSES
    gameColors();                                                   //INIZIALIZZA COLORI
    noecho();                                                       //DISABILITA STAMPA CARATTERI INSERITI DA TASTIERA
    curs_set(0);                                                    //NASCONDE CURSORE
    refresh();                                                      //AGGIORNA SCHERMO

    infoWin=newwin(MAXY, MAXX, 0, 0);                               //CREA FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);                    //CREA FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO

    while (tastoPremuto != QUIT)                                    //CICLO FINO A QUANDO L'UTENTE PREME TASTO PER TERMINARE IL PROGRAMMA
    {
        initPlayerInfo();                                           //INIZIALIZZA STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI SUL GIOCATORE
        
        stampaSfondo("benvenuto", NULL);                            //STAMPA SPRITE PER LA SCHERMATA DI BENVENUTO
        
        tastoPremuto = getch();                                     //REGISTRA TASTO PREMUTO DALLÌ'UTENTE

        if(tastoPremuto == SPAZIO){                                 //SE L'UTENTE AVVIA UNA MANCHE

            //MASSIMO 5 CICLI (5 VITE, 5 TANE)
            while (!checkFinePartita()){                            //CICLO CON CHECK DELLE CONDIZIONI DI FINE PARTITA AD OGNI ITERAZIONE

                initSegnaliManche();                                //INIZIALIZZA I SEGNALI UTILIZZATI PER GESTIRE LO STATO DELLA MANCHE
                
                gestoreThread();                                    //PROCEDURA CHE AVVIA I THREAD ATTIVI DURANTE LA MANCHE (RANA, PIANTE, MANCHE CONTROL, TIMER)

                calcolaPunteggio();                                  //CALCOLA IL PUNTEGGIO DOPO LA FINE DI OGNI MANCHE

                graficaFineManche();                                //STAMPA LA SCHERMATA CHE MOSTRA L'ESITO DELLA MANCHE
            }   

            //QUANDO VITE TERMINATE, O TUTTE LE TANE CHIUSE, SI STAMPA IL PUNTEGGIO DI FINE PARTITA E IL GIOCO RIPARTE
            graficaFinePartita();
        }                              
    }
                                                                    //(UTENTE HA TERMINATO IL PROGRAMMA, TASTO Q PREMUTO)
    endwin();                                                       //CHIUSURA FINESTRA                                      
    exit(0);                                                        //TERMINO IL PROGRAMMA
}

