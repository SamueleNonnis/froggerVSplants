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
  if (modoShellSalvato)
    tcsetattr(STDIN_FILENO, TCSANOW, &modoShell);
  write(STDOUT_FILENO, SEQUENZE_USCITA, sizeof(SEQUENZE_USCITA) - 1);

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

  azione.sa_handler = terminaSuSegnale;
  azione.sa_flags = 0;
  /* Every signal blocked while the handler runs: it never returns, so a second
     signal arriving in the middle would only interrupt the cleanup. */
  sigfillset(&azione.sa_mask);

  sigaction(SIGINT, &azione, NULL);
  sigaction(SIGTERM, &azione, NULL);
}



/**
 * @brief CREA E GESTISCE I THREAD ATTIVI DURANTE UNA MANCHE 
 */
void gestoreThread() {

  pthread_t threads[NUMERO_THREADS];                      //ARRAY DI PUNTATORI PER I THREAD DA CREARE
  int idPianta[3], idFlusso[8];                           //ARRAY CHE CONTENGONO ID DELLE PIANTE E DEI FLUSSI PER IDENTIFICARE I COCCODRILLI
  
  initDatiThread();                                       //INIZIALIZZA I DATI PER LA COMUNICAZIONE FRA THREAD E SETTA DIREZIONE FLUSSI PARI THREAD COCCODRILLO

  while (1) {
    
    for (int i = 0; i < NUMERO_THREADS; i++) {            //AVVIO DI 14 THREAD

      switch (i) {

        //THREAD RANA
        case 0:
          if(pthread_create(&threads[i], NULL, rana, NULL) != 0) {
              perror("ERRORE THREAD 'rana'");
              exit(1);
          } 
          break;

        //THREAD COCCODRILLI
        case 1 ... 8:
          idFlusso[i-1]=i;
          if(pthread_create(&threads[i], NULL, coccodrillo, (void*)&idFlusso[i-1]) != 0) {
              perror("ERRORE THREAD 'coccodrillo'");
              exit(1);
          } 
          break;

        //THREAD PIANTE
        case 9 ... 11:
          idPianta[i-9]=i;
          if(pthread_create(&threads[i], NULL, pianta, (void*)&idPianta[i-9]) != 0) {
              perror("ERRORE THREAD 'pianta'");
              exit(1);
          } 
          break;

        //THREAD TIMER
        case 12:
          if(pthread_create(&threads[i], NULL, timerManche, NULL) != 0) {
              perror("ERRORE THREAD 'timerManche'");
              exit(1);
          } 
          break;
          
        //THREAD CONTROLLORE MANCHE
        case 13:
            if(pthread_create(&threads[i], NULL, mancheControl, NULL) != 0) {
              perror("ERRORE THREAD 'mancheControl'");
              exit(1);
            } 
          break;
      }
    }

    pthread_join(threads[NUMERO_THREADS-1], NULL);  //ATTENDE IL TERMINE DEL THREAD CONTROLLORE
    for (int i = 0; i < NUMERO_THREADS-1; i++) {
      pthread_cancel(threads[i]);                   //FORZA IL TERMINE DEGLI ALTRI THREAD
    }

    /* La cancellazione e' differita: la pthread_cancel qui sopra posta la
       richiesta e ritorna subito, e il thread muore al prossimo punto di
       cancellazione. Senza questa attesa le destroy piu' sotto girerebbero con
       tredici thread ancora vivi, dentro produciCoordinate o bloccati in
       sem_wait, che e' il difetto che A6 corregge. */
    for (int i = 0; i < NUMERO_THREADS-1; i++) {
      if (pthread_join(threads[i], NULL) != 0)
        perror("ERRORE pthread_join");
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
        pthread_cancel(threadProiettile[i]);
        if (pthread_join(threadProiettile[i], NULL) != 0)
          perror("ERRORE pthread_join proiettile");
        proiettileCreato[i]=false;
      }
    }

    //DISTRUGGE SEMAFORI
    pthread_mutex_destroy(&mutex);
    pthread_mutex_destroy(&mutex_rana);
    pthread_mutex_destroy(&pause_mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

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
  pthread_mutex_init(&mutex, NULL);
  //INIZIALIZZA SEMAFORO MUTEX PER UTILIZZO STRUTTURA DATI RANA
  pthread_mutex_init(&mutex_rana, NULL);
  //INIZIALIZZA SEMAFORO MUTEX, E FLAG PER FUNZIONALITA' PAUSA DI GIOCO
  pthread_mutex_init(&pause_mutex, NULL);
  pause_flag = false;

  //NESSUN THREAD PROIETTILE DA ATTENDERE ALL'INIZIO DELLA MANCHE
  memset(proiettileCreato, 0, sizeof(proiettileCreato));
  
  //INIZIALIZZA SAMAFORI PER GESTIONE BUFFER VUOTO O PIENO
  sem_init(&empty, 0, BUFFER_SIZE);
  sem_init(&full, 0, 0);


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
 * @brief PROCEDURA CHE INSERISCE NEL BUFFER COORDINATE LA STRUTTURA DATI PASSATA PER ARGOMENTO
 * 
 * @param oggetto STRUTTURA DATI DA INSERIRE NEL BUFFER COORDINATE
 */
void produciCoordinate(struct posizione oggetto){
  
  attendiSemaforo(&empty);                      //ATTENDE CHE NEL BUFFER CI SIA SPAZIO
  pthread_mutex_lock(&mutex);                   //LOCK SUL MUTEX

  buffer_coordinate[in] = oggetto;              //PRODUCE UN DATO
  in = (in + 1) % BUFFER_SIZE;                  //AGGIORNA INDICE PROSSIMO ELEMENTO DA INSERIRE
  count++;                                      //INCREMENTA NUM ELEMENTI IN BUFFER

  pthread_mutex_unlock(&mutex);                 //UNLOCK SUL MUTEX
  sem_post(&full);                              //SEGNALA NUOVO ELEMENTO NEL BUFFER
}



/**
 * @brief PROCEDURA CHE PRELEVA DAL BUFFER COORDINATE LA STRUTTURA DATI RESA PER ARGOMENTO
 * 
 * @param oggetto PUNTATORE ALLA STRUTTURA DATI PRELEVATA DAL BUFFER
 */
void consumaCoordinate(struct posizione *oggetto){
  
  attendiSemaforo(&full);                       //ATTENDE CHE CI SIA UN ELEMENTO NEL BUFFER
  pthread_mutex_lock(&mutex);                   //LOCK SUL MUTEX

  *oggetto = buffer_coordinate[out];            //CONSUMA UN DATO
  out = (out + 1) % BUFFER_SIZE;                //AGGIORNA INDICE PROSSIMO ELEMENTO DA PRELEVARE
  count--;                                      //DECREMENTA NUM ELEMENTI IN BUFFER

  pthread_mutex_unlock(&mutex);                 //UNLOCK SUL MUTEX
  sem_post(&empty);                             //SEGNALA SPAZIO LIBERO NEL BUFFER
}



/**
 * @brief PROCEDURA CHE PONE IN PAUSA LA MANCHE QUANDO CHIAMATA
 */
void pausaManche() {

  //MODIFICA IN MODO SICURO IL VALORE DEL FLAG
  pthread_mutex_lock(&pause_mutex);
  pause_flag = !pause_flag;
  pthread_mutex_unlock(&pause_mutex);
}