#include"frogger_lib.h"

/** rileva la pressione dei tasti cursore,
 *  calcola le nuove coordinate del contadino e le comunica al processo padre
 *  per la visualizzazione.
 * @param filedes file descriptor della pipe
 */
void rana(int *filedes){

    struct posizione pos_rana;   
    pos_rana.idOggetto="ranaFerma";  
                                              /* inizializzo la struttura dati guardia e le sue coordinate*/
    pos_rana.x=MAXX/2;
    pos_rana.y=26;
    
    close(filedes[0]);                                              /* chiusura del descrittore di lettura */
    write(filedes[1],&pos_rana,sizeof(pos_rana));         /* scrivo sulla pipe le coordinate iniziali*/
    
    while(1) {
	      spostaOggetto(&pos_rana);                              /* invoco la funzione che modifica le coordinate*/
        close(filedes[0]);                                          /* chiusura del descrittore di lettura */
        write(filedes[1],&pos_rana,sizeof(pos_rana));     /* scrivo sulla pipe le coordinate aggiornate */
    }
}


/** si occupa di generare e mostrare le 3 trappole, nonché di visualizzare le altre entità
 *  di gioco (vespa e contadino), rilevando, identificando e gestendo
 *  opportunamente le eventuali collisioni tra i diversi oggetti;
 * @param filedes file descriptor della pipe
 */
void frogger (int *filedes){

    struct posizione valore_letto;
    struct gameInfo playerInfo;

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);  
    
    initPlayerInfo(&playerInfo);
        
    while(1) { 
        close(filedes[1]);                                          /* chiusura del descrittore di scrittura */
        read(filedes[0],&valore_letto,sizeof(valore_letto));        /* leggo dalla pipe */
  
                                 
        stampaInfo(infoWin, playerInfo);
        stampaAreaGioco(gameBox);  
        stampaSprite(gameBox, valore_letto.idOggetto, valore_letto.y, valore_letto.x); 
    }
}