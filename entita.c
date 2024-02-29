#include"frogger_lib.h"


/**
 * 
 */
void coccodrillo(int w_fd_coordinate, int w_fd_trasporto, int r_fd_giocoAttivo, int r_fd_segnali, int flusso){
    
    srand(getpid());                                                    /*INIZIALIZZA GENERATORE NUMERI RANDOM UTILIZZANDO IL PID COME SEED*/
    struct posizione pos_coccodrillo, tmp_rana;                                   /*STRUTTURA DATI CON LE COORDINATE DEL COCCODRILLO*/
    struct segnali segnaliCollisioni;
    int idCoccodrillo, i, j, timeout, timeoutEffetti;
    bool animazione, immersione;     

    initCoccodrillo(&pos_coccodrillo, flusso);        /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA LA DIREZIONE*/
    initSegnali(&segnaliCollisioni);
        
    timeout = (rand()%400)+200;
    timeoutEffetti=100;
    animazione=false;
    immersione = false;
    idCoccodrillo=pos_coccodrillo.idOggetto;
    bool giocoAttivo=true;
        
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
                pos_coccodrillo.tipo=1;
                if(pos_coccodrillo.direzione==1)
                    pos_coccodrillo.idOggetto=ID_BUONO_DX;
                else
                    pos_coccodrillo.idOggetto=ID_BUONO_SX;
                    
                idCoccodrillo=pos_coccodrillo.idOggetto;
            }


            if(segnaliCollisioni.trasportoRana){
                if(segnaliCollisioni.coccodrilloTrasporto==flusso){
                    if(segnaliCollisioni.y_ranaSalita==pos_coccodrillo.y){
                        tmp_rana.y=segnaliCollisioni.y_ranaSalita;
                        
                        if(pos_coccodrillo.direzione==1)
                            tmp_rana.x=segnaliCollisioni.x_ranaSalita+PASSOX;
                        else
                            tmp_rana.x=segnaliCollisioni.x_ranaSalita-PASSOX;
                        
                        write(w_fd_trasporto,&tmp_rana,sizeof(tmp_rana));   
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
            napms(timeoutEffetti);

            if(segnaliCollisioni.trasportoRana){
                if(segnaliCollisioni.coccodrilloTrasporto==flusso){
                    if(segnaliCollisioni.y_ranaSalita!=pos_coccodrillo.y){
                        tmp_rana.y=segnaliCollisioni.y_ranaSalita;
                        tmp_rana.x=segnaliCollisioni.x_ranaSalita;
                        
                        write(w_fd_trasporto,&tmp_rana,sizeof(tmp_rana));   
                    }
                } 
            }

        }    
        
        write(w_fd_coordinate,&pos_coccodrillo,sizeof(pos_coccodrillo));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/          
    }
    exit(0);
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA NUOVE COORDINATE DELLA RANAE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void rana(int w_fd_coordinate, int r_fd_giocoAttivo, int r_fd_segnali, int r_fd_trasporto){

    struct posizione pos_rana, temp_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/   
    struct segnali segnaliCollisioni;            
    
    int pid_proiettile, tastoPremuto, statusProiettile;

    initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/
    initRana(&temp_rana);
    initSegnali(&segnaliCollisioni);
    statusProiettile=0;
    bool giocoAttivo=true;
    
    write(w_fd_coordinate,&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

    while(giocoAttivo) {
        read(r_fd_giocoAttivo,&giocoAttivo,sizeof(giocoAttivo));
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));

        if(segnaliCollisioni.trasportoRana){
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
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void proiettile(int w_fd_coordinate, int r_fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile){

    srand(getpid()); 
    struct posizione pos_proiettile;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliCollisioni;            
    
    int timeout = (rand()%51)+100;   
    initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/
            

    if(pos_proiettile.idOggetto!=ID_PROIETTILE_RANA)
        napms(intervalloProiettile);

    while(1) {
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));

        if((pos_proiettile.y==-1) || (segnaliCollisioni.disattivaProiettileRana && pos_proiettile.idOggetto==ID_PROIETTILE_RANA) || (segnaliCollisioni.idProiettilePianta == pos_proiettile.idOggetto)){
            pos_proiettile.y=-1;
            write(w_fd_coordinate,&pos_proiettile,sizeof(pos_proiettile));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            exit(0);
        }

        if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)
	        muoviSopra(&pos_proiettile);                                /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        else 
            muoviSotto(&pos_proiettile); 
        
        write(w_fd_coordinate,&pos_proiettile,sizeof(pos_proiettile));   /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void pianta(int w_fd_coordinate, int r_fd_giocoAttivo, int r_fd_segnali, int id){

    srand(getpid());  
    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliCollisioni;
    int pid_proiettile, timeout, statusProiettile, intervalloProiettile;
    

    initPianta(&pos_pianta, id);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    initSegnali(&segnaliCollisioni);
    
    timeout = 300;
    statusProiettile=0;
    intervalloProiettile=(rand()%3501)+500;
    bool giocoAttivo=true;
    write(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
    
    while(giocoAttivo){
        read(r_fd_giocoAttivo,&giocoAttivo,sizeof(giocoAttivo));
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));
        
        if(segnaliCollisioni.idPiantaUccisa==id){
            pos_pianta.x=-1;
            write(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            initPianta(&pos_pianta, id);
            napms((rand()%1001)+200); 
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

        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    } 
    exit(0);
}



/**
 * @brief GESTISCE LA VISUALIZZAZIONE DELLE ENTITA', RILEVA COLLISIONI, GESTISCE IL PUNTEGGIO,TEMPISTICHE E ALTRI ASPETTI GENERALI DEL GIOCO
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
int mancheControl(int w_fd_giocoAttivo, int w_fd_segnali, int r_fd_coordinate, int r_fd_timerManche, struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox){

    struct posizione posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/
    struct segnali segnaliCollisioni;

    initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
    initSegnali(&segnaliCollisioni);

    bool giocoAttivo=true;
    int statusFineManche=-1;
    bool puntiAggiornati=true;

    while(giocoAttivo){

        aggiornaPosizioni(r_fd_coordinate, posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/

        gestoreCollisioni(posizioni_entita, &segnaliCollisioni, playerInfo);
           
        aggiornaPunteggio(r_fd_timerManche, posizioni_entita[0], playerInfo);
        
        aggiornaGrafica(infoWin, gameBox, posizioni_entita, *playerInfo);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/

        giocoAttivo=controlloFineManche(*playerInfo, segnaliCollisioni, &statusFineManche);
        
        write(w_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));  
        write(w_fd_giocoAttivo,&giocoAttivo,sizeof(giocoAttivo));  
    }

    if(playerInfo->punteggio<0)
        playerInfo->punteggio=0;
        
    unsigned char status = 0; // Usiamo un byte per la variabile status
    // Memorizziamo i 5 bit del primo valore negli 5 bit più significativi
    status |= playerInfo->punteggio << 3;

    // Memorizziamo i 3 bit del secondo valore negli 3 bit meno significativi
    status |= statusFineManche & 0b111;

    return status;
}   


/**
 * @brief 
 * 
 * @param w_fd_timerManche 
 */
void timerManche(int w_fd_timerManche){

    int tempoGioco=200000;

    while (tempoGioco>0)
    {
        write(w_fd_timerManche,&tempoGioco,sizeof(tempoGioco));
        napms(1000);
        tempoGioco-=10000;
    }
    write(w_fd_timerManche,&tempoGioco,sizeof(tempoGioco));


    exit(0);
}