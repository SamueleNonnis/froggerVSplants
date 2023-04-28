#include"frogger_lib.h"


/**
 * @brief CALCOLA NUOVE COORDINATE DEGLI ALBERI LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void alberi(int *filedes){

    /*INIZIALIZZA LA STRUTTURA DATI CON LE COORDINATE INIZIALI DELLA RANA E L'ID DELLA SPRITE SECONDO ALBERO*/
    struct posizione pos_albero;
    pos_albero.idOggetto="secondoAlbero";  
    pos_albero.x=X_PLAYGROUND-LUNGHEZZA_ALBERO_L;
    pos_albero.y=START_Y_SECONDOALBERO;
    
    close(filedes[0]);                                    /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_albero,sizeof(pos_albero));     /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        

    while(1) {
	    muoviSinistra(&pos_albero);                         /*MODIFICA COORDINATE*/
        
        if(pos_albero.x-LUNGHEZZA_ALBERO_L+PASSOX < 0)
            pos_albero.x=X_PLAYGROUND-LUNGHEZZA_ALBERO_L;

        close(filedes[0]);                                /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_albero,sizeof(pos_albero)); /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        usleep(30000);
    }
}


/**
 * @brief CALCOLA NUOVE COORDINATE DELLE AUTOMOBILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void automobili(int *filedes){

    /*INIZIALIZZA LA STRUTTURA DATI CON LE COORDINATE INIZIALI DELLA RANA E L'ID DELLA SPRITE RANA*/
    struct posizione pos_auto;
    pos_auto.idOggetto="automobileDx";  
    pos_auto.x=START_X_AUTOMOBILE;
    pos_auto.y=START_Y_AUTOMOBILE;
    
    close(filedes[0]);                                    /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_auto,sizeof(pos_auto));         /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        

    while(1) {
	    muoviDestra(&pos_auto);                           /*MODIFICA COORDINATE*/
        
        if(pos_auto.x+LUNGHEZZA_AUTO-PASSOX > X_PLAYGROUND)
            pos_auto.x=START_X_AUTOMOBILE;

        close(filedes[0]);                                /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_auto,sizeof(pos_auto));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        usleep(50000);
    }
}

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
    pos_rana.x=START_X_RANA;
    pos_rana.y=START_Y_RANA;
    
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

    struct posizione valore_letto, posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/
    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI DELLA PARTITA*/
    initPlayerInfo(&playerInfo);                                    /*INIZIALIZZAZIONE INFORMAZIONI DELLA PARTITA*/

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/
    

    while(1) { 
        close(filedes[1]);                                          /*CHIUSURA DESCRITTORE DI SCRITTURA*/
        read(filedes[0],&valore_letto,sizeof(valore_letto));        /*LETTURA DA PIPE*/
        aggiornaPosizioni(valore_letto, posizioni_entita);          /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/
                                 
        stampaInfo(infoWin, playerInfo);                            /*STAMPA INFORMAZIONI PARTITA SU FINESTRA ADEGUATA*/
        stampaAreaGioco(gameBox);                                   /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
        stampaEntita(gameBox, posizioni_entita);
    }
}