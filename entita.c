#include"frogger_lib.h"


/**
 * @brief CALCOLA NUOVE COORDINATE DEL VEICOLO IN UNA DELLE CORSIA LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 * @param flusso VALORE INTERO CHE IDENTIFICA LA CORSIA (VARIA IN BASE AL PROCESSO CHE CHIAMA LA FUNZIONE)
 */
void autoStrada(int *filedes, int corsia){

    struct posizione pos_veicolo;                                   /*STRUTTURA DATI CON LE COORDINATE DEL VEICOLO*/
    int sensoMarcia = initVeicolo(&pos_veicolo, corsia);            /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA IL SENSO DI MARCIA*/
    int timeout = setTimeout(corsia, AUTOSTRADA);                   /*INIZIALIZZA VALORE TIMEOUT*/

    close(filedes[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_veicolo,sizeof(pos_veicolo));             /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {
        veicoliCorsia(&pos_veicolo, sensoMarcia);                   /*MOVIMENTO DEL VEICOLO IN FUNZIONE DEL SENSO DI MARCIA*/
        
        close(filedes[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_veicolo,sizeof(pos_veicolo));         /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief CALCOLA NUOVE COORDINATE DELL'ALBERO IN UNO DEI FLUSSI LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 * @param flusso VALORE INTERO CHE IDENTIFICA IL FLUSSO (VARIA IN BASE AL PROCESSO CHE CHIAMA LA FUNZIONE)
 */
void fiume(int *filedes, int flusso){

    struct posizione pos_albero;                                    /*STRUTTURA DATI CON LE COORDINATE DELL'ALBERO*/
    int sensoMarcia=initFlusso(&pos_albero,flusso);                 /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA IL SENSO DI MARCIA*/
    int timeout = setTimeout(flusso, FIUME);                        /*INIZIALIZZA VALORE TIMEOUT*/

    close(filedes[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_albero,sizeof(pos_albero));               /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        

    while(1) {
        sensoMarcia=alberiFlusso(&pos_albero, sensoMarcia);         /*MOVIMENTO DEL TRONCO E INVERSIONE DEL SENSO DI MARCIA (RIMBALZO)*/

        close(filedes[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_albero,sizeof(pos_albero));           /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA NUOVE COORDINATE DELLA RANAE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void rana(int *filedes){

    struct posizione pos_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/               
    initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/
    
    close(filedes[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_rana,sizeof(pos_rana));                   /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {
	    spostaOggetto(&pos_rana);                                   /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/

        close(filedes[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
    }
}


/**
 * @brief GESTISCE LA VISUALIZZAZIONE DELLE ENTITA', RILEVA COLLISIONI, GESTISCE IL PUNTEGGIO,TEMPISTICHE E ALTRI ASPETTI GENERALI DEL GIOCO
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void frogger (int *filedes){

    struct posizione valore_letto, posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/
    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI DELLA PARTITA*/
    int x_rana_trasportata=0, x_rana_letto=0, differenza=0, y_durante_modifiche=0, temp_x_alberi[3]={0,0,0}, temp_x=START_X_RANA;
    bool trasportata = false, destra=false, sinistra=false;
    
    initPlayerInfo(&playerInfo);                                    /*INIZIALIZZAZIONE INFORMAZIONI DELLA PARTITA*/

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/
    
    while(1) { 
        close(filedes[1]);                                          /*CHIUSURA DESCRITTORE DI SCRITTURA*/
        read(filedes[0],&valore_letto,sizeof(valore_letto));        /*LETTURA DA PIPE*/
        aggiornaPosizioni(valore_letto, posizioni_entita);          /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/
    
        if((posizioni_entita[0].x==temp_x+PASSOX) || (posizioni_entita[0].x==POS_MAX_DESTRA && differenza!=0)){
            destra=true;
        }
        else if((posizioni_entita[0].x==temp_x-PASSOX) || (posizioni_entita[0].x==POS_MAX_SINISTRA && differenza!=0)){
            sinistra=true;
        }

        temp_x=posizioni_entita[0].x;  

        if(trasportata && isSopraAlbero(posizioni_entita[4], posizioni_entita[0])==false) {
            differenza=x_rana_trasportata-posizioni_entita[0].x;
            posizioni_entita[0].x+=differenza;

            if(destra){
                muoviDestra(&posizioni_entita[0]);
                destra=false;
            }
            else if(sinistra){
                muoviSinistra(&posizioni_entita[0]);
                sinistra=false;
            }
            x_rana_trasportata = posizioni_entita[0].x;
        }
        if(trasportoAlbero(posizioni_entita, temp_x_alberi)){
            trasportata = true;
            x_rana_trasportata = posizioni_entita[0].x;
        }
        temp_x_alberi[0]=posizioni_entita[4].x;
        temp_x_alberi[1]=posizioni_entita[5].x;
        temp_x_alberi[2]=posizioni_entita[6].x;
        

        stampaAreaGioco(gameBox);                                   /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
        //stampaInfo(infoWin, playerInfo);                            /*STAMPA INFORMAZIONI PARTITA SU FINESTRA ADEGUATA*/
        debug(infoWin, posizioni_entita);
        stampaEntita(gameBox, posizioni_entita);                    /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/
        box(infoWin, 0, 0);                                         /*DISEGNA I BORDI DELLE FINESTRE*/                    
        box(gameBox, 0, 0);
        wrefresh(infoWin);                                          /*REFRESH DELLE FINESTRE*/
        wrefresh(infoWin);
    }   
}