#include"frogger_lib.h"


/**
 * @brief CALCOLA NUOVE COORDINATE DELL'AUTO NELLA PRIMA CORSIA LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void primaCorsia(int *filedes){

    /*INIZIALIZZA LA STRUTTURA DATI CON LE COORDINATE INIZIALI DEL VEICOLO E L'ID DELLA SPRITE*/
    struct posizione pos_veicolo;
    initVeicolo(&pos_veicolo, PRIMA_CORSIA);
    
    close(filedes[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_veicolo,sizeof(pos_veicolo));             /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {

        if(newManche == true){
            initVeicolo(&pos_veicolo, PRIMA_CORSIA);
            newManche = false;
        }

        veicoliCorsia(&pos_veicolo, sensoMarciaPrimaCorsia);

        close(filedes[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_veicolo,sizeof(pos_veicolo));         /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(150);
    }
}


/**
 * @brief CALCOLA NUOVE COORDINATE DELL'AUTO NELLA SECONDA CORSIA LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void secondaCorsia(int *filedes){

    /*INIZIALIZZA LA STRUTTURA DATI CON LE COORDINATE INIZIALI DEL VEICOLO E L'ID DELLA SPRITE*/
    struct posizione pos_veicolo;
    initVeicolo(&pos_veicolo, SECONDA_CORSIA);
    
    close(filedes[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_veicolo,sizeof(pos_veicolo));             /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {

        if(newManche == true){
            initVeicolo(&pos_veicolo,SECONDA_CORSIA);
            newManche = false;
        } 
        
        veicoliCorsia(&pos_veicolo, sensoMarciaSecondaCorsia);  

        close(filedes[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_veicolo,sizeof(pos_veicolo));         /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(130);
    }
}


/**
 * @brief CALCOLA NUOVE COORDINATE DELL'AUTO NELLA TERZA CORSIA LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param filedes FILE DESCRIPTOR PIPE
 */
void terzaCorsia(int *filedes){

    /*INIZIALIZZA LA STRUTTURA DATI CON LE COORDINATE INIZIALI DEL VEICOLO E L'ID DELLA SPRITE*/
    struct posizione pos_veicolo;
    initVeicolo(&pos_veicolo, TERZA_CORSIA);
    
    close(filedes[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(filedes[1],&pos_veicolo,sizeof(pos_veicolo));             /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {

        if(newManche == true){
            initVeicolo(&pos_veicolo,  TERZA_CORSIA);
            newManche = false;
        }
        
        veicoliCorsia(&pos_veicolo, sensoMarciaPrimaCorsia);
        
        close(filedes[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_veicolo,sizeof(pos_veicolo));         /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(110);
    }
}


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
        
        if(pos_albero.x <= 0){

            pos_albero.x=X_PLAYGROUND;
            
        }
        if(pos_albero.x <= X_PLAYGROUND && pos_albero.x >=X_PLAYGROUND-LUNGHEZZA_ALBERO_L){

            pos_albero.y=START_Y_SECONDOALBERO-1;
            
        }
        if(pos_albero.x < X_PLAYGROUND-LUNGHEZZA_ALBERO_L+PASSOX+6){

            pos_albero.y=START_Y_SECONDOALBERO;
            
        }

        close(filedes[0]);                                /*CHIUSURA DESCRITTORE DI LETTURA */
        write(filedes[1],&pos_albero,sizeof(pos_albero)); /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(150);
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
    
    newManche=true;
    while(1) { 
        close(filedes[1]);                                          /*CHIUSURA DESCRITTORE DI SCRITTURA*/
        read(filedes[0],&valore_letto,sizeof(valore_letto));        /*LETTURA DA PIPE*/
        aggiornaPosizioni(valore_letto, posizioni_entita);          /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/
                                 
        stampaAreaGioco(gameBox);                                   /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
        stampaInfo(infoWin, playerInfo);                            /*STAMPA INFORMAZIONI PARTITA SU FINESTRA ADEGUATA*/
        stampaEntita(gameBox, posizioni_entita);

        box(infoWin, 0, 0);
        box(gameBox, 0, 0);
        wrefresh(infoWin);
        wrefresh(infoWin);
    }   
}