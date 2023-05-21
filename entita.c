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
    bool trasportato=true;
    int x_rana_trasportata=0,x_rana_stampare=0;
    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI DELLA PARTITA*/
    int spostamento=0, x_rana_iniziale=0, x_durante_modifiche=0;
    int temp_x_alberi[3]={0,0,0};

    initPlayerInfo(&playerInfo);                                    /*INIZIALIZZAZIONE INFORMAZIONI DELLA PARTITA*/

    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/
    
    while(1) { 
        close(filedes[1]);                                          /*CHIUSURA DESCRITTORE DI SCRITTURA*/
        read(filedes[0],&valore_letto,sizeof(valore_letto));        /*LETTURA DA PIPE*/
        aggiornaPosizioni(valore_letto, posizioni_entita);          /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/
        
        x_rana_iniziale=posizioni_entita[0].x;
        
        if(trasportoAlbero(posizioni_entita, temp_x_alberi)){
            x_durante_modifiche=x_rana_iniziale;
            x_rana_trasportata = posizioni_entita[0].x;
            x_rana_stampare = x_rana_trasportata;
        }
        else if(x_rana_iniziale>x_durante_modifiche && x_durante_modifiche!=0) {
            posizioni_entita[0].x=x_rana_stampare;
            //muoviDestra(&posizioni_entita[0]);
            x_rana_stampare=posizioni_entita[0].x;
                //x_durante_modifiche=x_rana_iniziale;
        }
        else if(x_rana_iniziale<x_durante_modifiche && x_durante_modifiche!=0){
            posizioni_entita[0].x=x_rana_stampare;
            //muoviSinistra(&posizioni_entita[0]);
            x_rana_stampare=posizioni_entita[0].x;
              //  x_durante_modifiche=x_rana_iniziale;
        }
        temp_x_alberi[0]=posizioni_entita[4].x;
        temp_x_alberi[1]=posizioni_entita[5].x;
        temp_x_alberi[2]=posizioni_entita[6].x;
        

        stampaAreaGioco(gameBox);                                   /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
        stampaInfo(infoWin, playerInfo);                            /*STAMPA INFORMAZIONI PARTITA SU FINESTRA ADEGUATA*/
        stampaEntita(gameBox, posizioni_entita);                    /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/

        box(infoWin, 0, 0);                                         /*DISEGNA I BORDI DELLE FINESTRE*/                    
        box(gameBox, 0, 0);
        wrefresh(infoWin);                                          /*REFRESH DELLE FINESTRE*/
        wrefresh(infoWin);
    }   
}