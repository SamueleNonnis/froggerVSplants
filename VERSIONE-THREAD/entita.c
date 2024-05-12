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
    
        printf(" COCCODRILLO n-%d", id);
    while(giocoAttivo) {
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

    pthread_t threadProiettile;
    struct posizione pos_rana, temp_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/   
    int tastoPremuto, statusProiettile=0;

    initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/
    initRana(&temp_rana);

    pthread_mutex_lock(&mutex);

        while (count == BUFFER_SIZE) {
            pthread_cond_wait(&cond_producer, &mutex);
        }

        // Produci dato
        buffer[in] = pos_rana;
        in = (in + 1) % BUFFER_SIZE;
        count++;

        pthread_cond_signal(&cond_consumer);
    pthread_mutex_unlock(&mutex);



    while(giocoAttivo) {

        /*if(segnaliCollisioni.idCoccodrilloTrasportoRana>0)
            if(segnaliCollisioni.y_ranaSalita==pos_rana.y && segnaliCollisioni.x_ranaSalita==pos_rana.x)
                pos_rana.x=temp_rana.x;*/
        
        timeout(1);
        tastoPremuto = getch();  //tasto scelto dall'utente
        muoviRana(&pos_rana, tastoPremuto);                                   //FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE

        pthread_mutex_lock(&mutex);

            while (count == BUFFER_SIZE) {
                pthread_cond_wait(&cond_producer, &mutex);
            }

                // Produci dato
                buffer[in] = pos_rana;
                in = (in + 1) % BUFFER_SIZE;
                count++;

            pthread_cond_signal(&cond_consumer);
        pthread_mutex_unlock(&mutex);

        if(tastoPremuto==SPAZIO && statusProiettile==0){
            pthread_create(&threadProiettile, NULL, proiettile, &pos_rana);
            pthread_detach(threadProiettile);
            statusProiettile=1;
        }    
        if(pthread_join(threadProiettile, NULL)==0 && statusProiettile==1)
            statusProiettile=0;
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
    struct posizione pos_oggettoPartenza = *(struct posizione*)arg;
    
    struct posizione pos_proiettile;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/

    initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/

    if(pos_proiettile.idOggetto!=ID_RANA)
        napms(pos_oggettoPartenza.intervalloProiettile);
    
    while(1) {

        if((pos_proiettile.y==HIDE) || (segnaliCollisioni.disattivaProiettileRana && pos_proiettile.idOggetto==ID_PROIETTILE_RANA) || (segnaliCollisioni.idProiettilePianta == pos_proiettile.idOggetto)){
            pos_proiettile.y=HIDE;
            
            pthread_mutex_lock(&mutex);

                while (count == BUFFER_SIZE) {
                   pthread_cond_wait(&cond_producer, &mutex);
                }

                    // Produci dato
                    buffer[in] = pos_proiettile;
                    in = (in + 1) % BUFFER_SIZE;
                    count++;

                pthread_cond_signal(&cond_consumer);
            pthread_mutex_unlock(&mutex);
            pthread_exit(NULL);
        }

        else if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)
	        muoviSopra(&pos_proiettile);                                //FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE
        else 
            muoviSotto(&pos_proiettile); 
        
        pthread_mutex_lock(&mutex);

                while (count == BUFFER_SIZE) {
                   pthread_cond_wait(&cond_producer, &mutex);
                }

                    // Produci dato
                    buffer[in] = pos_proiettile;
                    in = (in + 1) % BUFFER_SIZE;
                    count++;

                pthread_cond_signal(&cond_consumer);
        pthread_mutex_unlock(&mutex);

        napms(TIMEOUT_PROIETTILE);                                        //SI PONE IL PROCESSO IN ATTESA


    }
}






/**
 * @brief 
 * @param idPianta 
 */
void* pianta(void* arg) {
    int idPianta = *(int*)arg;
    idPianta-=2;
    srand(getpid());  
    pthread_t threadProiettile;
    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    int statusProiettile=0;
    
    initPianta(&pos_pianta, idPianta);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    
    pthread_mutex_lock(&mutex);

                while (count == BUFFER_SIZE) {
                   pthread_cond_wait(&cond_producer, &mutex);
                }

                    // Produci dato
                    buffer[in] = pos_pianta;
                    in = (in + 1) % BUFFER_SIZE;
                    count++;

                pthread_cond_signal(&cond_consumer);
    pthread_mutex_unlock(&mutex);

    while(giocoAttivo) {
        
        if(segnaliCollisioni.idPiantaUccisa==idPianta){
            pos_pianta.x=HIDE;
            initPianta(&pos_pianta, idPianta);
                pthread_mutex_lock(&mutex);

                while (count == BUFFER_SIZE) {
                   pthread_cond_wait(&cond_producer, &mutex);
                }

                    // Produci dato
                    buffer[in] = pos_pianta;
                    in = (in + 1) % BUFFER_SIZE;
                    count++;

                    pthread_cond_signal(&cond_consumer);
                pthread_mutex_unlock(&mutex);;
            napms((rand()%MAX_INTERVALLO_PIANTA)+MIN_INTERVALLO_PIANTA); 
        }

        if(statusProiettile==1)
            if(pthread_join(threadProiettile, NULL))
                statusProiettile=0;
        if(statusProiettile==0){
            pthread_create(&threadProiettile, NULL, proiettile, &pos_pianta);
            pthread_detach(threadProiettile);
            statusProiettile=1;
        } 
        napms(PRINT_TIME_PIANTA);                                             //SI PONE IL PROCESSO IN ATTESA
    } 
    pthread_exit(NULL);
}






/**
 * @brief 
 */
void* timerManche(void* arg) {
    int tempoGioco=ISTANTE*TEMPO_MANCHE;

        printf("timer");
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

    initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
    initSegnaliCollisioni(&segnaliCollisioni);

    int statusFineManche=-1;

    while(giocoAttivo){
            
        //pthread_mutex_lock(&mutex);

        aggiornaPosizioni(posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/

        //gestoreCollisioni(posizioni_entita, &segnaliCollisioni, &playerInfo);
         
        aggiornaGrafica(infoWin, gameBox, posizioni_entita, playerInfo);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/

        //giocoAttivo=controlloFineManche(playerInfo, segnaliCollisioni, &statusFineManche);
        
        //pthread_mutex_unlock(&mutex);
    }

    //pthread_mutex_lock(&mutex);
          //  datiFineManche = combinaValori(&playerInfo, statusFineManche);
    //pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}   





