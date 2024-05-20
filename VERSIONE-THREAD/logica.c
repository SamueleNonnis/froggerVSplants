 #include "frogger_lib.h"




/**
 * @brief INIZIALIZZA LA STRUTTURA DATI CHE CONTIENE LE COORDINATE DELLA RANA CON LE COORDINATE E L'ID
 * 
 * @param rana STRUTTURA DATI DA INIZIALIZZARE
 */
void initRana(struct posizione *rana){
  rana->idOggetto=ID_RANA;
  rana->x=START_X_RANA;
  rana->y=START_Y_RANA;
  rana->intervalloProiettile=0;
}


/**
 * @brief 
 * 
 * @param proiettile 
 */
void initProiettile(struct posizione *proiettile, struct posizione pos_oggettoPartenza){

  if(pos_oggettoPartenza.idOggetto==ID_RANA)
    proiettile->idOggetto=ID_PROIETTILE_RANA;
  else if(pos_oggettoPartenza.idOggetto>=ID_PIANTA_1 && pos_oggettoPartenza.idOggetto<=ID_PIANTA_3)
    proiettile->idOggetto=pos_oggettoPartenza.idOggetto+10;                                           /*L'ID DEL PROIETTILE RELATIVO ALLA PIANTA È UGUALE ALL'ID DELLA PIANTA+10*/
  
  
  proiettile->x=pos_oggettoPartenza.x+2;
  proiettile->y=pos_oggettoPartenza.y;
}


/**
 * @brief INIZIALIZZA LA POSIZIONE DEL COCCODRILLO, ED IL TIPO DI COCCODRILLO, IN BASE AL FLUSSO E RESTITUISCE IL VALORE DELLA DIREZIONE
 * 
 * @param coccodrillo STRUTTURA DATI CONTENENTE COORDINATE DEL COCCODRILLO
 * @return int VALORE INTERO CHE DEFINISCE LA DIREZIONE 
 */
void initCoccodrillo(struct posizione *coccodrillo, int flusso){

  //MINORE CASUALITA PER RENDERE IL GIOCO REALMENTE GIOCABILE
   if (flusso % 2 == 0) {
        // Se il flusso è pari,  assegna una maggiore probabilità di andare a sinistra
         coccodrillo->direzione = (rand() % 100 < 1) ? VERSO_DESTRA : VERSO_SINISTRA;
    } else {
        // Se il flusso è dispari, assegna una maggiore probabilità di andare a destra
        // Ad esempio, possiamo usare un valore casuale tra 0 e 99 e controllare se è inferiore a 70
         coccodrillo->direzione = (rand() % 100 < 99) ? VERSO_DESTRA : VERSO_SINISTRA;
    }
  //coccodrillo->direzione = (rand()%VERSO_SINISTRA)+VERSO_DESTRA;            /*DIREZIONE STABILITA CASUALMENTE INDIPENDENTEMENTE DAL FLUSSO*/

  setTipoCoccodrillo(coccodrillo);
  
  for (int i = PRIMO_FLUSSO, y = Y_PRIMOFLUSSO; i <= OTTAVO_FLUSSO; i++, y-=PASSOY)
  {
    if(i == flusso){
      coccodrillo->y=y;
      if(coccodrillo->direzione==VERSO_DESTRA)
        coccodrillo->x=COCCODRILLO_START_DX;
      else
        coccodrillo->x=COCCODRILLO_START_SX;
    }
  }
}


/**
 * @brief Set the Tipo Coccodrillo object
 * 
 * @param coccodrillo 
 * @param tipo 
 */
void setTipoCoccodrillo(struct posizione *coccodrillo){

  coccodrillo->tipo = (rand() % 100 < PROBABILITA_NEMICI) ? NEMICO : BUONO;
  int coordinateImmersione[16];
  for (int i = 0, x=31; i < 16; i++, x+=5)
    coordinateImmersione[i]=x;

  if(coccodrillo->tipo==BUONO){
    if(coccodrillo->direzione==VERSO_DESTRA)
      coccodrillo->idOggetto=1;
    else
      coccodrillo->idOggetto=2;
  }
  else{
    if(coccodrillo->direzione==VERSO_DESTRA)
      coccodrillo->idOggetto=3;
    else
      coccodrillo->idOggetto=4;
    do{
      coccodrillo->x_immersione = coordinateImmersione[(rand()%16)+0];
    }while(coccodrillo->x_immersione%2==0);
    
  }
}


/**
 * @brief  Genera il timeout in base al flusso
 * 
 * @param timeout 
 * @param flusso 
 */
void initTimeoutCoccodrillo(int *timeout, int flusso){
  //timeout = (rand()%MAX_VELOCITA_C)+MIN_VELOCITA_C;            /*TIMEOtT STABILITO CASUALMENTE INDIPENDENTEMENTE DAL FLUSSO*/

  switch (flusso)
  {
  case 1:
  case 8:
    *timeout = (rand() % (MAX_VELOCITA_1) + MIN_VELOCITA_1);
    break;
  
  case 2:
  case 7:
      *timeout = (rand() % (MAX_VELOCITA_2) + MIN_VELOCITA_2);
    break;

  case 3:
  case 6:
      *timeout = (rand() % (MAX_VELOCITA_3) + MIN_VELOCITA_3);
    break;

  case 4:
  case 5:
      *timeout = (rand() % (MAX_VELOCITA_4) + MIN_VELOCITA_4);
    break;
  default:
    break;
  }
}


/**
 * @brief 
 * 
 * @param proiettile 
 */
void initPianta(struct posizione *pianta, int id){

  pianta->intervalloProiettile=(rand()%MAX_INTERVALLO_P)+MIN_INTERVALLO_P;

  int coordinatePiante[24];
  for (int i = 0, x=6; i < 24; i++, x+=5)
    coordinatePiante[i]=x;

  pianta->idOggetto=id;
  pianta->y=(rand()%4)+6;
  if(pianta->y==8)
    pianta->y--;

  switch (id)
  {
    case ID_PIANTA_1:
        pianta->x=coordinatePiante[(rand()%8)+0];  
      break;

    case ID_PIANTA_2:
        pianta->x=coordinatePiante[(rand()%8)+8];
      break;
    
    case ID_PIANTA_3:
        pianta->x=coordinatePiante[(rand()%8)+16];  
      break;

    default:
      break;
  }

}


/**
 * @brief 
 * 
 * @param posizioni_entita 
 */
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]){

  memset(posizioni_entita, 0, sizeof(struct posizione)*NUMERO_ENTITA);

  for (int i = 0; i < NUMERO_ENTITA; i++)
  {
    posizioni_entita->direzione=INIT_VAL;
    posizioni_entita->idOggetto=INIT_VAL;
    posizioni_entita->tipo=INIT_VAL;
    posizioni_entita->x=INIT_VAL;
    posizioni_entita->y=INIT_VAL;
    posizioni_entita->x_immersione=INIT_VAL;
  }
  
}


/**
 * @brief 
 * 
 * @param direzione 
 * @param i 
 * @param pos_coccodrillo 
 * @param idCoccodrillo 
 * @return true 
 * @return false 
 */
bool animazioneCoccodrillo(int timeout, int *i, struct posizione *pos_coccodrillo, int *idCoccodrillo){

  bool animazione = false, azzera=false;

  if((pos_coccodrillo->tipo==NEMICO && pos_coccodrillo->x == pos_coccodrillo->x_immersione) 
    ||(pos_coccodrillo->x + LUNGHEZZA_COCCODRILLO >= X_PLAYGROUND) 
    ||(pos_coccodrillo->x <= BORDO_SINISTRO+1))
  {
      animazione=true;
            
      if(*i%2==0)
        pos_coccodrillo->idOggetto=ID_SPAZIO_VUOTO;
      if(*i%2!=0 && *i!= 9)
        pos_coccodrillo->idOggetto=*idCoccodrillo;
      if(*i==9)
        pos_coccodrillo->idOggetto=ANNEGA_RANA;
      if(*i>9){
        animazione=false;
        *i=0;
        setTipoCoccodrillo(pos_coccodrillo);
        *idCoccodrillo=pos_coccodrillo->idOggetto;

        if(pos_coccodrillo->direzione==1)
          pos_coccodrillo->x = COCCODRILLO_START_DX;
        else if(pos_coccodrillo->direzione==2)
          pos_coccodrillo->x = COCCODRILLO_START_SX;

        napms((rand()%400)+200);
      }
    
    (*i)++;
    napms(TIMEOUT_ANIMAZIONE);
  }
  else{
    *i=0;
    napms(timeout);       
  }

  return animazione;
}


/**
 * @brief PROCEDURA CHE AGGIORNA IL VETTORE "posizioni_entita" CON LE NUOVE POSIZIONI COMUNICATE
 *        DAI PROCESSI ALLA PIPE, CON LA STRUTTURA "valore_letto"
 * 
 * @param valore_letto DATI APPENA LETTI DALLA PIPE
 * @param posizioni_entita VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA"
 */
void aggiornaPosizioni(struct posizione posizioni_entita[NUMERO_ENTITA]){

  struct posizione valore_letto;
  consumaCoordinate(&valore_letto);

  if(valore_letto.idOggetto==ID_RANA){         
    posizioni_entita[0].idOggetto=valore_letto.idOggetto;
    posizioni_entita[0].x=valore_letto.x;
    posizioni_entita[0].y=valore_letto.y;
  }
  else if(valore_letto.idOggetto==ID_PROIETTILE_RANA){
    posizioni_entita[1].idOggetto=valore_letto.idOggetto; 
    posizioni_entita[1].x=valore_letto.x;
    posizioni_entita[1].y=valore_letto.y;
  }
  else if(valore_letto.idOggetto>=ID_PROIETTILE_PIANTA_1 && valore_letto.idOggetto<=ID_PROIETTILE_PIANTA_3){
    for (int id=ID_PROIETTILE_PIANTA_3, indice=2; id >= ID_PROIETTILE_PIANTA_1; id--, indice++){
      if (valore_letto.idOggetto==id){
        posizioni_entita[indice].idOggetto=valore_letto.idOggetto;  
        posizioni_entita[indice].x=valore_letto.x;
        posizioni_entita[indice].y=valore_letto.y;
      }
    }
  }
  else if(valore_letto.idOggetto>=ID_PIANTA_1 && valore_letto.idOggetto<=ID_PIANTA_3){
    for (int id=ID_PIANTA_1, indice=5; id <= ID_PIANTA_3; id++, indice++){
      if (valore_letto.idOggetto==id){
        posizioni_entita[indice].idOggetto=valore_letto.idOggetto;  
        posizioni_entita[indice].x=valore_letto.x;
        posizioni_entita[indice].y=valore_letto.y;
      }
    }
  }
  else if(valore_letto.idOggetto==ID_SPAZIO_VUOTO || (valore_letto.idOggetto>=ID_BUONO_DX && valore_letto.idOggetto<=ID_NEMICO_SX)){
    for (int y=Y_PRIMOFLUSSO, indice=8; y >= Y_OTTAVOFLUSSO; y-=3, indice++){
      if (valore_letto.y==y){
        posizioni_entita[indice].idOggetto=valore_letto.idOggetto;  
        posizioni_entita[indice].x=valore_letto.x;
        posizioni_entita[indice].y=valore_letto.y;
        posizioni_entita[indice].direzione=valore_letto.direzione;
        posizioni_entita[indice].tipo=valore_letto.tipo;
      }
    }
  }
}


void initSegnaliCollisioni(){
  segnaliCollisioni.idCoccodrilloTrasportoRana=-1;
  segnaliCollisioni.direzioneTrasporto=0;
  segnaliCollisioni.y_ranaSalita=INIT_VAL;
  segnaliCollisioni.x_ranaSalita=INIT_VAL;

  segnaliCollisioni.disattivaProiettileRana=false;

  segnaliCollisioni.nemicoColpito=INIT_VAL;

  segnaliCollisioni.disattivaProiettilePianta=false;
  segnaliCollisioni.idProiettilePianta=INIT_VAL;

  segnaliCollisioni.idPiantaUccisa=INIT_VAL;

  segnaliCollisioni.ranaAnnegata=false;
  segnaliCollisioni.idTanaChiusa=INIT_VAL;

  for (int i = 0; i < 9; i++)
    segnaliCollisioni.flagPuntiProgresso[i]=false;
  
}




/**
 * @brief FUNZIONE CHE RILEVA SOVRAPPOSIZIONE TRA L'OGGETTO RANA E ALBERO
 * 
 * @param albero STRUTTURA DATI CONTENENTE LA POSIZIONE DELL'ALBERO
 * @param rana STRUTTURA DATI CONTENENTE LA POSIZIONE DELLA RANA
 * @return TRUE SE RANA SOPRA ALBERO 
 * @return FALSE SE RANA FUORI DALL'ALBERO 
 */
bool isSopraCoccodrillo(struct posizione coccodrillo, struct posizione rana){

  if((coccodrillo.idOggetto>=ID_BUONO_DX && coccodrillo.idOggetto<=ID_NEMICO_SX) || coccodrillo.idOggetto==ID_SPAZIO_VUOTO){
    if(coccodrillo.y==rana.y){

      if(rana.x>=coccodrillo.x && rana.x+4 <= coccodrillo.x+14)
        return true;
    }
  }

  return false;
}


/**
 * @brief RILEVA SE L'ENTITA RANA HA EFFETTUATO L'INGRESSO IN UNA DELLE 5 TANE
 * 
 * @param rana STRUTTURA DATI CHE RAPPRESENTA ENTITA RANA
 * @return int [0] SE NON RILEVA INGRESSI NELLE TANE - [1-5] SE RILEVA INGRESSO IN UNA DELLE 5 TANE
 */
int rilevaTana(struct posizione rana){

  /*RILEVA SE LA RANA SI TROVA NELLA COORDINATA VERTICALE DELLE TANE*/
  if (rana.y == COORDINATA_TANE_Y){

    if (rana.x==PRIMA_TANA_X1 || rana.x==PRIMA_TANA_X2)
      return 1;

    else if (rana.x==SECONDA_TANA_X1 || rana.x==SECONDA_TANA_X2)
      return 2;
    
    else if (rana.x==TERZA_TANA_X1 || rana.x==TERZA_TANA_X2)
      return 3;
    
    else if (rana.x==QUARTA_TANA_X1 || rana.x==QUARTA_TANA_X2)
      return 4;
    
    else if (rana.x==QUINTA_TANA_X1 || rana.x==QUINTA_TANA_X2)
      return 5;
  }
  else  
    return -1;
}


void debug(WINDOW* finestra, int x){
  mvwprintw(finestra, 2, 3, "x- %d", x);
  wrefresh(finestra);
}

/**
 * @brief PROCEDURA CHE INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER LE INFORMAZIONI DI GIOCO
 *        CON LE INFORMAZIONI DI GIOCO INIZIALI
 */
void initPlayerInfo(){
  playerInfo.vite=NUMERO_VITE;
  playerInfo.taneRimaste=NUMERO_TANE;
  playerInfo.tempoResiduo=TEMPO_MANCHE;
  playerInfo.punteggio=PUNTEGGIO_INIZIALE;

  for (int i = 0; i < 5; i++)
    playerInfo.schemaTane[i]=0;

}

void initSegnaliManche(){
  playerInfo.segnaliManche.ranaMorta=false;
  playerInfo.segnaliManche.tempoScaduto=false;
  playerInfo.segnaliManche.tanaChiusa=false;
  playerInfo.segnaliManche.idTanaChiusa=INIT_VAL;
}

/**
 * @brief 
 * 
 * @param playerInfo 
 * @return true 
 * @return false 
 */
bool checkPunteggio(){

  if(playerInfo.vite==0 || playerInfo.taneRimaste==0)
    return true;
}


/**
 * @brief 
 * 
 * @param playerInfo 
 */
void calcolaPunteggio(){
  if(playerInfo.segnaliManche.ranaMorta==true)
    playerInfo.vite--;
  else if(playerInfo.segnaliManche.tempoScaduto==true)
    playerInfo.vite--;
  else if(playerInfo.segnaliManche.tanaChiusa==true){
    playerInfo.taneRimaste--;
    playerInfo.schemaTane[playerInfo.segnaliManche.idTanaChiusa-1]=1;
  }

}



/**
 * @brief 
 * 
 * @param r_fd_timerManche 
 * @param playerInfo 
 * @param segnaliCollisioni 
 * @param status 
 * @return true 
 * @return false 
 */
bool controlloFineManche(){

  if(segnaliCollisioni.ranaAnnegata){
    playerInfo.segnaliManche.ranaMorta=true;
    
    return false;
  }
  else if (segnaliCollisioni.idTanaChiusa>0)
  {
    playerInfo.segnaliManche.tanaChiusa=true;
    playerInfo.segnaliManche.idTanaChiusa=segnaliCollisioni.idTanaChiusa;
    return false;  
  }
  else if (playerInfo.tempoResiduo==0)
  {
    playerInfo.segnaliManche.tempoScaduto=true;
    return false;  
  }

  return true;
}



/**
 * @brief 
 * 
 * @param posizioni_entita 
 * @param fd_segnali 
 */
void gestoreCollisioni(struct posizione posizioni_entita[NUMERO_ENTITA]){

  //CONTROLLA SE LA RANA VIENE TRASPORTATA DA UN COCCODRILLO
  segnaliCollisioni.idCoccodrilloTrasportoRana=-1;
  for (int i = 8; i <= 15; i++)
  {
    if(isSopraCoccodrillo(posizioni_entita[i], posizioni_entita[0])){

      //RANA ANNEGA SE E' SOPRA UN COCCODRILLO CHE SI IMMERGE
      if(posizioni_entita[i].idOggetto==ANNEGA_RANA){
        segnaliCollisioni.ranaAnnegata=true;
      }
      else{
        segnaliCollisioni.idCoccodrilloTrasportoRana=i-7;
        segnaliCollisioni.y_ranaSalita=posizioni_entita[0].y;
        segnaliCollisioni.x_ranaSalita=posizioni_entita[0].x;
      }
    }
  }
  //RANA ANNEGA SE CADE IN ACQUA
  if(segnaliCollisioni.idCoccodrilloTrasportoRana==-1 && posizioni_entita[0].y <= 32 && posizioni_entita[0].y >= 11){
    segnaliCollisioni.ranaAnnegata=true;
    playerInfo.punteggio-=1;
  }
  /*
  //SE IL PROIETTILE NON E' STATO SPARATO O E' STATO RESETTATO, SI PONE A FALSE IL BOOLEANO
  if(posizioni_entita[1].y==-1){
    segnaliCollisioni.disattivaProiettileRana=false;
  }
  
  //SE PROIETTILE COLLIDE CON COCCODRILLO BUONO VIENE DISTRUTTO
  for (int i = 8; i <= 15; i++)
  {
    if(posizioni_entita[i].idOggetto==ID_BUONO_DX || posizioni_entita[i].idOggetto==ID_BUONO_SX)
      if(posizioni_entita[1].y >= posizioni_entita[i].y && posizioni_entita[1].y <= posizioni_entita[i].y)
        if(posizioni_entita[1].x+2 >= posizioni_entita[i].x && posizioni_entita[1].x+2 <= posizioni_entita[i].x+14)
          segnaliCollisioni.disattivaProiettileRana=true;
  }
  //SE IL COCCODRILLO E' GIA' STATO CONVERTITO IN BUONO SI REINIZIALIZZANO I PARAMETRI
  if(posizioni_entita[segnaliCollisioni.nemicoColpito].tipo==1){
    segnaliCollisioni.nemicoColpito=INIT_VAL;
  }
  //SE PROIETTILE COLLIDE CON COCCODRILLO NEMICO QUESTO DIVIENE BUONO
  for (int i = 8; i <= 15; i++)
  {
    if(posizioni_entita[i].idOggetto==ID_NEMICO_DX || posizioni_entita[i].idOggetto==ID_NEMICO_SX)
      if(posizioni_entita[1].y >= posizioni_entita[i].y && posizioni_entita[1].y <= posizioni_entita[i].y)
        if(posizioni_entita[1].x+2 >= posizioni_entita[i].x && posizioni_entita[1].x+2 <= posizioni_entita[i].x+14){
          segnaliCollisioni.disattivaProiettileRana=true;
          segnaliCollisioni.nemicoColpito=i-7;
        }
  }
  //SE PROIETTILE DI PIANTA HA COLLISO VENGONO REINIZIALIZZATI I PARAMETRI
  for (int i = 2; i < 5; i++)
  {
    if(posizioni_entita[i].idOggetto==segnaliCollisioni.idProiettilePianta && posizioni_entita[i].x==-1){
      segnaliCollisioni.disattivaProiettilePianta=false;
      segnaliCollisioni.idProiettilePianta=INIT_VAL;
    }
  }
  //SE PROIETTILE DI RANA E PIANTA COLLIDONO, ENTRAMBI SI DISTRUGGONO
  for (int indice=2; indice<5; indice++){
      
      if(posizioni_entita[1].y == posizioni_entita[indice].y){
        if(posizioni_entita[1].x == posizioni_entita[indice].x){
          segnaliCollisioni.disattivaProiettileRana=true;
          segnaliCollisioni.disattivaProiettilePianta=true;
          segnaliCollisioni.idProiettilePianta=posizioni_entita[indice].idOggetto;
        }
      }
  } 
  //SE PROIETTILE DI PIANTA COLPISCE RANA, RANA ANNEGA E PROIETTILE DISTRUTTO
  for (int id=ID_PROIETTILE_PIANTA_3, indice=2; id >= ID_PROIETTILE_PIANTA_1; id--, indice++){
      if(posizioni_entita[0].y == posizioni_entita[indice].y){
        if(posizioni_entita[0].x+2 == posizioni_entita[indice].x){
          segnaliCollisioni.disattivaProiettilePianta=true;
          segnaliCollisioni.idProiettilePianta=id;
          segnaliCollisioni.ranaAnnegata=true;
        }
      }
  } 
  //SE RANA COLPISCE PIANTA RANA MUORE
  for (int indice=5; indice < 8; indice++){
      if(posizioni_entita[indice].y > posizioni_entita[0].y && posizioni_entita[indice].y <= posizioni_entita[0].y+2){
        if(posizioni_entita[indice].x==posizioni_entita[0].x){
          segnaliCollisioni.ranaAnnegata=true;
          playerInfo.punteggio-=2;
        }
      }
  } 
  //SE RANA COLPISCE PIANTA CON PROIETTILE ESSA MUORE
  for (int indice=5; indice < 8; indice++){
      if(posizioni_entita[indice].y == posizioni_entita[1].y){
        if(posizioni_entita[indice].x+2==posizioni_entita[1].x){
          segnaliCollisioni.idPiantaUccisa=posizioni_entita[indice].idOggetto;
          segnaliCollisioni.disattivaProiettileRana=true;
        }
      }
  } 
  //SE LA PIANTA E' STATA COLPITA SI RIPRISTINANO LE VARIABILI E RANA +2 PUNTI
  if(posizioni_entita[segnaliCollisioni.idPiantaUccisa-6].x == -1){
    segnaliCollisioni.idPiantaUccisa=INIT_VAL;
    playerInfo.punteggio+=2;
  }
  //RANA ANNEGA SE ENTRA IN TANA GIÀ CHIUSA E PERDE 2 PUNTI
  segnaliCollisioni.idTanaChiusa=rilevaTana(posizioni_entita[0]);
  if(playerInfo.schemaTane[segnaliCollisioni.idTanaChiusa-1]==1){
    segnaliCollisioni.ranaAnnegata=true;
    playerInfo.punteggio-=2;
  }
  //2 PUNTI SE ENTRA IN UNA TANA APERTA
  else if(segnaliCollisioni.idTanaChiusa>0){
    playerInfo.punteggio+=2;
  }
  //ATTRIBUISCE I PUNTI PROGRESSO E SEGNALA IL LORO RAGGIUNGIMENTO PER SOMMARLI UNA SOLA VOLTA
  for (int y = START_Y_RANA-PASSOY, index=0; index < 8; y-=PASSOY, index++)
  {
    if(posizioni_entita[0].y == y && !segnaliCollisioni.flagPuntiProgresso[index] &&  y%2==0 ){
      segnaliCollisioni.flagPuntiProgresso[index]=true;
      playerInfo.punteggio+=1;
    }
  }
  */

}


void produciCoordinate(struct posizione oggetto){
        pthread_mutex_lock(&mutex);

            while (count == BUFFER_SIZE) {
                pthread_cond_wait(&cond_producer, &mutex);
            }

                // Produci dato
                buffer_coordinate[in] = oggetto;
                in = (in + 1) % BUFFER_SIZE;

                count++;

            pthread_cond_signal(&cond_consumer);
        pthread_mutex_unlock(&mutex);
}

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


pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_producer = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_consumer = PTHREAD_COND_INITIALIZER;

/**
 * @brief 
 * 
 * @param infoWin 
 * @param gameBox 
 */
void gestoreThread() {

    pthread_t threads[NUMERO_THREADS]; // Aggiungiamo uno per il thread controllore
    int statusFineManche=INIT_VAL;

    memset(buffer_coordinate, 0, sizeof(buffer_coordinate));
    count = 0;  // Numero di elementi nel buffer_coordinate
    in = 0;     // Indice del prossimo elemento da inserire
    out = 0;    // Indice del prossimo elemento da prelevare
    segnaleTerminazione=false;

    int idPianta[3], idFlusso[8];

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

      // Attendi il termine del thread controllore
      pthread_join(threads[NUMERO_THREADS-1], NULL);


      // forza il termine degli altri thread
      for (int i = 0; i < NUMERO_THREADS-1; i++) {
          pthread_cancel(threads[i]);
      }

      while (proiettileAttivo[0] || proiettileAttivo[1] || proiettileAttivo[2] || proiettileAttivo[3])
      {
        ;
      }
      

      pthread_mutex_destroy(&mutex);
      pthread_cond_destroy(&cond_consumer);
      pthread_cond_destroy(&cond_producer);

      break;
    }
}