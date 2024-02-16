#include"frogger_lib.h"


/**
 * 
 */
void coccodrillo(int *fd_coordinate, int *fd_segnali, int *fd_trasporto, int flusso){
    
    srand(getpid());                                                    /*INIZIALIZZA GENERATORE NUMERI RANDOM UTILIZZANDO IL PID COME SEED*/
    struct posizione pos_coccodrillo, tmp_rana;                                   /*STRUTTURA DATI CON LE COORDINATE DEL COCCODRILLO*/
    struct segnali segnaliGioco;
    int idCoccodrillo, i, j, timeout, timeoutEffetti;
    bool animazione, immersione;


    close(fd_segnali[1]);
    close(fd_trasporto[0]);                                            /*CHIUSURA DESCRITTORE DI LETTURA */
    close(fd_coordinate[0]);      

    while (1)
    {
        initCoccodrillo(&pos_coccodrillo, flusso);        /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA LA DIREZIONE*/
        initSegnali(&segnaliGioco);
        
        timeout = (rand()%400)+200;
        timeoutEffetti=100;
        animazione=false;
        immersione = false;
        idCoccodrillo=pos_coccodrillo.idOggetto;
    
        if(read(fd_segnali[0],&segnaliGioco,sizeof(segnaliGioco))>0){

            write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));         /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
    
            while(segnaliGioco.inGioco) {
                if(read(fd_segnali[0],&segnaliGioco,sizeof(segnaliGioco))>0){

                    write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));         /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/

                    if(!animazione && !immersione){
                        i=0;
                        j=0;
                        muoviCoccodrillo(&pos_coccodrillo);               /*MOVIMENTO DEL COCCODRILLO IN FUNZIONE DELLA DIREZIONE*/
                        write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

                        if(segnaliGioco.trasportoRana){
                            if(segnaliGioco.coccodrilloTrasporto==flusso){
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
                        immersione = animazioneCoccodrilloNemico(j, &pos_coccodrillo, idCoccodrillo);   
                    if(!animazione && !immersione){
                        napms(timeout);       
                    }
                    else{
                        i++;
                        j++;
                        if(segnaliGioco.coccodrilloTrasporto==flusso){
                            if(segnaliGioco.trasportoRana){

                                tmp_rana.x=segnaliGioco.x_ranaSalita;
                                tmp_rana.y=segnaliGioco.y_ranaSalita;
                                write(fd_trasporto[1],&tmp_rana,sizeof(tmp_rana));  
                            }
                        }
                        napms(timeoutEffetti);
                    }    
                }
            }
        }
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA NUOVE COORDINATE DELLA RANAE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void rana(int *fd_coordinate, int *fd_segnali, int *fd_trasporto, WINDOW *infoWin){

    struct posizione pos_rana, temp_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/   
    struct segnali segnaliGioco;            
    
    int pid_proiettile, tastoPremuto,statusProiettile;

    close(fd_segnali[1]);
    close(fd_trasporto[1]);
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    
    while (1){
        initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/
        initSegnali(&segnaliGioco);
        statusProiettile=0;

        if(read(fd_segnali[0],&segnaliGioco,sizeof(segnaliGioco))>0){

            write(fd_coordinate[1],&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

            while(segnaliGioco.inGioco) {
            
                if(read(fd_segnali[0],&segnaliGioco,sizeof(segnaliGioco))>0){
                
                    write(fd_coordinate[1],&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

                    timeout(0.01);
                    tastoPremuto = getch(); /* tasto scelto dall'utente*/
                    muoviRana(&pos_rana, tastoPremuto);                                   /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        
                    if(segnaliGioco.trasportoRana){
                        if(segnaliGioco.y_ranaSalita==pos_rana.y && segnaliGioco.x_ranaSalita==pos_rana.x){
                            if(read(fd_trasporto[0],&temp_rana,sizeof(temp_rana))>0)
                                pos_rana.x=temp_rana.x;
                        }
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
        }
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void proiettile(int *fd_coordinate, int *fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile){

    srand(getpid()); 
    struct posizione pos_proiettile;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    int timeout = (rand()%51)+100;   
                
    initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
        
    napms(intervalloProiettile);
    while(1) {
        if(pos_proiettile.y==-1){
            write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            _exit(0);
        }

        if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)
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
void pianta(int *fd_coordinate, int *fd_segnali, int id){

    srand(getpid());  
    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliGioco;
    int pid_proiettile, timeout, statusProiettile, intervalloProiettile;
    
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    close(fd_segnali[1]);  
    while(1){
        initPianta(&pos_pianta, id);                                /*INIZIALIZZA LA STRUTTURA DATI*/
        initSegnali(&segnaliGioco);
        timeout = 300;
        statusProiettile=0;
        intervalloProiettile=(rand()%3501)+500;
        
        if(read(fd_segnali[0],&segnaliGioco,sizeof(segnaliGioco))>0){

            write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
            while(segnaliGioco.inGioco) {
                
                if(read(fd_segnali[0],&segnaliGioco,sizeof(segnaliGioco))>0){
                
                    write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
        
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
        }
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
    struct segnali segnaliGioco;

    close(fd_segnali[0]);
    close(fd_coordinate[1]); 
    
        int totale=0;
    while(1){

        initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
        initPlayerInfo(&playerInfo);                                    /*INIZIALIZZAZIONE INFORMAZIONI DELLA PARTITA*/
        initSegnali(&segnaliGioco);

        segnaliGioco.inGioco=true;

        write(fd_segnali[1],&segnaliGioco,sizeof(segnaliGioco)); 

        while(segnaliGioco.inGioco){ 
        
            aggiornaPosizioni(fd_coordinate, posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/
        
            gestoreCollisioni(fd_segnali, posizioni_entita, &segnaliGioco);
        
            aggiornaGrafica(gameBox, infoWin, playerInfo, posizioni_entita);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/
        

            if (rilevaTana(posizioni_entita[0]))
            {
                totale++;
                stampaSfondo(gameBox, "vittoria");
                segnaliGioco.inGioco=false;
                
            }
            write(fd_segnali[1],&segnaliGioco,sizeof(segnaliGioco)); 
            
        }
        
        if(totale==500)
            _exit(1);
    }
}
