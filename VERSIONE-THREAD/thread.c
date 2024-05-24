 #include "frogger_lib.h"

/**
 * @brief CREA E GESTISCE I THREAD ATTIVI DURANTE UNA MANCHE 
 */
void gestoreThread() {

  pthread_t threads[NUMERO_THREADS];                      //ARRAY DI PUNTATORI PER I THREAD DA CREARE
  int idPianta[3], idFlusso[8];                           //ARRAY CHE CONTENGONO ID DELLE PIANTE E DEI FLUSSI PER IDENTIFICARE I COCCODRILLI
  
  initDatiThread();                                       //INIZIALIZZA I DATI PER LA COMUNICAZIONE FRA THREAD

  while (1) {
    
    for (int i = 0; i < NUMERO_THREADS; i++) {            //AVVIO DI 14 THREAD

      switch (i) {

        //THREAD RANA
        case 0:
          pthread_create(&threads[i], NULL, rana, NULL);
          break;

        //THREAD COCCODRILLI
        case 1 ... 8:
          idFlusso[i-1]=i;
          pthread_create(&threads[i], NULL, coccodrillo, (void*)&idFlusso[i-1]);
          break;

        //THREAD PIANTE
        case 9 ... 11:
          idPianta[i-9]=i;
          pthread_create(&threads[i], NULL, pianta, (void*)&idPianta[i-9]);
          break;

        //THREAD TIMER
        case 12:
          pthread_create(&threads[i], NULL, timerManche, NULL);
          break;
          
        //THREAD CONTROLLORE MANCHE
        case 13:
          pthread_create(&threads[i], NULL, mancheControl, NULL);
          break;
      }
    }

    pthread_join(threads[NUMERO_THREADS-1], NULL);  //ATTENDE IL TERMINE DEL THREAD CONTROLLORE
    for (int i = 0; i < NUMERO_THREADS-1; i++) {
      pthread_cancel(threads[i]);                   //FORZA IL TERMINE DEGLI ALTRI THREAD
    }

    //ATTENDE IL TERMINE DEI THREAD PROIETTILE
    while (proiettileAttivo[0] || proiettileAttivo[1] || proiettileAttivo[2] || proiettileAttivo[3])
    {
      ;
    }
    
    //DISTRUGGE SEMAFORI E VARIABILI CONDIZIONALI
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond_consumer);
    pthread_cond_destroy(&cond_producer);

    break;
  }
}



/**
 * @brief INIZIALIZZA I DATI PER LA COMUNICAZIONE FRA THREAD
 */
void initDatiThread(){

  //INIZIALIZZA SEMAFORO E VARIABILI CONDIZIONALI
  pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
  pthread_cond_t cond_producer = PTHREAD_COND_INITIALIZER;
  pthread_cond_t cond_consumer = PTHREAD_COND_INITIALIZER;
  
  //RESET BUFFER COORDINATE E INIZIALIZZAZIONE VARIABILI PER GESTIONE BUFFER
  memset(buffer_coordinate, 0, sizeof(buffer_coordinate));
  count = 0;  
  in = 0;     
  out = 0;    

  //INIZIALIZZA SEGNALE PER LO STATO DELLA MANCHE
  termineManche=false;

  //INIZIALIZZA SEMAFORO, VARIABILI CONDIZIONALI E FLAG PER FUNZIONALITA' PAUSA DI GIOCO
  pthread_mutex_t pause_mutex = PTHREAD_MUTEX_INITIALIZER;
  pause_flag = false;
} 


/**
 * @brief PROCEDURA CHE INSERISCE NEL BUFFER COORDINATE LA STRUTTURA DATI PASSATA PER ARGOMENTO
 * 
 * @param oggetto STRUTTURA DATI DA INSERIRE NEL BUFFER COORDINATE
 */
void produciCoordinate(struct posizione oggetto){

  pthread_mutex_lock(&mutex);                     //LOCK SUL MUTEX
    while (count == BUFFER_SIZE) {                //ATTENDE SE BUFFER PIENO
      pthread_cond_wait(&cond_producer, &mutex);      
    }

      buffer_coordinate[in] = oggetto;            //PRODUCE UN DATO
      in = (in + 1) % BUFFER_SIZE;                //AGGIORNA INDICE PROSSIMO ELEMENTO DA INSERIRE
      count++;                                    //INCREMENTA NUM ELEMENTI IN BUFFER

    pthread_cond_signal(&cond_consumer);          //SEGNALA INSERIMENTO AL CONSUMATORE
  pthread_mutex_unlock(&mutex);                   //UNLOCK SUL MUTEX
}



/**
 * @brief PROCEDURA CHE PRELEVA DAL BUFFER COORDINATE LA STRUTTURA DATI RESA PER ARGOMENTO
 * 
 * @param oggetto PUNTATORE ALLA STRUTTURA DATI PRELEVATA DAL BUFFER
 */
void consumaCoordinate(struct posizione *oggetto){

  pthread_mutex_lock(&mutex);                     //LOCK SUL MUTEX
    while (count == 0) {                          //ATTENDE SE BUFFER VUOTO
      pthread_cond_wait(&cond_consumer, &mutex);
    }

      *oggetto = buffer_coordinate[out];          //CONSUMA UN DATO
      out = (out + 1) % BUFFER_SIZE;              //AGGIORNA INDICE PROSSIMO ELEMENTO DA PRELEVARE
      count--;                                    //DECREMENTA NUM ELEMENTI IN BUFFER

    pthread_cond_signal(&cond_producer);          //SEGNALA CONSUMO AL PRODUTTORE
  pthread_mutex_unlock(&mutex);                   //UNLOCK SUL MUTEX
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