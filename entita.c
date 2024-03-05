#include"frogger_lib.h"


/**
 * @brief 
 * 
 * @param w_fd_coordinate 
 * @param w_fd_trasporto 
 * @param r_fd_giocoAttivo 
 * @param r_fd_segnali 
 * @param flusso 
 */
void coccodrillo(int w_fd_coordinate, int w_fd_trasporto, int r_fd_giocoAttivo, int r_fd_segnali, int flusso){
    
    srand(getpid()+flusso);                                                    /*INIZIALIZZA GENERATORE NUMERI RANDOM UTILIZZANDO IL PID COME SEED*/
    struct posizione pos_coccodrillo, tmp_rana;                                   /*STRUTTURA DATI CON LE COORDINATE DEL COCCODRILLO*/
    struct segnali segnaliCollisioni;
    int i, j, timeout = (rand()%MAX_PRINT_TIME_C)+MIN_PRINT_TIME_C;
    bool animazione=false, immersione=false, giocoAttivo=true;

    initCoccodrillo(&pos_coccodrillo, flusso);        /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA LA DIREZIONE*/
    initSegnaliCollisioni(&segnaliCollisioni);
        
    int idCoccodrillo=pos_coccodrillo.idOggetto;
        
    write(w_fd_coordinate,&pos_coccodrillo,sizeof(pos_coccodrillo));         /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
    
    while(giocoAttivo) {
        read(r_fd_giocoAttivo,&giocoAttivo,sizeof(giocoAttivo));
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));
            
        if(!animazione && !immersione){
            i=0;
            j=0;
            muoviCoccodrillo(&pos_coccodrillo);               /*MOVIMENTO DEL COCCODRILLO IN FUNZIONE DELLA DIREZIONE*/
            
            if(segnaliCollisioni.nemicoColpito==flusso && segnaliCollisioni.convertiNemico)
            {
                pos_coccodrillo.tipo=BUONO;
                if(pos_coccodrillo.direzione==VERSO_DESTRA)
                    pos_coccodrillo.idOggetto=ID_BUONO_DX;
                else
                    pos_coccodrillo.idOggetto=ID_BUONO_SX;
                    
                idCoccodrillo=pos_coccodrillo.idOggetto;
            }

            if(segnaliCollisioni.idCoccodrilloTrasportoRana ==flusso){
                    if(segnaliCollisioni.y_ranaSalita==pos_coccodrillo.y){
                        if(pos_coccodrillo.direzione==VERSO_DESTRA)
                            tmp_rana.x=segnaliCollisioni.x_ranaSalita+PASSOX;
                        else
                            tmp_rana.x=segnaliCollisioni.x_ranaSalita-PASSOX;
                        
                        write(w_fd_trasporto,&tmp_rana,sizeof(tmp_rana));   
                    }
                } 
        }
        
        if(pos_coccodrillo.tipo == BUONO)
            animazione = animazioneCoccodrilloBuono(i, &pos_coccodrillo, &idCoccodrillo);
        else
            immersione = animazioneCoccodrilloNemico(j, &pos_coccodrillo, &idCoccodrillo);   
        if(!animazione && !immersione){
            napms(timeout);       
        }
        else{
            i++;
            j++;
            /*if(segnaliCollisioni.idCoccodrilloTrasportoRana ==flusso){
                    if(segnaliCollisioni.y_ranaSalita!=pos_coccodrillo.y){
                        tmp_rana.x=segnaliCollisioni.x_ranaSalita;
                        
                       // write(w_fd_trasporto,&tmp_rana,sizeof(tmp_rana));   
                    }
                } */
            napms(TIMEOUT_EFFETTO_COCCODRILLO);
        }    
        
        write(w_fd_coordinate,&pos_coccodrillo,sizeof(pos_coccodrillo));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/          
    }
    exit(0);
}


/**
 * @brief 
 * 
 * @param w_fd_coordinate 
 * @param r_fd_giocoAttivo 
 * @param r_fd_segnali 
 * @param r_fd_trasporto 
 */
void rana(int w_fd_coordinate, int r_fd_giocoAttivo, int r_fd_segnali, int r_fd_trasporto){

    struct posizione pos_rana, temp_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/   
    struct segnali segnaliCollisioni;            
    
    int pid_proiettile, tastoPremuto, statusProiettile=0;
    bool giocoAttivo=true;

    initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/
    initRana(&temp_rana);
    initSegnaliCollisioni(&segnaliCollisioni);
    
    write(w_fd_coordinate,&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

    while(giocoAttivo) {
        read(r_fd_giocoAttivo,&giocoAttivo,sizeof(giocoAttivo));
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));

        if(segnaliCollisioni.idCoccodrilloTrasportoRana>0){
            if(segnaliCollisioni.y_ranaSalita==pos_rana.y && segnaliCollisioni.x_ranaSalita==pos_rana.x){
                if(read(r_fd_trasporto,&temp_rana,sizeof(temp_rana))>0)
                    pos_rana.x=temp_rana.x;
            }
        } 

        timeout(1);
        tastoPremuto = getch(); /* tasto scelto dall'utente*/
        muoviRana(&pos_rana, tastoPremuto);                                   /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        write(w_fd_coordinate,&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

        waitpid(pid_proiettile, &statusProiettile, WNOHANG);
        if(tastoPremuto==SPAZIO && statusProiettile==0){
            pid_proiettile=fork();
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0)
                proiettile(w_fd_coordinate, r_fd_segnali, pos_rana, 0);

            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                    perror("Errore nell'esecuzione della fork.");
                    exit(0);
            }
        }                                           /*INIZIALIZZA LA STRUTTURA DATI*/
    }
    exit(0);   
}


/**
 * @brief 
 * 
 * @param w_fd_coordinate 
 * @param r_fd_segnali 
 * @param pos_oggettoPartenza 
 * @param intervalloProiettile 
 */
void proiettile(int w_fd_coordinate, int r_fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile){

    srand(getpid()); 
    struct posizione pos_proiettile;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliCollisioni;            
    
    int timeout = (rand()%MIN_PRINT_TIME_P)+MAX_PRINT_TIME_P;   
    initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/
            
    if(pos_proiettile.idOggetto!=ID_RANA)
        napms(intervalloProiettile);
    
    while(1) {
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));

        if((pos_proiettile.y==HIDE) || (segnaliCollisioni.disattivaProiettileRana && pos_proiettile.idOggetto==ID_PROIETTILE_RANA) || (segnaliCollisioni.idProiettilePianta == pos_proiettile.idOggetto)){
            pos_proiettile.y=HIDE;
            write(w_fd_coordinate,&pos_proiettile,sizeof(pos_proiettile));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            exit(0);
        }

        else if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)
	        muoviSopra(&pos_proiettile);                                /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        else 
            muoviSotto(&pos_proiettile); 
        
        write(w_fd_coordinate,&pos_proiettile,sizeof(pos_proiettile));   /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief 
 * 
 * @param w_fd_coordinate 
 * @param r_fd_giocoAttivo 
 * @param r_fd_segnali 
 * @param id 
 */
void pianta(int w_fd_coordinate, int r_fd_giocoAttivo, int r_fd_segnali, int id){

    srand(getpid());  
    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliCollisioni;
    int pid_proiettile, statusProiettile=0, intervalloProiettile=(rand()%MAX_INTERVALLO_PROIETTILE)+MIN_INTERVALLO_PROIETTILE;
    bool giocoAttivo=true;
    

    initPianta(&pos_pianta, id);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    initSegnaliCollisioni(&segnaliCollisioni);
    
    write(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
    
    while(giocoAttivo){
        read(r_fd_giocoAttivo,&giocoAttivo,sizeof(giocoAttivo));
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));
        
        if(segnaliCollisioni.idPiantaUccisa==id){
            pos_pianta.x=HIDE;
            write(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            initPianta(&pos_pianta, id);
            napms((rand()%MAX_INTERVALLO_PIANTA)+MIN_INTERVALLO_PIANTA); 
        }

        waitpid(pid_proiettile, &statusProiettile, WNOHANG);
        if(statusProiettile==0){
            pid_proiettile=fork();
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0)
                proiettile(w_fd_coordinate, r_fd_segnali, pos_pianta, intervalloProiettile);

            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                exit(0);
            }
        }
        write(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/

        napms(PRINT_TIME_PIANTA);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    } 
    exit(0);
}



/**
 * @brief 
 * 
 * @param w_fd_giocoAttivo 
 * @param w_fd_segnali 
 * @param r_fd_coordinate 
 * @param r_fd_timerManche 
 * @param playerInfo 
 * @param infoWin 
 * @param gameBox 
 * @return int 
 */
int mancheControl(int w_fd_giocoAttivo, int w_fd_segnali, int r_fd_coordinate, int r_fd_timerManche, struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox){

    struct posizione posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/
    struct segnali segnaliCollisioni;

    initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
    initSegnaliCollisioni(&segnaliCollisioni);

    bool giocoAttivo=true;
    int statusFineManche=-1;

    while(giocoAttivo){
            
        aggiornaPosizioni(r_fd_coordinate, posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/

        gestoreCollisioni(r_fd_timerManche, posizioni_entita, &segnaliCollisioni, playerInfo);
           
        aggiornaGrafica(infoWin, gameBox, posizioni_entita, *playerInfo);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/

        giocoAttivo=controlloFineManche(*playerInfo, segnaliCollisioni, &statusFineManche);
        
        write(w_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));  
        write(w_fd_giocoAttivo,&giocoAttivo,sizeof(giocoAttivo));  
    }

    return combinaValori(playerInfo, statusFineManche);
}   


/**
 * @brief 
 * 
 * @param w_fd_timerManche 
 */
void timerManche(int w_fd_timerManche){

    int tempoGioco=ISTANTE*TEMPO_MANCHE;

    while (tempoGioco>0)
    {
        write(w_fd_timerManche,&tempoGioco,sizeof(int));
        napms(ISTANTE);
        tempoGioco-=ISTANTE;
    }
    write(w_fd_timerManche,&tempoGioco,sizeof(int));
    exit(0);
}