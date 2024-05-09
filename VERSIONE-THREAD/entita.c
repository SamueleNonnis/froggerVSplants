#include"frogger_lib.h"


/**
 * @brief 
 * @param flusso 
 */
//int flusso
void* coccodrillo(void* arg) {
    int id = *(int*)arg;
    
    srand(getpid());                                                    
    struct posizione pos_coccodrillo, tmp_rana;                                  
    struct segnali segnaliCollisioni;
    int i=0, timeout;
    bool animazione=false, giocoAttivo=true;

    //initTimeout(&timeout, flusso);
    initRana(&tmp_rana);
    //initCoccodrillo(&pos_coccodrillo, flusso);        /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA LA DIREZIONE*/
    initSegnaliCollisioni(&segnaliCollisioni);
        
    int idCoccodrillo=pos_coccodrillo.idOggetto;
    
    while(threads_running[id]) {
        pthread_mutex_lock(&mutex);
        
        /*if(segnaliCollisioni.nemicoColpito==flusso)
        {
            pos_coccodrillo.tipo=BUONO;
            if(pos_coccodrillo.direzione==VERSO_DESTRA)
                pos_coccodrillo.idOggetto=ID_BUONO_DX;
            else
                pos_coccodrillo.idOggetto=ID_BUONO_SX;
            idCoccodrillo=pos_coccodrillo.idOggetto;
        }
            
        if(!animazione){
            muoviCoccodrillo(&pos_coccodrillo);             

            if(segnaliCollisioni.idCoccodrilloTrasportoRana ==flusso){
                if(segnaliCollisioni.y_ranaSalita==pos_coccodrillo.y){
                    if(pos_coccodrillo.direzione==VERSO_DESTRA)
                        tmp_rana.x=segnaliCollisioni.x_ranaSalita+PASSOX;
                    else
                        tmp_rana.x=segnaliCollisioni.x_ranaSalita-PASSOX;
                }
            } 
        }

        animazione = animazioneCoccodrillo(timeout, &i, &pos_coccodrillo, &idCoccodrillo);*/
        pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}



/**
 * @brief 
 */
void* rana(void* arg) {
    int id = *(int*)arg;

    struct posizione pos_rana, temp_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/   
    struct segnali segnaliCollisioni;            
    
    int pid_proiettile, tastoPremuto, statusProiettile=0;
    bool giocoAttivo=true;

    initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/
    initRana(&temp_rana);
    initSegnaliCollisioni(&segnaliCollisioni);
    

    while(threads_running[id]) {
        pthread_mutex_lock(&mutex);

        /*
        if(segnaliCollisioni.idCoccodrilloTrasportoRana>0){
            if(segnaliCollisioni.y_ranaSalita==pos_rana.y && segnaliCollisioni.x_ranaSalita==pos_rana.x){
                        pos_rana.x=temp_rana.x;
            }
        } 
        
        timeout(1);
        tastoPremuto = getch();  //tasto scelto dall'utente
        muoviRana(&pos_rana, tastoPremuto);                                   //FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE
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
        }   */   
        pthread_mutex_unlock(&mutex);
    }
    pthread_exit(NULL);
}






/**
 * @brief 
 * @param pos_oggettoPartenza 
 * @param intervalloProiettile 
 */
//struct posizione pos_oggettoPartenza, int intervalloProiettile
void* proiettile(void* arg) {
    int id = *(int*)arg;

    srand(getpid()); 
    struct posizione pos_proiettile;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliCollisioni;            
  
    //initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/
            
    //if(pos_proiettile.idOggetto!=ID_RANA)
        //napms(intervalloProiettile);
    
    while(threads_running[id]) {
        pthread_mutex_lock(&mutex);

        /*if((pos_proiettile.y==HIDE) || (segnaliCollisioni.disattivaProiettileRana && pos_proiettile.idOggetto==ID_PROIETTILE_RANA) || (segnaliCollisioni.idProiettilePianta == pos_proiettile.idOggetto)){
            pos_proiettile.y=HIDE;
            exit(0);
        }

        else if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)
	        muoviSopra(&pos_proiettile);                                //FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE
        else 
            muoviSotto(&pos_proiettile); 
        
        napms(TIMEOUT_PROIETTILE);*/                                             //SI PONE IL PROCESSO IN ATTESA

        pthread_mutex_unlock(&mutex);

    }
    pthread_exit(NULL);
}






/**
 * @brief 
 * @param idPianta 
 */
//int idPianta
void* pianta(void* arg) {
    int id = *(int*)arg;

    srand(getpid());  
    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliCollisioni;
    int pid_proiettile, statusProiettile=0, intervalloProiettile=(rand()%MAX_INTERVALLO_P)+MIN_INTERVALLO_P;
    bool giocoAttivo=true;
    

    //initPianta(&pos_pianta, idPianta);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    initSegnaliCollisioni(&segnaliCollisioni);
    
    
    while(threads_running[id]) {
        pthread_mutex_lock(&mutex);

        /*
        if(segnaliCollisioni.idPiantaUccisa==id){
            pos_pianta.x=HIDE;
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
        napms(PRINT_TIME_PIANTA);   */                                          //SI PONE IL PROCESSO IN ATTESA
        pthread_mutex_unlock(&mutex);
    } 
    pthread_exit(NULL);
}






/**
 * @brief 
 */
void* timerManche(void* arg) {
    int id = *(int*)arg;
    int tempoGioco=ISTANTE*TEMPO_MANCHE;

    while (tempoGioco>0)
    {
        pthread_mutex_lock(&mutex);
        
        napms(ISTANTE);
        tempoGioco-=ISTANTE;

        pthread_mutex_unlock(&mutex);

    }
    pthread_exit(NULL);
}



/**
 * @brief
 * @param playerInfo 
 * @param infoWin 
 * @param gameBox 
 */
void* mancheControl(void* arg) {

    struct posizione posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/
    struct segnali segnaliCollisioni;

    initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
    initSegnaliCollisioni(&segnaliCollisioni);

    bool giocoAttivo=true;
    int statusFineManche=-1;

    while(giocoAttivo){
            
        pthread_mutex_lock(&mutex);

        //aggiornaPosizioni(r_fd_coordinate, posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/

        //gestoreCollisioni(r_fd_timerManche, posizioni_entita, &segnaliCollisioni, playerInfo);
           
        //aggiornaGrafica(infoWin, gameBox, posizioni_entita, *playerInfo);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/

        //giocoAttivo=controlloFineManche(*playerInfo, segnaliCollisioni, &statusFineManche);
        
        pthread_mutex_unlock(&mutex);

    }

    pthread_mutex_lock(&mutex);
        //combinaValori(playerInfo, statusFineManche);
    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}   





