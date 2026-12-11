 #include "frogger_lib.h"

/* The terminal as the shell handed it over, taken before initscr(). */
static struct termios modoShell;
static volatile sig_atomic_t modoShellSalvato;

/* Cursor back on, attributes cleared, alternate screen left: the visible part
   of what endwin() emits. They are written by hand because a handler may only
   call async-signal-safe functions, and terminfo goes through stdio. A terminal
   that does not know these sequences ignores them, and the part that decides
   whether the shell is usable again is tcsetattr, which is on the safe list. */
static const char SEQUENZE_USCITA[] = "\033[?1049l\033[0m\033[?25h";


/**
 * @brief GESTORE DI SIGINT E SIGTERM
 *
 * @param segnale  NUMERO DEL SEGNALE RICEVUTO
 */
static void terminaSuSegnale(int segnale) {

  /* Nothing to kill here, and that is the whole difference from the process
     version: the threads live inside this process and go with it. Which thread
     runs this is up to the kernel, so the handler touches no game data. */

  /* No result is checked: the handler exits right after, whatever happens. */
  if (modoShellSalvato)
    (void)tcsetattr(STDIN_FILENO, TCSANOW, &modoShell);
  (void)write(STDOUT_FILENO, SEQUENZE_USCITA, sizeof(SEQUENZE_USCITA) - 1);

  /* 128 + segnale is the shell convention for "died because of this signal",
     and it says the exit was deliberate: the ncurses handler this one replaces
     exits with 1, which is what a failed run looks like. */
  _exit(128 + segnale);
}



/**
 * @brief INSTALLA IL GESTORE DI SIGINT E SIGTERM. VA CHIAMATA PRIMA DI initscr()
 */
void installaGestoreSegnali() {

  struct sigaction azione;

  /* Before initscr() for two reasons. The terminal has to be photographed while
     it still has the settings the shell will want back. And ncurses installs
     handlers for SIGINT and SIGTERM of its own, but only where it finds the
     default disposition, so whoever gets there first stays: those handlers do
     restore the terminal, but they exit with 1, which reads as a failed run. */
  modoShellSalvato = (tcgetattr(STDIN_FILENO, &modoShell) == 0);

  /* Constant, valid arguments: these calls cannot fail. */
  azione.sa_handler = terminaSuSegnale;
  azione.sa_flags = 0;
  /* Every signal blocked while the handler runs: it never returns, so a second
     signal arriving in the middle would only interrupt the cleanup. */
  (void)sigfillset(&azione.sa_mask);

  (void)sigaction(SIGINT, &azione, NULL);
  (void)sigaction(SIGTERM, &azione, NULL);
}



/**
 * @brief BLOCCA O SBLOCCA SIGWINCH NEL THREAD CHIAMANTE
 *
 * @param come  SIG_BLOCK O SIG_UNBLOCK
 */
void mascheraSigwinch(int come) {

  sigset_t insieme;

  /* Valid set and how: these calls cannot fail. */
  (void)sigemptyset(&insieme);
  (void)sigaddset(&insieme, SIGWINCH);
  (void)pthread_sigmask(come, &insieme, NULL);
}



/**
 * @brief STAMPA L'ERRORE RESO DA UNA FUNZIONE pthread, SE C'E'
 *
 * @param esito      VALORE RESO DALLA FUNZIONE: 0 SE NON CI SONO ERRORI
 * @param messaggio  PREFISSO DEL MESSAGGIO
 */
static void segnalaErrorePthread(int esito, const char *messaggio) {

  /* pthread functions return the error code instead of setting errno. */
  if (esito != 0) {
    errno = esito;
    perror(messaggio);
  }
}



/**
 * @brief STAMPA L'ERRORE RESO DA UNA FUNZIONE pthread, SE C'E', E TERMINA IL PROGRAMMA
 *
 * @param esito      VALORE RESO DALLA FUNZIONE: 0 SE NON CI SONO ERRORI
 * @param messaggio  PREFISSO DEL MESSAGGIO
 */
static void terminaSeErrorePthread(int esito, const char *messaggio) {

  if (esito != 0) {
    segnalaErrorePthread(esito, messaggio);
    exit(1);
  }
}



/**
 * @brief BLOCCA UN MUTEX. SE IL MUTEX NON E' VALIDO TERMINA IL PROGRAMMA
 *
 * @param mutex  MUTEX DA BLOCCARE
 */
void bloccaMutex(pthread_mutex_t *mutex) {
  terminaSeErrorePthread(pthread_mutex_lock(mutex), "ERRORE pthread_mutex_lock");
}



/**
 * @brief SBLOCCA UN MUTEX. SE IL MUTEX NON E' VALIDO TERMINA IL PROGRAMMA
 *
 * @param mutex  MUTEX DA SBLOCCARE
 */
void sbloccaMutex(pthread_mutex_t *mutex) {
  terminaSeErrorePthread(pthread_mutex_unlock(mutex), "ERRORE pthread_mutex_unlock");
}



/**
 * @brief CREA E GESTISCE I THREAD ATTIVI DURANTE UNA MANCHE 
 */
void gestoreThread() {

  pthread_t threads[NUMERO_THREADS];                      //ARRAY DI PUNTATORI PER I THREAD DA CREARE
  int idPianta[3], idFlusso[8];                           //ARRAY CHE CONTENGONO ID DELLE PIANTE E DEI FLUSSI PER IDENTIFICARE I COCCODRILLI
  
  /* SIGWINCH only for mancheControl, the thread inside ncurses: the threads below inherit it blocked. */
  mascheraSigwinch(SIG_BLOCK);

  initDatiThread();                                       //INIZIALIZZA I DATI PER LA COMUNICAZIONE FRA THREAD E SETTA DIREZIONE FLUSSI PARI THREAD COCCODRILLO

  while (1) {
    
    for (int i = 0; i < NUMERO_THREADS; i++) {            //AVVIO DI 14 THREAD

      switch (i) {

        //THREAD RANA
        case 0:
          terminaSeErrorePthread(pthread_create(&threads[i], NULL, rana, NULL), "ERRORE THREAD 'rana'");
          break;

        //THREAD COCCODRILLI
        case 1 ... 8:
          idFlusso[i-1]=i;
          terminaSeErrorePthread(pthread_create(&threads[i], NULL, coccodrillo, (void*)&idFlusso[i-1]), "ERRORE THREAD 'coccodrillo'");
          break;

        //THREAD PIANTE
        case 9 ... 11:
          idPianta[i-9]=i;
          terminaSeErrorePthread(pthread_create(&threads[i], NULL, pianta, (void*)&idPianta[i-9]), "ERRORE THREAD 'pianta'");
          break;

        //THREAD TIMER
        case 12:
          terminaSeErrorePthread(pthread_create(&threads[i], NULL, timerManche, NULL), "ERRORE THREAD 'timerManche'");
          break;
          
        //THREAD CONTROLLORE MANCHE
        case 13:
            terminaSeErrorePthread(pthread_create(&threads[i], NULL, mancheControl, NULL), "ERRORE THREAD 'mancheControl'");
          break;
      }
    }

    /* Joinable threads, not joined yet: join and cancel cannot fail. */
    (void)pthread_join(threads[NUMERO_THREADS-1], NULL);  //ATTENDE IL TERMINE DEL THREAD CONTROLLORE
    for (int i = 0; i < NUMERO_THREADS-1; i++) {
      (void)pthread_cancel(threads[i]);             //FORZA IL TERMINE DEGLI ALTRI THREAD
    }

    /* La cancellazione e' differita: la pthread_cancel qui sopra posta la
       richiesta e ritorna subito, e il thread muore al prossimo punto di
       cancellazione. Senza questa attesa le destroy piu' sotto girerebbero con
       tredici thread ancora vivi, dentro produciCoordinate o bloccati in
       sem_wait, che e' il difetto che A6 corregge. */
    for (int i = 0; i < NUMERO_THREADS-1; i++) {
      segnalaErrorePthread(pthread_join(threads[i], NULL), "ERRORE pthread_join");
    }

    /* I thread proiettile non stanno in threads[]: li creano i thread rana e
       pianta. Si attendono adesso e non prima, perche' solo adesso i creatori
       sono morti e attesi: nessuno puo' piu' scrivere proiettileCreato, e le
       join appena fatte rendono visibili qui le scritture che hanno fatto.
       La cancel serve perche' un proiettile bloccato in sem_wait non tornerebbe
       piu': mancheControl era l'unico consumatore del buffer ed e' gia' morto,
       quindi una join secca si incastrerebbe a ogni fine manche. */
    for (int i = 0; i < NUMERO_PROIETTILI; i++) {
      if (proiettileCreato[i]) {
        (void)pthread_cancel(threadProiettile[i]);  /* not joined yet: cannot fail */
        segnalaErrorePthread(pthread_join(threadProiettile[i], NULL), "ERRORE pthread_join proiettile");
        proiettileCreato[i]=false;
      }
    }

    /* No thread of the manche is left: SIGWINCH comes back to this thread. */
    mascheraSigwinch(SIG_UNBLOCK);

    //DISTRUGGE SEMAFORI
    segnalaErrorePthread(pthread_mutex_destroy(&mutex), "ERRORE pthread_mutex_destroy");
    segnalaErrorePthread(pthread_mutex_destroy(&mutex_rana), "ERRORE pthread_mutex_destroy");
    segnalaErrorePthread(pthread_mutex_destroy(&pause_mutex), "ERRORE pthread_mutex_destroy");
    if (sem_destroy(&empty) < 0)
      perror("ERRORE sem_destroy");
    if (sem_destroy(&full) < 0)
      perror("ERRORE sem_destroy");

    break;
  }
}



/**
 * @brief INIZIALIZZA I DATI PER LA COMUNICAZIONE FRA THREAD
 */
void initDatiThread(){

  //COME SEED UTILIZZO IL TEMPO
  srand(time(NULL)); 
  //SCELGO CASUALMENTE PRIMA DELL'INIZIO DELLA MANCHE LA DIREZIONE DE FLUSSI PARI         
  //VIENE SOMMATO 1 POICHE' LE MACRO CHE IDENTIFICANO LE DIREZIONI DESTRA E SINISTRA VALGONO 1 E 2.                           
  direzioneFlussiPari=(rand()%2)+1;                       

  //INIZIALIZZA SEMAFORO MUTEX PER UTILIZZO BUFFER COORDINATE
  terminaSeErrorePthread(pthread_mutex_init(&mutex, NULL), "ERRORE pthread_mutex_init");
  //INIZIALIZZA SEMAFORO MUTEX PER UTILIZZO STRUTTURA DATI RANA
  terminaSeErrorePthread(pthread_mutex_init(&mutex_rana, NULL), "ERRORE pthread_mutex_init");
  //INIZIALIZZA SEMAFORO MUTEX, E FLAG PER FUNZIONALITA' PAUSA DI GIOCO
  terminaSeErrorePthread(pthread_mutex_init(&pause_mutex, NULL), "ERRORE pthread_mutex_init");
  pause_flag = false;

  //NESSUN THREAD PROIETTILE DA ATTENDERE ALL'INIZIO DELLA MANCHE
  memset(proiettileCreato, 0, sizeof(proiettileCreato));

  //STATO DELLA MANCHE AZZERATO PRIMA DI CREARE I THREAD: LA pthread_create LO RENDE VISIBILE A TUTTI
  initSegnaliCollisioni();
  playerInfo.tempoResiduo=ISTANTE*TEMPO_MANCHE;
  
  //INIZIALIZZA SAMAFORI PER GESTIONE BUFFER VUOTO O PIENO
  if (sem_init(&empty, 0, BUFFER_SIZE) < 0 || sem_init(&full, 0, 0) < 0) {
    perror("ERRORE sem_init");
    exit(1);
  }


  //RESET BUFFER COORDINATE E INIZIALIZZAZIONE VARIABILI PER GESTIONE BUFFER
  memset(buffer_coordinate, 0, sizeof(buffer_coordinate));
  count = 0;  
  in = 0;     
  out = 0;    

  //INIZIALIZZA SEGNALE PER LO STATO DELLA MANCHE
  termineManche=false;
} 


/**
 * @brief ATTENDE UN SEMAFORO, ANCHE SE UN SEGNALE INTERROMPE L'ATTESA
 *
 * @param semaforo  SEMAFORO DA ATTENDERE
 */
static void attendiSemaforo(sem_t *semaforo) {

  /* Interrupted by a signal: wait again. */
  while (sem_wait(semaforo) < 0) {
    if (errno != EINTR) {
      perror("ERRORE sem_wait");
      exit(1);
    }
  }
}



/**
 * @brief INCREMENTA UN SEMAFORO. SE IL SEMAFORO NON E' VALIDO TERMINA IL PROGRAMMA
 *
 * @param semaforo  SEMAFORO DA INCREMENTARE
 */
static void segnalaSemaforo(sem_t *semaforo) {

  if (sem_post(semaforo) < 0) {
    perror("ERRORE sem_post");
    exit(1);
  }
}



/**
 * @brief PROCEDURA CHE INSERISCE NEL BUFFER COORDINATE LA STRUTTURA DATI PASSATA PER ARGOMENTO
 * 
 * @param oggetto STRUTTURA DATI DA INSERIRE NEL BUFFER COORDINATE
 */
void produciCoordinate(struct posizione oggetto){
  
  attendiSemaforo(&empty);                      //ATTENDE CHE NEL BUFFER CI SIA SPAZIO
  bloccaMutex(&mutex);                          //LOCK SUL MUTEX

  buffer_coordinate[in] = oggetto;              //PRODUCE UN DATO
  in = (in + 1) % BUFFER_SIZE;                  //AGGIORNA INDICE PROSSIMO ELEMENTO DA INSERIRE
  count++;                                      //INCREMENTA NUM ELEMENTI IN BUFFER

  sbloccaMutex(&mutex);                         //UNLOCK SUL MUTEX
  segnalaSemaforo(&full);                       //SEGNALA NUOVO ELEMENTO NEL BUFFER
}



/**
 * @brief PROCEDURA CHE PRELEVA DAL BUFFER COORDINATE LA STRUTTURA DATI RESA PER ARGOMENTO
 * 
 * @param oggetto PUNTATORE ALLA STRUTTURA DATI PRELEVATA DAL BUFFER
 */
void consumaCoordinate(struct posizione *oggetto){
  
  attendiSemaforo(&full);                       //ATTENDE CHE CI SIA UN ELEMENTO NEL BUFFER
  bloccaMutex(&mutex);                          //LOCK SUL MUTEX

  *oggetto = buffer_coordinate[out];            //CONSUMA UN DATO
  out = (out + 1) % BUFFER_SIZE;                //AGGIORNA INDICE PROSSIMO ELEMENTO DA PRELEVARE
  count--;                                      //DECREMENTA NUM ELEMENTI IN BUFFER

  sbloccaMutex(&mutex);                         //UNLOCK SUL MUTEX
  segnalaSemaforo(&empty);                      //SEGNALA SPAZIO LIBERO NEL BUFFER
}



/**
 * @brief PROCEDURA CHE PONE IN PAUSA LA MANCHE QUANDO CHIAMATA
 */
void pausaManche() {

  //MODIFICA IN MODO SICURO IL VALORE DEL FLAG
  bloccaMutex(&pause_mutex);
  pause_flag = !pause_flag;
  sbloccaMutex(&pause_mutex);
}