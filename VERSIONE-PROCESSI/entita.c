#include"frogger_lib.h"



/**
 * @brief PROCESSO COCCODRILLO. 
 *        I PROCESSI COCCODRILLI SONO 8, IDENTIFICATI IN BASE AL NUMERO DEL LORO FLUSSO
 * 
 * @param w_fd_coordinate       FILE DESCRIPTOR SCRITTURA PIPE COORDINATE
 * @param w_fd_trasporto        FILE DESCRIPTOR SCRITTURA PIPE COORDINATE TRASPORTO RANA
 * @param r_fd_mancheAttiva     FILE DESCRIPTOR LETTURA PIPE SEGNALE MANCHE
 * @param r_fd_segnali          FILE DESCRIPTOR LETTURA PIPE SEGNALI COLLISIONI
 * @param flusso                ID FLUSSO COCCODRILLO
 */
void coccodrillo(int w_fd_coordinate, int w_fd_trasporto, int r_fd_mancheAttiva, int r_fd_segnali, int flusso){
    
    srand(getpid());                                                        //COME SEED SI È SCELTO DI UTILIZZARE IL PID DEL PROCESSO               
    struct posizione pos_coccodrillo, tmp_rana;                             //CONTENGONO TUTTE LE INFORMAZIONI DEL COCCODRILLO E DELLA RANA DA TRASPORTARE
    struct segnali segnaliCollisioni;                                       //CONTIENE TUTTE LE INFORMAZIONI SULLE COLLISIONI
    bool immersione=false, mancheAttiva=true;                               //immersione: SI RIFERISCE ALL'IMMERSIONE DEL COCCODRILLO CATTIVO
                                                                            //mancheAttiva: SEGNALA LO STATO DELLA MANCHE AL PROCESSO
    int i=0, timeout;                                                       //i: UTILIZZATA PER CONTEGGIO ITERAZIONI
                                                                            //timeout: TEMPO ATTESO PRIMA DI GENERARE NUOVE COORDINATE

    initTimeoutCoccodrillo(&timeout, flusso);                               //TIMEOUT INIZIALIZZATO IN BASE AL FLUSSO (OPZIONE MODIFICABILE, VEDI DEFINIZIONE)
    initCoccodrillo(&pos_coccodrillo, flusso);                              //DATI DEL COCCODRILLO INIZIALIZZATI IN BASE AL FLUSSO (IDEM COME SOPRA)
    initRana(&tmp_rana);                                                    //INIZIALIZZAZIONE DATI DELLA RANA DA TRASPORTATE (STRUTTURA VISIBILE SOLO AL PROCESSO COCCODRILLO)
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI
        
    int idCoccodrillo=pos_coccodrillo.idOggetto;                            //SALVATAGGIO DELL'ID COCCODRILLO PER EVENTUALE TRASFORMAZIONE DA NEMICO A BUONO
        
    write(w_fd_coordinate,&pos_coccodrillo,sizeof(pos_coccodrillo));        //SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA
    
    while(mancheAttiva) {
        read(r_fd_mancheAttiva,&mancheAttiva,sizeof(mancheAttiva));         //LEGGE DA PIPE LO STATO DELLA MANCHE
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));    //LEGGE DA PIPE LA STRUTTURA DATI CONTENENTE INFORMAZIONI SULLE COLLISIONI
            
        if(segnaliCollisioni.nemicoColpito==flusso)                         //SE IL COCCODRILLO NEMICO VIENE COLPITO SI TRASFORMA IN BUONO
        {
            pos_coccodrillo.tipo=BUONO;
            if(pos_coccodrillo.direzione==VERSO_DESTRA)
                pos_coccodrillo.idOggetto=ID_BUONO_DX;
            else
                pos_coccodrillo.idOggetto=ID_BUONO_SX;
            idCoccodrillo=pos_coccodrillo.idOggetto;
        }
            
        if(!immersione){
            muoviCoccodrillo(&pos_coccodrillo);                             //MOVIMENTO DEL COCCODRILLO SOLO SE NON SI STA IMMERGENDO

            if(segnaliCollisioni.idCoccodrilloTrasportoRana ==flusso){      //SE LA RANA SI TROVA SUL COCCODRILLO CORRISPONDENTE AL FLUSSO
                if(pos_coccodrillo.direzione==VERSO_DESTRA)                 //SI ESEGUE LO SPOSTAMENTO DELLA RANA (STRUTTURA DATI POS_RANA PROPRIA DEL PROCESSO COCCODRILLO)
                    tmp_rana.x=segnaliCollisioni.x_ranaSalita+PASSOX;  
                else
                    tmp_rana.x=segnaliCollisioni.x_ranaSalita-PASSOX;
                write(w_fd_trasporto,&tmp_rana,sizeof(tmp_rana));           //SCRITTURA SU PIPE DELLE COORDINATE DELLA RANA TRASPORTATA
            } 
        }

        immersione = immersioneCoccodrillo(timeout, &i, &pos_coccodrillo, &idCoccodrillo);//FUNZIONE PER ESEGUIRE L'IMMERSIONE DEL COCCODRILLO E TEMPORIZZARE IL MOVIMENTO

        write(w_fd_coordinate,&pos_coccodrillo,sizeof(pos_coccodrillo));    //SCRITTURA SU PIPE DELLE COORDINATE DEL COCCODRILLO    
    }
    exit(0);                                                                //TERMINA IL PROCESSO SE mancheAttiva=FALSE
}




/**
 * @brief PROCESSO RANA
 * 
 * @param w_fd_coordinate       FILE DESCRIPTOR SCRITTURA PIPE COORDINATE
 * @param r_fd_mancheAttiva     FILE DESCRIPTOR LETTURA PIPE SEGNALE MANCHE
 * @param r_fd_segnali          FILE DESCRIPTOR LETTURA PIPE SEGNALI COLLISIONI
 * @param r_fd_trasporto        FILE DESCRIPTOR LETTURA PIPE COORDINATE TRASPORTO RANA
 */
void rana(int w_fd_coordinate, int r_fd_mancheAttiva, int r_fd_segnali, int r_fd_trasporto){

    struct posizione pos_rana, ranaTrasportata;                             //CONTENGONO TUTTE LE INFORMAZIONI DELLA RANA E DELLA RANA TRASPORTATA   
    struct segnali segnaliCollisioni;                                       //CONTIENE TUTTE LE INFORMAZIONI SULLE COLLISIONI
    
    int pid_proiettile, tastoPremuto, statusProiettile=0;                   //pid_proiettile: PID DEL PROIETTILE
                                                                            //tastoPremuto: ID TASTO PREMUTO DALL'UTENTE
                                                                            //statusProiettile: MEMORIZZA LO STATO DEL PROIETTILE 
    bool mancheAttiva=true;                                                 //SEGNALA LO STATO DELLA MANCHE AL PROCESSO

    initRana(&pos_rana);                                                    //INIZIALIZZA LA STRUTTURA CHE CONTIENE I DATI DELLA RANA        
    initRana(&ranaTrasportata);                                             //INIZIALIZZA LA STRUTTURA CHE CONTIENE I DATI DELLA RANA TRASPORTATA    
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI
    
    write(w_fd_coordinate,&pos_rana,sizeof(pos_rana));                      //SCRITTURA SU PIPE DELLE COORDINATE

    while(mancheAttiva) {
        read(r_fd_mancheAttiva,&mancheAttiva,sizeof(mancheAttiva));         //LEGGE DA PIPE LO STATO DELLA MANCHE
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));    //LEGGE DA PIPE LA STRUTTURA DATI CONTENENTE INFORMAZIONI SULLE COLLISIONI

        if(segnaliCollisioni.idCoccodrilloTrasportoRana>0){                 //SE RANA TRASPORTATA DA QUALCHE COCCODRILLO
            if(read(r_fd_trasporto,&ranaTrasportata,sizeof(ranaTrasportata))>0)//LETTURA DA PIPE DI COORDINATE AGGIORNATE DA THREAD COCCODRILLO
                pos_rana.x=ranaTrasportata.x;                               //AGGIORNA LE COORDINATE DELLA RANA CON QUELLE DELLA RANA TRASPORTATA
        } 
        
        timeout(1);
        tastoPremuto = getch();                                             //UTENTE PREME UN TASTO
        muoviRana(&pos_rana, tastoPremuto);                                 //SI EFFETTUA IL MOVIMENTO DELLA RANA                            
        write(w_fd_coordinate,&pos_rana,sizeof(pos_rana));                  //SCRITTURA SU PIPE DELLE COORDINATE

        waitpid(pid_proiettile, &statusProiettile, WNOHANG);                //SI ATTENTE LA TERMINAZIONE DI UN EVENTUALE PROCESSO PROIETTILE CHE È STATO AVVIATO
        if(tastoPremuto==SPAZIO && statusProiettile==0){                    //SE UTENTE SPARA PROIETTILE E PROIETTILE NON È GIÀ STATO SPARATO
            pid_proiettile=fork();                                          //AVVIO DEL PROCESSO PROIETTILE
            statusProiettile=1;                                             //SEGNALA ATTIVAZIONE PROIETTILE
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0)
                proiettile(w_fd_coordinate, r_fd_segnali, pos_rana, 0);     //PROCESSO PROIETTILE, (INTERVALLO PROIETTILE = 0)

            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                exit(0);
            }
        }                                           
    }
    exit(0);                                                                //TERMINA IL PROCESSO SE mancheAttiva=FALSE
}



/**
 * @brief PROCESSO PIANTA. 
 *        I PROCESSI PIANTA SONO 3, IDENTIFICATI IN BASE AL LORO ID
 * 
 * @param w_fd_coordinate       FILE DESCRIPTOR SCRITTURA PIPE COORDINATE
 * @param r_fd_mancheAttiva     FILE DESCRIPTOR LETTURA PIPE SEGNALE MANCHE
 * @param r_fd_segnali          FILE DESCRIPTOR LETTURA PIPE SEGNALI COLLISIONI
 * @param idPianta              ID PIANTA
 */
void pianta(int w_fd_coordinate, int r_fd_mancheAttiva, int r_fd_segnali, int idPianta){

    srand(getpid());                                                        //COME SEED SI È SCELTO DI UTILIZZARE IL PID DEL PROCESSO
    struct posizione pos_pianta;                                            //CONTIENE TUTTE LE INFORMAZIONI DELLA PIANTA
    struct segnali segnaliCollisioni;                                       //CONTIENE LE INFORMAZIONI RIGUARDO LE COLLISIONI
    int pid_proiettile, statusProiettile=0;                                 //PID DEL PROIETTILE, VARIABILE CHE SEGNALA LO STATUS DEL PROIETTILE
    int intervalloProiettile=(rand()%MAX_INTERVALLO_P)+MIN_INTERVALLO_P;    //INTERVALLO PER GENERARE PROIETTILE PIANTA
    bool mancheAttiva=true;                                                 //SEGNALA LO STATO DELLA MANCHE
    

    initPianta(&pos_pianta, idPianta);                                      //INIZIALIZZA LA STRUTTURA PER I DATI DELLA PIANTA
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI
    
    write(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));                  //SCRITTURA SU PIPE DELLE COORDINATE INIZIALIZZATE
    
    while(mancheAttiva){
        read(r_fd_mancheAttiva,&mancheAttiva,sizeof(mancheAttiva));         //LEGGE DA PIPE LO STATO DELLA MANCHE
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));    //LEGGE DA PIPE LA STRUTTURA DATI CONTENENTE INFORMAZIONI SULLE COLLISIONI
        
        if(segnaliCollisioni.idPiantaUccisa==idPianta){                     //SE L'ID DELLA PIANTA UCCISA CORRISPONDE A QUELLO DEL PROCESSO
            pos_pianta.x=HIDE;                                              //SI NASCONDE LA PIANTA DALLA MAPPA
            write(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));          //SI SCRIVONO SU PIPE LE COORDINATE PER NASCONDERE LA PIANTA
            initPianta(&pos_pianta, idPianta);                              //GENERA NUOVE COORDINATE 
            napms((rand()%MAX_INTERVALLO_PIANTA)+MIN_INTERVALLO_PIANTA);    //ATTENDE UN TEMPO CASUALE PRIMA DI COMUNICARE NUOVE COORDINATE
        }

        waitpid(pid_proiettile, &statusProiettile, WNOHANG);                //ATTENTE UN EVENTUALE PROCESSO PROIETTILE AVVIATO
        if(statusProiettile==0){                                            //SE PROIETTILE NON È GIÀ STATO SPARATO
            pid_proiettile=fork();                                          //ESEGUE FORK E AVVIA PROCESSO PROIETTILE
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0)                                         //AVVIO PROCESSO PROIETTILE E PASSAGGIO VALORE INTERVALLO E POSIZIONE PIANTA
                proiettile(w_fd_coordinate, r_fd_segnali, pos_pianta, intervalloProiettile);

            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                exit(0);
            }
        }
        write(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));              //SCRITTURA SU PIPE DELLE COORDINATE DELLA PIANTA

        napms(PRINT_TIME_PIANTA);                                           //TEMPORIZZAZIONE DELL'ELABORAZIONE
    } 
    exit(0);                                                                //TERMINA IL PROCESSO SE mancheAttiva=FALSE
}



/**
 * @brief PROCESSO PROIETTILE 
 *        I PROCESSI PROIETTILE SONO 4, IDENTIFICATI CON UN ID E VENGONO CREATI DAI PROCESSI RANA E PIANTA.
 *        SI AUTODISTRUGGONO QUANDO IL PROIETTILE RAGGIUNGE IL BORDO DELLA MAPPA
 * 
 * @param w_fd_coordinate       FILE DESCRIPTOR SCRITTURA PIPE COORDINATE
 * @param r_fd_segnali          FILE DESCRIPTOR LETTURA PIPE SEGNALI COLLISIONI
 * @param pos_oggettoPartenza   STRUTTURA DATI CHE CONTIENE I DATI DELL'OGGETTO CHE SPARA IL PROIETTILE
 * @param intervalloProiettile  INTERVALLO CHE IL PROCESSO ATTENDE PRIMA DI SPARARE IL PROIETTILE
 */
void proiettile(int w_fd_coordinate, int r_fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile){

    srand(getpid());                                                        //COME SEED SI È SCELTO DI UTILIZZARE IL PID DEL PROCESSO
    struct posizione pos_proiettile;                                        //CONTIENE TUTTE LE INFORMAZIONI DEL PROIETTILE
    struct segnali segnaliCollisioni;                                       //CONTIENE LE INFORMAZIONI RIGUARDO LE COLLISIONI
  
    initProiettile(&pos_proiettile, pos_oggettoPartenza);                   //INIZIALIZZA LA STRUTTURA PER I DATI DEL PROIETTILE
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI

    napms(intervalloProiettile);                                            //INTERVALLO DEL PROIETTILE PRIMA DI ESSERE SPARATO (0 PER LA RANA)
    
    while(1) {
        read(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));    //LEGGE DA PIPE LA STRUTTURA DATI CONTENENTE INFORMAZIONI SULLE COLLISIONI

        //SE PROIETTILE È ARRIVATO AL BORDO O HA COLLISO
        if((pos_proiettile.y==HIDE) || (segnaliCollisioni.disattivaProiettileRana && pos_proiettile.idOggetto==ID_PROIETTILE_RANA) || (segnaliCollisioni.idProiettilePiantaColliso == pos_proiettile.idOggetto)){
            pos_proiettile.y=HIDE;                                          //NASCONDE PROIETTILE DA MAPPA
            write(w_fd_coordinate,&pos_proiettile,sizeof(pos_proiettile));  //SCRITTURA SU PIPE DELLE COORDINATE DEL PROIETTILE NASCOSTO
            exit(0);                                                        //TERMINA IL PROCESSO
        }
        //ALTRIMENTI SI ESEGUE IL MOVIMENTO
        else if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)             //PROIETTILE DI RANA SI MUOVE VERSO L'ALTO
	        muoviSopra(&pos_proiettile);                                    
        else 
            muoviSotto(&pos_proiettile);                                    //PROIETTILE DI PIANTA SI MUOVE VERSO IL BASSO
        
        write(w_fd_coordinate,&pos_proiettile,sizeof(pos_proiettile));      //SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
        napms(TIMEOUT_PROIETTILE);                                          //TEMPORIZZA IL MOVIMENTO DEL PROIETTILE
    }
}



/**
 * @brief PROCESSO TIMER
 *        UTILIZZATO PER CRONOMETRARE LA MANCHE
 * 
 * @param w_fd_timerManche      FILE DESCRIPTOR SCRITTURA PIPE TEMPO RIMASTO MANCHE
 */
void timerManche(int w_fd_timerManche){

    int tempoResiduo=ISTANTE*TEMPO_MANCHE;                                  //SI IMPOSTA IL TEMPO INIZIALE DELLA MANCHE

    while (tempoResiduo>0)                                                  //CICLO FINO A QUANDO IL TEMPO È MAGGIORE DI 0
    {
        write(w_fd_timerManche,&tempoResiduo,sizeof(int));                  //SCRIVE SU PIPE IL VALORE DEL TEMPO
        napms(ISTANTE);                                                     //1 SECONDO DI ATTESA
        tempoResiduo-=ISTANTE;                                              //SI SOTTRAE 1 UNITÀ AL TEMPO RESIDUO
    }
    write(w_fd_timerManche,&tempoResiduo,sizeof(int));                      //SCRIVE SU PIPE IL VALORE DEL TEMPO
    exit(0);                                                                //TERMINA IL PROCESSO SE tempoResiduo==0
}



/**
 * @brief PROCESSO MANCHE CONTROL
 * 
 * @param w_fd_mancheAttiva     FILE DESCRIPTOR SCRITTURA PIPE SEGNALI STATO MANCHE
 * @param w_fd_segnali          FILE DESCRIPTOR SCRITTURA PIPE SEGNALI COLLISIONI
 * @param r_fd_coordinate       FILE DESCRIPTOR LETTURA PIPE COORDINATE
 * @param r_fd_timerManche      FILE DESCRIPTOR LETTURA PIPE TEMPO RESIDUO MANCHE
 * @param playerInfo            STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 * @param infoWin               PUNTATORE FINESTRA PER STAMPARE INFORMAZIONI DI GIOCO
 * @param gameBox               PUNTATORE FINESTRA PER STAMPARE AREA DI GIOCO
 * @return int                  VALORE DI RITORNO PER TRASMETTERE IL PUNTEGGIO E LO STATUS AL TERMINE DELLA MANCHE
 */
int mancheControl(int w_fd_mancheAttiva, int w_fd_segnali, int r_fd_coordinate, int r_fd_timerManche, struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox){

    struct posizione posizioni_entita[NUMERO_ENTITA];                       //STRUTTURA DATI PER MEMORIZZARE LE POSIZIONI DELLE ENTITA
    struct segnali segnaliCollisioni;                                       //STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI

    initPosizioniEntita(posizioni_entita);                                  //INIZIALIZZA LA STRUTTURA DATI PER LE POSIZIONI DELLE ENTITA
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI

    bool mancheAttiva=true;                                                 //SEGNALA CHE LA MANCHE È INIZIATA
    int statusFineManche=INIT_VAL;                                          //INIZIALISSA LA VARIABILE PER LO STATUS DELLA MANCHE     

    while(mancheAttiva){
            
        aggiornaPosizioni(r_fd_coordinate, posizioni_entita);               //AGGIORNA LA STRUTTURA DATI CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITÀ (LEGGE DA PIPE COORDINATE)

        gestoreCollisioni(r_fd_timerManche, posizioni_entita, &segnaliCollisioni, playerInfo);//AGGIORNA LA STRUTTURA DATI CHE TIENE TRACCIA DELLE COLLISIONI TRA ENTITÀ E LEGGE IL TEMPO MANCHE
           
        aggiornaGrafica(infoWin, gameBox, posizioni_entita, *playerInfo);   //STAMPA A VIDEO INFORMAZIONI DI GIOCO E OGGETTI

        mancheAttiva=controlloFineManche(*playerInfo, segnaliCollisioni, &statusFineManche);//CHECK DELLO STATO DELLA MANCHE
        
        write(w_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni));   //SCRIVE SU PIPE LA STRUTTURA DATI AGGIORNATA PER LE COLLISIONI
        write(w_fd_mancheAttiva,&mancheAttiva,sizeof(mancheAttiva));        //SCRIVE SU PIPE IL SEGNALE PER LO STATO DELLA MANCHE
    }

    return combinaValori(playerInfo, statusFineManche);                     //RESTITUISCE LE INFORMAZIONI SULLA MANCHE E DEL GIOCATORE (PUNTEGGIO, ETC)
}