#include"frogger_lib.h"



/**
 * @brief 
 * 
 * @param arg 
 */
void* coccodrillo(void* arg) {
    int flusso = *((int *) arg);                                            //ID DEL FLUSSO PASSATO PER ARGOMENTO
    
    srand((unsigned int)(uintptr_t)&arg);                                   //COME SEED SI È SCELTO DI UTILIZZARE L'INDIRIZZO DEL PARAMETRO "ARG"
                                                 
    struct posizione pos_coccodrillo;                                  
    int i=0, timeout;                                                       //i: UTILIZZATA PER CONTEGGIO ITERAZIONI
                                                                            //timeout: TEMPO ATTESO PRIMA DI GENERARE NUOVE COORDINATE
    bool animazione=false;

    initTimeoutCoccodrillo(&timeout, flusso);                               //TIMEOUT INIZIALIZZATO IN BASE AL FLUSSO (OPZIONE MODIFICABILE, VEDI DEFINIZIONE)
    initCoccodrillo(&pos_coccodrillo, flusso);                              //DATI DEL COCCODRILLO INIZIALIZZATI IN BASE AL FLUSSO (IDEM COME SOPRA)
        
    int idCoccodrillo=pos_coccodrillo.idOggetto;
    
    produciCoordinate(pos_coccodrillo);
                
    while(1) {
                             
        if(segnaliCollisioni.nemicoColpito==flusso)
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
                pthread_mutex_lock(&mutex);
                if(pos_coccodrillo.direzione==VERSO_DESTRA)
                    muoviDestra(&pos_rana);
                else
                    muoviSinistra(&pos_rana);
                pthread_mutex_unlock(&mutex);
                
                produciCoordinate(pos_rana);
            } 
        }

        animazione = animazioneCoccodrillo(timeout, &i, &pos_coccodrillo, &idCoccodrillo);
        produciCoordinate(pos_coccodrillo);
    }
}



/**
 * @brief 
 * 
 * @param arg 
 */
void* rana(void* arg) {

    //pos_rana è condivisa per facilitare lo spostamento sui coccodrilli
    pthread_t threadProiettile;
    int tastoPremuto;

    proiettileAttivo[0]=false;

    initRana(&pos_rana);                                            

    produciCoordinate(pos_rana);

    while(1) {   
        
        timeout(1);
        tastoPremuto = getch(); 

        pthread_mutex_lock(&mutex);
            muoviRana(&pos_rana, tastoPremuto);                                   
        pthread_mutex_unlock(&mutex);
        
        produciCoordinate(pos_rana);
        
        if(tastoPremuto==SPAZIO && proiettileAttivo[0]==false){
            pthread_create(&threadProiettile, NULL, proiettile, &pos_rana);
            pthread_detach(threadProiettile);
        }    
    }
}



/**
 * @brief 
 * 
 * @param arg 
 */
void* pianta(void* arg) {
    
    srand((unsigned int)(uintptr_t)&arg);  

    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    pthread_t threadProiettile;
    int idPianta = (*((int *) arg))+2;
    double startTime, currentTime, tempoTrascorso;

    proiettileAttivo[idPianta-10]=false;
    
    initPianta(&pos_pianta, idPianta);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    
    produciCoordinate(pos_pianta);

    startTime = time(NULL);
    while(1) {
        currentTime = time(NULL);
        tempoTrascorso = currentTime - startTime;

        if(segnaliCollisioni.idPiantaUccisa==idPianta){
            pos_pianta.x=HIDE;
            initPianta(&pos_pianta, idPianta);
            
            produciCoordinate(pos_pianta);

            napms((rand()%MAX_INTERVALLO_PIANTA)+MIN_INTERVALLO_PIANTA); 
        }

        if(proiettileAttivo[idPianta-10]==false && tempoTrascorso >= pos_pianta.intervalloProiettile/1000){
            pthread_create(&threadProiettile, NULL, proiettile, &pos_pianta);
            pthread_detach(threadProiettile);
        }   
        napms(PRINT_TIME_PIANTA);                                             //SI PONE IL PROCESSO IN ATTESA
    } 
    
}



/**
 * @brief 
 * 
 * @param arg 
 */
void* proiettile(void* arg) {

    struct posizione pos_oggettoPartenza = *(struct posizione*)arg;
    struct posizione pos_proiettile;                                        /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    int indexProiettile;

    initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/

    if(pos_oggettoPartenza.idOggetto==ID_RANA)
        indexProiettile=0;
    else if(pos_oggettoPartenza.idOggetto >= ID_PIANTA_1 && pos_oggettoPartenza.idOggetto<= ID_PIANTA_3)
        indexProiettile=pos_oggettoPartenza.idOggetto-10;
    proiettileAttivo[indexProiettile]=true;

    
    while(1) {

        if((pos_proiettile.y==HIDE) || (termineManche==true) || (segnaliCollisioni.disattivaProiettileRana && pos_proiettile.idOggetto==ID_PROIETTILE_RANA) || (segnaliCollisioni.idProiettilePianta == pos_proiettile.idOggetto)){
            pos_proiettile.y=HIDE;
            
            produciCoordinate(pos_proiettile);
            proiettileAttivo[indexProiettile]=false;
            pthread_exit(NULL);
        }

        else if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)
	        muoviSopra(&pos_proiettile);                                //FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE
        else 
            muoviSotto(&pos_proiettile); 
        
        produciCoordinate(pos_proiettile);

        napms(TIMEOUT_PROIETTILE);                                        //SI PONE IL PROCESSO IN ATTESA
    }
}



/**
 * @brief 
 * 
 * @param arg 
 */
void* timerManche(void* arg) {
    playerInfo.tempoResiduo=ISTANTE*TEMPO_MANCHE;

    while (playerInfo.tempoResiduo>0)
    {
        napms(ISTANTE);
        playerInfo.tempoResiduo-=ISTANTE;
    }
}



/**
 * @brief 
 * 
 * @param arg 
 */
void* mancheControl(void* arg) {

    struct posizione posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/

    initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
    initSegnaliCollisioni();

    while(1){

        aggiornaPosizioni(posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/

        gestoreCollisioni(posizioni_entita);
         
        aggiornaGrafica(posizioni_entita);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/

        if(controlloFineManche()!=true){
            termineManche=true;
            pthread_exit(NULL);
        }
    }
}