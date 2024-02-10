#include"frogger_lib.h"


/**
 * @brief CALCOLA NUOVE COORDINATE DEL COCCODRILLO IN UNO DEI FLUSSI E LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 * @param flusso VALORE INTERO CHE IDENTIFICA IL FLUSSO (VARIA IN BASE AL PROCESSO CHE CHIAMA LA FUNZIONE)
 */
void coccodrillo(int *fd_coordinate, int flusso){
    
    srand(getpid());                                                    /*INIZIALIZZA GENERATORE NUMERI RANDOM UTILIZZANDO IL PID COME SEED*/
    struct posizione pos_coccodrillo;                                   /*STRUTTURA DATI CON LE COORDINATE DEL COCCODRILLO*/
    int direzione = initCoccodrillo(&pos_coccodrillo, flusso);        /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA LA DIREZIONE*/
    int timeout = (rand()%501)+100;                                       /*INIZIALIZZA VALORE TIMEOUT*/

    close(fd_coordinate[0]);                                                  /*CHIUSURA DESCRITTORE DI LETTURA */
    write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));         /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    char idCoccodrillo[9];    
    strcpy(idCoccodrillo, pos_coccodrillo.idOggetto);
    int i=0;
    bool effetto=false;
    while(1) {

        if(!effetto)
            coccodrilliFlusso(&pos_coccodrillo, direzione);               /*MOVIMENTO DEL COCCODRILLO IN FUNZIONE DELLA DIREZIONE*/
        
        
        close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
        write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
    

        if(direzione == 1 && pos_coccodrillo.x + LUNGHEZZA_COCCODRILLO+2 > X_PLAYGROUND)
        { 
            effetto=true;
            
            if(i==0 || i==2 || i==4 || i==6 || i==8)
                strcpy(pos_coccodrillo.idOggetto, "vuoto-coccodrillo");
            if(i==1 || i==3 || i==5 || i==7)
                strcpy(pos_coccodrillo.idOggetto, idCoccodrillo);
            if(i>8){
                pos_coccodrillo.x = -1;
                effetto=false;
                i=0;
                strcpy(pos_coccodrillo.idOggetto, idCoccodrillo);
                napms((rand()%1000)+100); /*ATTESA TEMPO CASUALE PRIMA DI RIGENERARE NUOVO COCCODRILLO*/
            }
            i++;
        }

        else if(direzione == 2 && pos_coccodrillo.x-1 <= START_X_FLUSSI)
        {
            effetto=true;
            
            if(i==0 || i==2 || i==4 || i==6 || i==8)
                strcpy(pos_coccodrillo.idOggetto, "vuoto-coccodrillo");
            if(i==1 || i==3 || i==5 || i==7)
                strcpy(pos_coccodrillo.idOggetto, idCoccodrillo);
            if(i>8){
                pos_coccodrillo.x = X_PLAYGROUND - LUNGHEZZA_COCCODRILLO+2;
                effetto=false;
                i=0;
                strcpy(pos_coccodrillo.idOggetto, idCoccodrillo);
                napms((rand()%1000)+100);
            }
            i++;
        }

        napms(timeout);                                                 /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA NUOVE COORDINATE DELLA RANAE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void rana(int *fd_coordinate, int *fd_proiettili){

    int pid_proiettile;
    int tastoPremuto;
    int statusProiettile=0;
    struct posizione pos_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/               
    initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/
    
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(fd_coordinate[1],&pos_rana,sizeof(pos_rana));                   /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
     

    while(1) {
        tastoPremuto = getch(); /* tasto scelto dall'utente*/
        
        waitpid(pid_proiettile, &statusProiettile, WNOHANG);
        if(tastoPremuto==SPAZIO && statusProiettile==0){
            pid_proiettile=fork();
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0){
                proiettile(fd_coordinate, pos_rana, 0);
            }
            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                _exit(1);
            }
        }
	    
        spostaOggetto(&pos_rana, tastoPremuto);                                   /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/

        close(fd_coordinate[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(fd_coordinate[1],&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void proiettile(int *fd_coordinate, struct posizione pos_oggettoPartenza, int intervalloProiettile){

    napms(intervalloProiettile);
    srand(getpid()); 
    struct posizione pos_proiettile;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    int timeout = (rand()%51)+100;   
                
    initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {
        if(pos_proiettile.y==-1){
            close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
            write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            exit(0);
        }

        if(strcmp(pos_proiettile.idOggetto, "proiettile-rana") == 0)
	        muoviSopra(&pos_proiettile);                                /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        else 
            muoviSotto(&pos_proiettile); 
        
        close(fd_coordinate[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));   /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void pianta(int *fd_coordinate, int id){

    srand(getpid());  
    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    int pid_proiettile, timeout = 300,statusProiettile=0;   
    int intervalloProiettile=(rand()%3501)+500;
    bool spara=true;
    
    initPianta(&pos_pianta, id);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {

        

        waitpid(pid_proiettile, &statusProiettile, WNOHANG);
        if(spara==TRUE && statusProiettile==0){
            pid_proiettile=fork();
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0){
                proiettile(fd_coordinate, pos_pianta, intervalloProiettile);
            }
            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                _exit(1);
            }
        }

        close(fd_coordinate[0]);                                          /*CHIUSURA DESCRITTORE DI LETTURA */
        write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));   /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief GESTISCE LA VISUALIZZAZIONE DELLE ENTITA', RILEVA COLLISIONI, GESTISCE IL PUNTEGGIO,TEMPISTICHE E ALTRI ASPETTI GENERALI DEL GIOCO
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void frogger (int *fd_coordinate, WINDOW *infoWin, WINDOW *gameBox){

    struct posizione valore_letto, posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/
    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI SUL PROGRESSO DEL GIOCATORE*/
    struct ranaInfo ranaInfo;                                       /*STRUTTURA DATI PER INFORMAZIONI SULLO SPOSTAMENTO DELLA RANA*/

    bool exit=false, sconfitta=false;


    initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
    initPlayerInfo(&playerInfo);                                    /*INIZIALIZZAZIONE INFORMAZIONI DELLA PARTITA*/
    initRanaInfo(&ranaInfo);                                        /*INIZIALIZZAZIONE INFORMAZIONI SUL MOVIMENTO DELLA RANA*/


    while(1) { 
        close(fd_coordinate[1]);                                          /*CHIUSURA DESCRITTORE DI SCRITTURA*/
        read(fd_coordinate[0],&valore_letto,sizeof(valore_letto));        /*LETTURA DA PIPE*/
        aggiornaPosizioni(valore_letto, posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/
        
       // movimentoRana(posizioni_entita, &ranaInfo, infoWin);        
        //mvwprintw(infoWin, 1, 36, "pos0x-[%d ]", posizioni_entita[0].x);
        //mvwprintw(infoWin, 2, 36, "pos0y-[%d ]", posizioni_entita[0].y);
        
        
        stampaSfondo(gameBox, "areaGioco");                         /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
        stampaEntita(gameBox, posizioni_entita);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/
        //stampaInfo(infoWin, playerInfo);                          /*STAMPA INFORMAZIONI PARTITA SU FINESTRA ADEGUATA*/

        if (rilevaIngressoTana(posizioni_entita[0])!=0)
        {
            stampaSfondo(gameBox, "vittoria");
            napms(1500);
            _exit(1);
        }
        
        
        box(infoWin, 0, 0);                                         /*DISEGNA I BORDI DELLE FINESTRE*/                    
        box(gameBox, 0, 0);
        wrefresh(infoWin);                                          /*REFRESH DELLE FINESTRE*/
        wrefresh(gameBox);
    }   
}
