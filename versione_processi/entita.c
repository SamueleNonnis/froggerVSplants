#include"frogger_lib.h"

/**
 * @brief PROCESSO COCCODRILLO. 
 *        I PROCESSI COCCODRILLI SONO 8, IDENTIFICATI IN BASE AL NUMERO DEL LORO FLUSSO
 * 
 * @param w_fd_coordinate       FILE DESCRIPTOR SCRITTURA PIPE COORDINATE
 * @param w_fd_trasporto        FILE DESCRIPTOR SCRITTURA PIPE COORDINATE TRASPORTO RANA
 * @param r_fd_segnali          FILE DESCRIPTOR LETTURA PIPE SEGNALI COLLISIONI
 * @param flusso                ID FLUSSO COCCODRILLO
 * @param direzioneFlussiPari   FLAG PER SETTARE DIREZIONE DEL COCCODRILLO
 * 
 */
void coccodrillo(int w_fd_coordinate, int w_fd_trasporto, int r_fd_segnali, int flusso, int direzioneFlussiPari){
    
    srand(getpid());                                                        //COME SEED SI E' SCELTO DI UTILIZZARE IL PID DEL PROCESSO               
    struct posizione pos_coccodrillo, tmp_rana;                             //CONTENGONO TUTTE LE INFORMAZIONI DEL COCCODRILLO E DELLA RANA DA TRASPORTARE
    struct segnali segnaliCollisioni;                                       //CONTIENE TUTTE LE INFORMAZIONI SULLE COLLISIONI
    bool immersione=false;                                                  //immersione: SI RIFERISCE ALL'IMMERSIONE DEL COCCODRILLO CATTIVO
    int i=0, timeout;                                                       //i: UTILIZZATA PER CONTEGGIO ITERAZIONI
                                                                            //timeout: TEMPO ATTESO PRIMA DI GENERARE NUOVE COORDINATE

    initTimeoutCoccodrillo(&timeout, flusso);                               //TIMEOUT INIZIALIZZATO IN BASE AL FLUSSO (OPZIONE MODIFICABILE, VEDI DEFINIZIONE)
    initCoccodrillo(&pos_coccodrillo, flusso, direzioneFlussiPari);         //DATI DEL COCCODRILLO INIZIALIZZATI IN BASE AL FLUSSO (IDEM COME SOPRA)
    initRana(&tmp_rana);                                                    //INIZIALIZZAZIONE DATI DELLA RANA DA TRASPORTATE (STRUTTURA VISIBILE SOLO AL PROCESSO COCCODRILLO)
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI
        
    int idCoccodrillo=pos_coccodrillo.idOggetto;                            //SALVATAGGIO DELL'ID COCCODRILLO PER EVENTUALE TRASFORMAZIONE DA NEMICO A BUONO
        
    scriviSuPipe(w_fd_coordinate,&pos_coccodrillo,sizeof(pos_coccodrillo)); //SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA
    
    while(1) {
        if(!leggiDaPipe(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni)))//LEGGE DA PIPE LA STRUTTURA DATI CONTENENTE INFORMAZIONI SULLE COLLISIONI
            exit(0);                                                        //PIPE CHIUSA: TERMINA IL PROCESSO
            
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
                scriviSuPipe(w_fd_trasporto,&tmp_rana,sizeof(tmp_rana));    //SCRITTURA SU PIPE DELLE COORDINATE DELLA RANA TRASPORTATA
            } 
        }

        immersione = immersioneCoccodrillo(timeout, &i, &pos_coccodrillo, &idCoccodrillo);//FUNZIONE PER ESEGUIRE L'IMMERSIONE DEL COCCODRILLO E TEMPORIZZARE IL MOVIMENTO

        scriviSuPipe(w_fd_coordinate,&pos_coccodrillo,sizeof(pos_coccodrillo)); //SCRITTURA SU PIPE DELLE COORDINATE DEL COCCODRILLO    
    }
}




/**
 * @brief LEGA LA VITA DEL PROCESSO PROIETTILE A QUELLA DEL PROCESSO CHE LO HA CREATO
 *
 * @param genitore  PID DEL PROCESSO CHE HA ESEGUITO LA FORK, LETTO PRIMA DELLA FORK STESSA
 */
static void legaAlGenitore(pid_t genitore){

    /* The projectile is a grandchild of main: the signal handler kills the
       fourteen manche processes it has registered and knows nothing about this
       one, which can sit in napms for up to four seconds before its first
       write. PR_SET_PDEATHSIG has the kernel send SIGKILL here the moment the
       process that forked it dies, so no projectile outlives the game.

       The getppid check covers the window between fork and prctl: a parent
       dying in there would leave the request set too late, and nobody would
       ever send that signal.

       prctl is a Linux system call with no POSIX equivalent, so from here on
       the game builds on Linux and nowhere else. */
    (void)prctl(PR_SET_PDEATHSIG, SIGKILL);  /* valid signal: cannot fail */
    if(getppid() != genitore)
        _exit(0);
}



/**
 * @brief PROCESSO RANA
 * 
 * @param w_fd_coordinate       FILE DESCRIPTOR SCRITTURA PIPE COORDINATE
 * @param r_fd_segnali          FILE DESCRIPTOR LETTURA PIPE SEGNALI COLLISIONI
 * @param r_fd_trasporto        FILE DESCRIPTOR LETTURA PIPE COORDINATE TRASPORTO RANA
 * @param tastiera              PAD DA CUI LEGGERE I TASTI
 */
void rana(int w_fd_coordinate, int r_fd_segnali, int r_fd_trasporto, WINDOW *tastiera){

    struct posizione pos_rana, ranaTrasportata;                             //CONTENGONO TUTTE LE INFORMAZIONI DELLA RANA E DELLA RANA TRASPORTATA   
    struct segnali segnaliCollisioni;                                       //CONTIENE TUTTE LE INFORMAZIONI SULLE COLLISIONI
    
    int tastoPremuto;                                                       //tastoPremuto: ID TASTO PREMUTO DALL'UTENTE

    /* pid of the projectile child, or -1 when no projectile is in flight.
       The pid is the state, so no separate status flag is needed. */
    pid_t pid_proiettile = -1;
    pid_t pid_rana = getpid();                                              //PID DA CONFRONTARE NEL FIGLIO PROIETTILE

    initRana(&pos_rana);                                                    //INIZIALIZZA LA STRUTTURA CHE CONTIENE I DATI DELLA RANA        
    initRana(&ranaTrasportata);                                             //INIZIALIZZA LA STRUTTURA CHE CONTIENE I DATI DELLA RANA TRASPORTATA    
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI
    
    scriviSuPipe(w_fd_coordinate,&pos_rana,sizeof(pos_rana));               //SCRITTURA SU PIPE DELLE COORDINATE

    while(1) {
        if(!leggiDaPipe(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni)))//LEGGE DA PIPE LA STRUTTURA DATI CONTENENTE INFORMAZIONI SULLE COLLISIONI
            exit(0);                                                        //PIPE CHIUSA: TERMINA IL PROCESSO

        if(segnaliCollisioni.idCoccodrilloTrasportoRana>0){                 //SE RANA TRASPORTATA DA QUALCHE COCCODRILLO
            if(leggiDaPipe(r_fd_trasporto,&ranaTrasportata,sizeof(ranaTrasportata)))//LETTURA DA PIPE DI COORDINATE AGGIORNATE DA THREAD COCCODRILLO
                pos_rana.x=ranaTrasportata.x;                               //AGGIORNA LE COORDINATE DELLA RANA CON QUELLE MODIFICATE DAL THREAD COCCODRILLO
        } 
        
        /* wgetch never refreshes a pad, so reading keys draws nothing on the screen. */
        wtimeout(tastiera, 1);
        tastoPremuto = wgetch(tastiera);                                    //UTENTE PREME UN TASTO
        muoviRana(&pos_rana, tastoPremuto);                                 //SI EFFETTUA IL MOVIMENTO DELLA RANA                            
        scriviSuPipe(w_fd_coordinate,&pos_rana,sizeof(pos_rana));           //SCRITTURA SU PIPE DELLE COORDINATE

        /* Reap the projectile child once it has exited, then the frog can fire
           again. waitpid returns 0 while the child is still running, the pid
           when it is reaped, and -1 on error: both non-zero cases mean there is
           no child left to wait for. */
        if(pid_proiettile > 0 && waitpid(pid_proiettile, NULL, WNOHANG) != 0)
            pid_proiettile = -1;

        if(tastoPremuto==SPAZIO && pid_proiettile < 0){                     //SE UTENTE SPARA PROIETTILE E PROIETTILE NON E' GIA' STATO SPARATO
            pid_proiettile=fork();                                          //AVVIO DEL PROCESSO PROIETTILE
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0){
                legaAlGenitore(pid_rana);                                   //IL PROIETTILE NON DEVE SOPRAVVIVERE ALLA RANA
                proiettile(w_fd_coordinate, r_fd_segnali, pos_rana, 0);     //PROCESSO PROIETTILE, (INTERVALLO PROIETTILE = 0)
            }

            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                exit(1);
            }
        }
    }
}



/**
 * @brief PROCESSO PIANTA. 
 *        I PROCESSI PIANTA SONO 3, IDENTIFICATI IN BASE AL LORO ID
 * 
 * @param w_fd_coordinate       FILE DESCRIPTOR SCRITTURA PIPE COORDINATE
 * @param r_fd_segnali          FILE DESCRIPTOR LETTURA PIPE SEGNALI COLLISIONI
 * @param idPianta              ID PIANTA
 */
void pianta(int w_fd_coordinate, int r_fd_segnali, int idPianta){

    srand(getpid());                                                        //COME SEED SI E' SCELTO DI UTILIZZARE IL PID DEL PROCESSO
    struct posizione pos_pianta;                                            //CONTIENE TUTTE LE INFORMAZIONI DELLA PIANTA
    struct segnali segnaliCollisioni;                                       //CONTIENE LE INFORMAZIONI RIGUARDO LE COLLISIONI
    /* pid of the projectile child, or -1 when no projectile is in flight.
       The pid is the state, so no separate status flag is needed. */
    pid_t pid_proiettile = -1;
    pid_t pid_pianta = getpid();                                            //PID DA CONFRONTARE NEL FIGLIO PROIETTILE
    int intervalloProiettile=(rand()%MAX_INTERVALLO_P)+MIN_INTERVALLO_P;    //INTERVALLO PER GENERARE PROIETTILE PIANTA
    

    initPianta(&pos_pianta, idPianta);                                      //INIZIALIZZA LA STRUTTURA PER I DATI DELLA PIANTA
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI
    
    scriviSuPipe(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));           //SCRITTURA SU PIPE DELLE COORDINATE INIZIALIZZATE
    
    while(1){
        if(!leggiDaPipe(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni)))//LEGGE DA PIPE LA STRUTTURA DATI CONTENENTE INFORMAZIONI SULLE COLLISIONI
            exit(0);                                                        //PIPE CHIUSA: TERMINA IL PROCESSO
        
        if(segnaliCollisioni.idPiantaUccisa==idPianta){                     //SE L'ID DELLA PIANTA UCCISA CORRISPONDE A QUELLO DEL PROCESSO
            pos_pianta.x=HIDE;                                              //SI NASCONDE LA PIANTA DALLA MAPPA
            scriviSuPipe(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));   //SI SCRIVONO SU PIPE LE COORDINATE PER NASCONDERE LA PIANTA
            initPianta(&pos_pianta, idPianta);                              //GENERA NUOVE COORDINATE 
            napms((rand()%MAX_INTERVALLO_PIANTA)+MIN_INTERVALLO_PIANTA);    //ATTENDE UN TEMPO CASUALE PRIMA DI COMUNICARE NUOVE COORDINATE
        }

        /* Reap the projectile child once it has exited, then the plant can fire
           again. See the same block in rana() for why the test is != 0. */
        if(pid_proiettile > 0 && waitpid(pid_proiettile, NULL, WNOHANG) != 0)
            pid_proiettile = -1;

        if(pid_proiettile < 0){                                             //SE PROIETTILE NON E' GIA' STATO SPARATO
            pid_proiettile=fork();                                          //ESEGUE FORK E AVVIA PROCESSO PROIETTILE
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0){                                        //AVVIO PROCESSO PROIETTILE E PASSAGGIO VALORE INTERVALLO E POSIZIONE PIANTA
                legaAlGenitore(pid_pianta);                                 //IL PROIETTILE NON DEVE SOPRAVVIVERE ALLA PIANTA
                proiettile(w_fd_coordinate, r_fd_segnali, pos_pianta, intervalloProiettile);
            }

            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                exit(1);
            }
        }
        scriviSuPipe(w_fd_coordinate,&pos_pianta,sizeof(pos_pianta));       //SCRITTURA SU PIPE DELLE COORDINATE DELLA PIANTA

        napms(PRINT_TIME_PIANTA);                                           //TEMPORIZZAZIONE DELL'ELABORAZIONE
    } 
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

    srand(getpid());                                                        //COME SEED SI E' SCELTO DI UTILIZZARE IL PID DEL PROCESSO
    struct posizione pos_proiettile;                                        //CONTIENE TUTTE LE INFORMAZIONI DEL PROIETTILE
    struct segnali segnaliCollisioni;                                       //CONTIENE LE INFORMAZIONI RIGUARDO LE COLLISIONI
  
    initProiettile(&pos_proiettile, pos_oggettoPartenza);                   //INIZIALIZZA LA STRUTTURA PER I DATI DEL PROIETTILE
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI

    napms(intervalloProiettile);                                            //INTERVALLO DEL PROIETTILE PRIMA DI ESSERE SPARATO (0 PER LA RANA)
    
    while(1) {
        if(!leggiDaPipe(r_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni)))//LEGGE DA PIPE LA STRUTTURA DATI CONTENENTE INFORMAZIONI SULLE COLLISIONI
            exit(0);                                                        //PIPE CHIUSA: TERMINA IL PROCESSO

        //SE PROIETTILE E' ARRIVATO AL BORDO O HA COLLISO
        if((pos_proiettile.y==HIDE) || (segnaliCollisioni.disattivaProiettileRana && pos_proiettile.idOggetto==ID_PROIETTILE_RANA) || (segnaliCollisioni.idProiettilePiantaColliso == pos_proiettile.idOggetto)){
            pos_proiettile.y=HIDE;                                          //NASCONDE PROIETTILE DA MAPPA
            scriviSuPipe(w_fd_coordinate,&pos_proiettile,sizeof(pos_proiettile)); //SCRITTURA SU PIPE DELLE COORDINATE DEL PROIETTILE NASCOSTO
            exit(0);                                                        //TERMINA IL PROCESSO
        }
        //ALTRIMENTI SI ESEGUE IL MOVIMENTO
        else if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)             //PROIETTILE DI RANA SI MUOVE VERSO L'ALTO
	        muoviSopra(&pos_proiettile);                                    
        else 
            muoviSotto(&pos_proiettile);                                    //PROIETTILE DI PIANTA SI MUOVE VERSO IL BASSO
        
        scriviSuPipe(w_fd_coordinate,&pos_proiettile,sizeof(pos_proiettile)); //SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/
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

    while (tempoResiduo>0)                                                  //CICLO FINO A QUANDO IL TEMPO E' MAGGIORE DI 0
    {
        scriviSuPipe(w_fd_timerManche,&tempoResiduo,sizeof(int));           //SCRIVE SU PIPE IL VALORE DEL TEMPO
        napms(ISTANTE);                                                     //1 SECONDO DI ATTESA
        tempoResiduo-=ISTANTE;                                              //SI SOTTRAE 1 UNITA' AL TEMPO RESIDUO
    }
    scriviSuPipe(w_fd_timerManche,&tempoResiduo,sizeof(int));               //SCRIVE SU PIPE IL VALORE DEL TEMPO
    exit(0);                                                                //TERMINA IL PROCESSO SE tempoResiduo==0
}



/**
 * @brief PROCESSO MANCHE CONTROL
 * 
 * @param w_fd_segnali          FILE DESCRIPTOR SCRITTURA PIPE SEGNALI COLLISIONI
 * @param r_fd_coordinate       FILE DESCRIPTOR LETTURA PIPE COORDINATE
 * @param r_fd_timerManche      FILE DESCRIPTOR LETTURA PIPE TEMPO RESIDUO MANCHE
 * @param playerInfo            STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 * @param infoWin               PUNTATORE FINESTRA PER STAMPARE INFORMAZIONI DI GIOCO
 * @param gameBox               PUNTATORE FINESTRA PER STAMPARE AREA DI GIOCO
 */
void mancheControl(int w_fd_segnali, int r_fd_coordinate, int r_fd_timerManche, struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox){

    struct posizione posizioni_entita[NUMERO_ENTITA];                       //STRUTTURA DATI PER MEMORIZZARE LE POSIZIONI DELLE ENTITA
    struct segnali segnaliCollisioni;                                       //STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI

    initPosizioniEntita(posizioni_entita);                                  //INIZIALIZZA LA STRUTTURA DATI PER LE POSIZIONI DELLE ENTITA
    initSegnaliCollisioni(&segnaliCollisioni);                              //INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER SEGNALARE COLLISIONI

    bool mancheAttiva=true;                                                 //SEGNALA CHE LA MANCHE E' INIZIATA
    int statusFineManche=INIT_VAL;                                          //INIZIALISSA LA VARIABILE PER LO STATUS DELLA MANCHE     

    while(mancheAttiva){
            
        aggiornaPosizioni(r_fd_coordinate, posizioni_entita);               //AGGIORNA LA STRUTTURA DATI CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA' (LEGGE DA PIPE COORDINATE)

        gestoreCollisioni(r_fd_timerManche, posizioni_entita, &segnaliCollisioni, playerInfo);//AGGIORNA LA STRUTTURA DATI CHE TIENE TRACCIA DELLE COLLISIONI TRA ENTITA' E LEGGE IL TEMPO MANCHE
           
        aggiornaGrafica(infoWin, gameBox, posizioni_entita, *playerInfo);   //STAMPA A VIDEO INFORMAZIONI DI GIOCO E OGGETTI

        mancheAttiva=controlloFineManche(*playerInfo, segnaliCollisioni, &statusFineManche);//CHECK DELLO STATO DELLA MANCHE
        
        scriviSuPipe(w_fd_segnali,&segnaliCollisioni,sizeof(segnaliCollisioni)); //SCRIVE SU PIPE LA STRUTTURA DATI AGGIORNATA PER LE COLLISIONI
    }
    
    salvaDatiFineManche(playerInfo, statusFineManche);                      //SALVA PUNTEGGIO ED IL SEGNALE DI FINE MANCHE SU UN FILE TEMPORANEO
    
    exit(0);                                                                //TERMINA IL PROCESSO
}