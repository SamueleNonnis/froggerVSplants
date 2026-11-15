#include "frogger_lib.h"

int main(){

    /* ERR is the ncurses "no key read" value. The loop below tests this
       variable before getch() ever assigns it, so it must start at something
       that is not QUIT, or the game can exit before drawing anything. */
    int tastoPremuto = ERR;                                         //CONTIENE IL VALORE DEL TASTO PREMUTO DALL'UTENTE
    struct gameInfo playerInfo;                                     //STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI SUL GIOCATORE
    
    installaGestoreSegnali();                                       //ARMA LA CHIUSURA SU SIGINT E SIGTERM, PRIMA CHE NCURSES PRENDA IL TERMINALE
    initscr();                                                      //INIZIALIZZA SCHERMO NCURSES
    gameColors();                                                   //INIZIALIZZA COLORI
    noecho();                                                       //DISABILITA STAMPA CARATTERI INSERITI DA TASTIERA
    curs_set(0);                                                    //NASCONDE CURSORE
    refresh();                                                      //AGGIORNA SCHERMO

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       //CREA FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            //CREA FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO
    WINDOW *tastiera=newpad(1, 1);                                  //CREA IL PAD DA CUI LA RANA LEGGE I TASTI
    if (infoWin == NULL || gameBox == NULL || tastiera == NULL) {   //SENZA FINESTRE IL GIOCO NON SI VEDE
        endwin();
        perror("ERRORE CREAZIONE FINESTRE");
        exit(1);
    }

    while (tastoPremuto != QUIT)                                    //CICLO FINO A QUANDO L'UTENTE PREME TASTO PER TERMINARE IL PROGRAMMA
    {
        initPlayerInfo(&playerInfo);                                //INIZIALIZZA STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI SUL GIOCATORE
        
        ripristinaFinestre(infoWin, gameBox);                       //RIPORTA LE FINESTRE ALLA DIMENSIONE INIZIALE DOPO UN RIDIMENSIONAMENTO
        stampaSfondo(gameBox, "benvenuto", NULL);                   //STAMPA SPRITE PER LA SCHERMATA DI BENVENUTO
        
        /* Drop keys pressed during the end of game screen. Cannot fail after initscr. */
        (void)flushinp();
        tastoPremuto = getch();                                     //REGISTRA TASTO PREMUTO DALLÌ'UTENTE

        if(tastoPremuto == SPAZIO){                                 //SE L'UTENTE AVVIA UNA MANCHE

            //MASSIMO 5 CICLI (5 VITE, 5 TANE)
            while (!checkFinePartita(playerInfo)){                  //CICLO CON CHECK DELLE CONDIZIONI DI FINE PARTITA AD OGNI ITERAZIONE

                initSegnaliManche(&playerInfo.segnaliManche);       //INIZIALIZZA I SEGNALI UTILIZZATI PER GESTIRE LO STATO DELLA MANCHE
                
                /* Drop keys pressed while no frog was reading. Cannot fail after initscr. */
                (void)flushinp();
                gestoreProcessi(&playerInfo, infoWin, gameBox, tastiera);     //PROCEDURA CHE AVVIA I PROCESSI ATTIVI DURANTE LA MANCHE (RANA, PIANTE, MANCHE CONTROL, TIMER)

                calcolaViteETane(&playerInfo);                      //CALCOLA IL PUNTEGGIO DOPO LA FINE DI OGNI MANCHE

                graficaFineManche(infoWin, gameBox, playerInfo);    //STAMPA LA SCHERMATA CHE MOSTRA L'ESITO DELLA MANCHE
            }   

            //QUANDO VITE TERMINATE, O TUTTE LE TANE CHIUSE, SI STAMPA IL PUNTEGGIO DI FINE PARTITA E IL GIOCO RIPARTE
            graficaFinePartita(gameBox, playerInfo);
        }                              
    }
                                                                    //(UTENTE HA TERMINATO IL PROGRAMMA, TASTO Q PREMUTO)
    endwin();                                                       //CHIUSURA FINESTRA                                      
    exit(0);                                                        //TERMINO IL PROGRAMMA
}