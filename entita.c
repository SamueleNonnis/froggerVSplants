#include"frogger_lib.h"


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA NUOVE COORDINATE DELLA RANA
 *        E LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void rana(int *filedes){

    /*INIZIALIZZA LA STRUTTURA DATI CON LE COORDINATE INIZIALI DELLA RANA E L'ID DELLA SPRITE RANA*/
    struct posizione pos_rana;
    pos_rana.idOggetto="ranaFerma";  
    pos_rana.x=MAXX/2;
    pos_rana.y=26;
    
    close(filedes[0]);                                    /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_rana,sizeof(pos_rana));         /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
    
    while(1) {
	    spostaOggetto(&pos_rana);                         /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        close(filedes[0]);                                /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_rana,sizeof(pos_rana));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
    }
}


/**
 * @brief GESTISCE LA VISUALIZZAZIONE DELLE ENTITA', RILEVA COLLISIONI, GESTISCE IL PUNTEGGIO,
 *        TEMPISTICHE E ALTRI ASPETTI GENERALI DEL GIOCO
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void frogger (int *filedes){

    struct posizione valore_letto;                                  /*STRUTTURA DATI PER LETTURA DATI PIPE*/
    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI DELLA PARTITA*/
    initPlayerInfo(&playerInfo);                                    /*INIZIALIZZAZIONE INFORMAZIONI DELLA PARTITA*/

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/
    
        
    while(1) { 
        close(filedes[1]);                                          /*CHIUSURA DESCRITTORE DI SCRITTURA*/
        read(filedes[0],&valore_letto,sizeof(valore_letto));        /*LETTURA DA PIPE*/
  
                                 
        stampaInfo(infoWin, playerInfo);                            /*STAMPA INFORMAZIONI PARTITA SU FINESTRA ADEGUATA*/
        stampaAreaGioco(gameBox);                                   /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
        stampaSprite(gameBox, valore_letto);                        /*STAMPA SPRITE SELEZIONATA (IN VALORE LETTO) SULL'AREA DI GIOCO*/
    }
}