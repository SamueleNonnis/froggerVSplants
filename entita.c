#include"frogger_lib.h"


/**
 * @brief CALCOLA NUOVE COORDINATE DEL COCCODRILLO IN UNO DEI FLUSSI E LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 * @param flusso VALORE INTERO CHE IDENTIFICA IL FLUSSO (VARIA IN BASE AL PROCESSO CHE CHIAMA LA FUNZIONE)
 */
void coccodrillo(int *fd_coordinate, int *fd_segnali, int *fd_trasporto, int flusso){
    
    srand(getpid());                                                    /*INIZIALIZZA GENERATORE NUMERI RANDOM UTILIZZANDO IL PID COME SEED*/
    struct posizione pos_coccodrillo, tmp_rana;                                   /*STRUTTURA DATI CON LE COORDINATE DEL COCCODRILLO*/
    char idCoccodrillo[9];    
    bool animazione=false, immersione = false;
    int i, j;
    int timeout = (rand()%400)+200;
    int timeoutEffetti=100;

    initCoccodrillo(&pos_coccodrillo, flusso);        /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA LA DIREZIONE*/
    
    strcpy(idCoccodrillo, pos_coccodrillo.idOggetto);

    close(fd_segnali[1]);
    close(fd_trasporto[0]);                                            /*CHIUSURA DESCRITTORE DI LETTURA */
    close(fd_coordinate[0]);      
    write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));         /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
    
    struct segnali segnaliGioco;

    while(1) {
        read(fd_segnali[0],&segnaliGioco,sizeof(segnaliGioco));

        if(!animazione && !immersione){
            i=0;
            j=0;
            muoviCoccodrillo(&pos_coccodrillo);               /*MOVIMENTO DEL COCCODRILLO IN FUNZIONE DELLA DIREZIONE*/

            write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
            if(segnaliGioco.coccodrilloTrasporto==flusso){
                if(segnaliGioco.trasportoRana){
                    if(segnaliGioco.y_ranaSalita==pos_coccodrillo.y){
                        tmp_rana.x=pos_coccodrillo.x+PASSOX;
                        tmp_rana.y=pos_coccodrillo.y;
                        write(fd_trasporto[1],&tmp_rana,sizeof(tmp_rana));   
                    }
                } 
            }
        }
        


        if(pos_coccodrillo.tipo == 1)
            animazione = animazioneCoccodrilloBuono(i, &pos_coccodrillo, idCoccodrillo);
        else if(pos_coccodrillo.tipo == 2)
            immersione = animazioneCoccodrilloCattivo(j, &pos_coccodrillo, idCoccodrillo);   
        if(!animazione && !immersione){
            napms(timeout);       
        }
        else{
            i++;
            j++;
            /*if(segnaliGioco.coccodrilloTrasporto==flusso){
                if(segnaliGioco.trasportoRana){

                    tmp_rana.x=segnaliGioco.x_ranaSalita;
                    tmp_rana.y=segnaliGioco.y_ranaSalita;
                    write(fd_trasporto[1],&tmp_rana,sizeof(tmp_rana));  
                }
            }*/
            napms(timeoutEffetti);
        }    
        
        write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA NUOVE COORDINATE DELLA RANAE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void rana(int *fd_coordinate, int *fd_segnali, int *fd_trasporto, WINDOW *infoWin){

    int pid_proiettile;
    int tastoPremuto;
    int statusProiettile=0;
    struct posizione pos_rana, temp_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/   
    struct segnali segnaliGioco;            
    initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/

    close(fd_segnali[1]);
    close(fd_trasporto[1]);
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(fd_coordinate[1],&pos_rana,sizeof(pos_rana));                   /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/ 
    
    while(1) {
        read(fd_segnali[0],&segnaliGioco,sizeof(segnaliGioco));

        timeout(0.01);
        tastoPremuto = getch(); /* tasto scelto dall'utente*/
        spostaOggetto(&pos_rana, tastoPremuto);                                   /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        write(fd_coordinate[1],&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        
        
        
        if(segnaliGioco.trasportoRana && segnaliGioco.y_ranaSalita==pos_rana.y && segnaliGioco.x_ranaSalita==pos_rana.x){
            read(fd_trasporto[0],&temp_rana,sizeof(temp_rana));
                pos_rana.x=temp_rana.x;

        }
        
        
        waitpid(pid_proiettile, &statusProiettile, WNOHANG);
        if(tastoPremuto==SPAZIO && statusProiettile==0){
            pid_proiettile=fork();
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0){
                proiettile(fd_coordinate, fd_segnali, pos_rana, 0);
            }
            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                _exit(1);
            }
        }
          
  
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void proiettile(int *fd_coordinate, int *fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile){

    napms(intervalloProiettile);
    srand(getpid()); 
    struct posizione pos_proiettile;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    int timeout = (rand()%51)+100;   
                
    initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {
        if(pos_proiettile.y==-1){
            write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            exit(0);
        }

        if(strcmp(pos_proiettile.idOggetto, "proiettile-rana") == 0)
	        muoviSopra(&pos_proiettile);                                /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        else 
            muoviSotto(&pos_proiettile); 
        
        write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));   /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void pianta(int *fd_coordinate,int *fd_segnali, int id){

    srand(getpid());  
    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    int pid_proiettile, timeout = 300,statusProiettile=0;   
    int intervalloProiettile=(rand()%3501)+500;
    
    initPianta(&pos_pianta, id);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
    while(1) {

        waitpid(pid_proiettile, &statusProiettile, WNOHANG);
        if(statusProiettile==0){
            pid_proiettile=fork();
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0){
                proiettile(fd_coordinate, fd_segnali, pos_pianta, intervalloProiettile);
            }
            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                _exit(1);
            }
        }

        write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));   /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief GESTISCE LA VISUALIZZAZIONE DELLE ENTITA', RILEVA COLLISIONI, GESTISCE IL PUNTEGGIO,TEMPISTICHE E ALTRI ASPETTI GENERALI DEL GIOCO
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void frogger (int *fd_coordinate, int *fd_segnali, WINDOW *infoWin, WINDOW *gameBox){

    struct posizione valore_letto, posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/
    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI SUL PROGRESSO DEL GIOCATORE*/
    struct ranaInfo ranaInfo;                                       /*STRUTTURA DATI PER INFORMAZIONI SULLO SPOSTAMENTO DELLA RANA*/

    struct segnali segnaliGioco;

    initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
    initPlayerInfo(&playerInfo);                                    /*INIZIALIZZAZIONE INFORMAZIONI DELLA PARTITA*/
    initRanaInfo(&ranaInfo);                                        /*INIZIALIZZAZIONE INFORMAZIONI SUL MOVIMENTO DELLA RANA*/

    close(fd_segnali[0]);
    close(fd_coordinate[1]);                                          /*CHIUSURA DESCRITTORE DI SCRITTURA*/

    while(1) { 
        read(fd_coordinate[0],&valore_letto,sizeof(valore_letto));        /*LETTURA DA PIPE*/
        aggiornaPosizioni(valore_letto, posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/

        gestoreCollisioni(posizioni_entita, fd_segnali, &segnaliGioco);
        write(fd_segnali[1],&segnaliGioco,sizeof(struct segnali)); 


        stampaSfondo(gameBox, "areaGioco");                         /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
        stampaEntita(gameBox, posizioni_entita);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/
        //stampaInfo(infoWin, playerInfo);                          /*STAMPA INFORMAZIONI PARTITA SU FINESTRA ADEGUATA*/

        /*if (rilevaIngressoTana(posizioni_entita[0])!=0)
        {
            stampaSfondo(gameBox, "vittoria");
            napms(1500);
            _exit(1);
        }*/
        
        
        box(infoWin, 0, 0);                                         /*DISEGNA I BORDI DELLE FINESTRE*/                    
        box(gameBox, 0, 0);
        wrefresh(infoWin);                                          /*REFRESH DELLE FINESTRE*/
        wrefresh(gameBox);
    }   
}
