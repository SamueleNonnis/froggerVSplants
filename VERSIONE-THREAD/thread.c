 #include "frogger_lib.h"


/**
 * @brief 
 * 
 */
void gestoreThread() {

  pthread_t threads[NUMERO_THREADS];
  int idPianta[3], idFlusso[8];
  
  initDatiThread();

  while (1) {
    // Avvio dei thread
    for (int i = 0; i < NUMERO_THREADS; i++) {

      switch (i) {

        case 0:
          pthread_create(&threads[i], NULL, rana, NULL);
          break;

        case 1 ... 8:
          idFlusso[i-1]=i;
          pthread_create(&threads[i], NULL, coccodrillo, (void*)&idFlusso[i-1]);
          break;

        case 9 ... 11:
          idPianta[i-9]=i;
          pthread_create(&threads[i], NULL, pianta, (void*)&idPianta[i-9]);
          break;

        case 12: 
          pthread_create(&threads[i], NULL, timerManche, NULL);
          break;
          
        case 13:
          pthread_create(&threads[i], NULL, mancheControl, NULL);
          break;
      }
    }

    pthread_join(threads[NUMERO_THREADS-1], NULL);  //Attende il termine del thread controllore
    for (int i = 0; i < NUMERO_THREADS-1; i++) {
      pthread_cancel(threads[i]);                 //Forza il termine degli altri thread
    }

    while (proiettileAttivo[0] || proiettileAttivo[1] || proiettileAttivo[2] || proiettileAttivo[3])
    {
      ; //Attende il termine dei thread proiettili
    }
      
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond_consumer);
    pthread_cond_destroy(&cond_producer);

    break;
  }
}



/**
 * @brief 
 * 
 */
void initDatiThread(){

  pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
  pthread_cond_t cond_producer = PTHREAD_COND_INITIALIZER;
  pthread_cond_t cond_consumer = PTHREAD_COND_INITIALIZER;
    
  memset(buffer_coordinate, 0, sizeof(buffer_coordinate));
  count = 0;  // Numero di elementi nel buffer_coordinate
  in = 0;     // Indice del prossimo elemento da inserire
  out = 0;    // Indice del prossimo elemento da prelevare

  termineManche=false;
} 



/**
 * @brief 
 * 
 * @param oggetto 
 */
void produciCoordinate(struct posizione oggetto){
  pthread_mutex_lock(&mutex);

    while (count == BUFFER_SIZE) {
      pthread_cond_wait(&cond_producer, &mutex);
    }

      //Produci dato
      buffer_coordinate[in] = oggetto;
      in = (in + 1) % BUFFER_SIZE;
      count++;

    pthread_cond_signal(&cond_consumer);
  pthread_mutex_unlock(&mutex);
}




/**
 * @brief 
 * 
 * @param oggetto 
 */
void consumaCoordinate(struct posizione *oggetto){

  pthread_mutex_lock(&mutex);
    while (count == 0) {
      pthread_cond_wait(&cond_consumer, &mutex);
    }

      // Consuma dato
      *oggetto = buffer_coordinate[out];
      out = (out + 1) % BUFFER_SIZE;
      count--;

    pthread_cond_signal(&cond_producer);
  pthread_mutex_unlock(&mutex);
}





