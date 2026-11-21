 #include "frogger_lib.h"

/**
 * @brief INIZIALIZZA LA STRUTTURA DATI CHE CONTIENE I DATI DELLA RANA
 * 
 * @param rana STRUTTURA DATI DA INIZIALIZZARE
 */
void initRana(struct posizione *rana){
  memset(rana, 0, sizeof(*rana));  //AZZERA TUTTA LA STRUTTURA: VIAGGIA INTERA SU UNA PIPE
  rana->idOggetto=ID_RANA;
  rana->x=START_X_RANA;
  rana->y=START_Y_RANA;
}


/**
 * @brief INIZIALIZZA LA STRUTTURA DATI CHE CONTIENE I DATI DEL PROIETTILE
 *        IN FUNZIONE DELL'OGGETTO DI PARTENZA
 * 
 * @param proiettile          STRUTTURA DATI DA INIZIALIZZARE
 * @param pos_oggettoPartenza STRUTTURA DATI DELL'OGGETTO CHE SPARA IL PROIETTILE
 */
void initProiettile(struct posizione *proiettile, struct posizione pos_oggettoPartenza){
  memset(proiettile, 0, sizeof(*proiettile));  //AZZERA TUTTA LA STRUTTURA: VIAGGIA INTERA SU UNA PIPE

  //ID PROIETTILE RANA
  if(pos_oggettoPartenza.idOggetto==ID_RANA)
    proiettile->idOggetto=ID_PROIETTILE_RANA;
  //L'ID DEL PROIETTILE DELLE PIANTE E' UGUALE ALL'ID DELLA PIANTA+10
  else if(pos_oggettoPartenza.idOggetto>=ID_PIANTA_1 && pos_oggettoPartenza.idOggetto<=ID_PIANTA_3)
    proiettile->idOggetto=pos_oggettoPartenza.idOggetto+10;                                           
  //ID SCONOSCIUTO. SENZA QUESTO RAMO IL CAMPO RESTAVA NON SCRITTO, E IL CHIAMANTE
  //LO LEGGE: IL COMMENTO DOXYGEN PROMETTE UNA STRUTTURA INIZIALIZZATA E LA FUNZIONE
  //NON LA CONSEGNAVA. INIT_VAL E' LA SENTINELLA GIA' USATA PER idOggetto IN
  //initPosizioniEntita, E NON CORRISPONDE A NESSUNA ENTITA' DEL GIOCO
  else
    proiettile->idOggetto=INIT_VAL;
  
  //COORDINATE DI PARTENZA PROIETTILE
  proiettile->x=pos_oggettoPartenza.x+2;
  proiettile->y=pos_oggettoPartenza.y;
}


/**
 * @brief INIZIALIZZA LA STRUTTURA DATI CHE CONTIENE I DATI DEL COCCODRILLO
 * 
 * @param coccodrillo STRUTTURA DATI DA INIZIALIZZARE
 * @param flusso      ID DEL FLUSSO DEL COCCODRILLO
 */
void initCoccodrillo(struct posizione *coccodrillo, int flusso, int direzioneFlussiPari){
  memset(coccodrillo, 0, sizeof(*coccodrillo));  //AZZERA TUTTA LA STRUTTURA: VIAGGIA INTERA SU UNA PIPE

  //DIREZIONE STABILITA CASUALMENTE INDIPENDENTEMENTE DAL FLUSSO
  //coccodrillo->direzione = (rand()%VERSO_SINISTRA)+VERSO_DESTRA;  

  //LA DIREZIONE DEI FLUSSI DISPARI SARA' SEMPRE OPPOSTA A QUELLA DEI FLUSSI PARI          
  int direzioneFlussiDispari = (direzioneFlussiPari == VERSO_DESTRA) ? VERSO_SINISTRA : VERSO_DESTRA;

  ///STABILISCE DIREZIONE FLUSSI PARI E DISPARI
  if (flusso % 2 == 0)
    coccodrillo->direzione = direzioneFlussiPari;
  else 
    coccodrillo->direzione = direzioneFlussiDispari;

  //VIENE DETERMINATO SE IL COCCODRILLO E' BUONO O NEMICO E LE COORDINATE DI IMMERSIONE
  setTipoCoccodrillo(coccodrillo);
  
  //IMPOSTA LE COORDINATE DI PARTENZA IN BASE ALLA DIREZIONE DEL MOVIMENTO STABILITA E AL FLUSSO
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
 * @brief PROCEDURA CHE DETERMINA LA TIPOLOGIA DEL COCCODRILLO E LE COORDINATE DI IMMERSIONE 
 * 
 * @param coccodrillo PUNTATORE ALLA STRUTTURA CHE CONTIENE I DATI DEL COCCODRILLO
 */
void setTipoCoccodrillo(struct posizione *coccodrillo){

  //TIPOLOGIA STABILITA CASUALMENTE IN FUNZIONE DELLA PROBABILITA DI PRESENZA NEMICI
  coccodrillo->tipo = (rand() % 100 < PROBABILITA_NEMICI) ? NEMICO : BUONO;

  //ARRAY CHE CONTIENE TUTTE LE POSSIBILI COORDINATE NEL QUALE IL COCCODRILLO SI PUO' IMMERGERE
  int coordinateImmersione[16];
  for (int i = 0, x=31; i < 16; i++, x+=5)
    coordinateImmersione[i]=x;

  //SE COCCODRILLO BUONO
  if(coccodrillo->tipo==BUONO){
    if(coccodrillo->direzione==VERSO_DESTRA)
      coccodrillo->idOggetto=ID_BUONO_DX;     //ID COMPRESO DI TIPOLOGIA E DIREZIONE NECESSARIO PER STAMPA SPRITE
    else
      coccodrillo->idOggetto=ID_BUONO_SX;     //ID COMPRESO DI TIPOLOGIA E DIREZIONE NECESSARIO PER STAMPA SPRITE
  }
  //SE COCCODRILLO NEMICO
  else{
    if(coccodrillo->direzione==VERSO_DESTRA)
      coccodrillo->idOggetto=ID_NEMICO_DX;    //ID COMPRESO DI TIPOLOGIA E DIREZIONE NECESSARIO PER STAMPA SPRITE
    else
      coccodrillo->idOggetto=ID_NEMICO_SX;    //ID COMPRESO DI TIPOLOGIA E DIREZIONE NECESSARIO PER STAMPA SPRITE
    do{
      coccodrillo->x_immersione = coordinateImmersione[(rand()%16)+0];
    }while(coccodrillo->x_immersione%2==0);   //E' PREFERIBILE CHE SI IMMERGA A COORDINATE PARI
  }
}


/**
 * @brief GENERA UN VALORE DI TIMEOUT PER REGOLARE LA VELOCITA' DEL COCCODRILLO IN BASE AL FLUSSO
 * 
 * @param timeout PUNTATORE AL VALORE DI TIMEOUT
 * @param flusso  ID DEL FLUSSO
 */
void initTimeoutCoccodrillo(int *timeout, int flusso){
  
  //*timeout = (rand()%MAX_VELOCITA_C)+MIN_VELOCITA_C;             //TIMEOtT STABILITO CASUALMENTE INDIPENDENTEMENTE DAL FLUSSO

  switch (flusso)                                                 //SWITCH CASE SU ID DEL FLUSSO
  {
  case 1:
  case 8:
    *timeout = (rand() % (MAX_VELOCITA_1) + MIN_VELOCITA_1);      //FLUSSI ESTERNI SONO PIU' LENTI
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
      *timeout = (rand() % (MAX_VELOCITA_4) + MIN_VELOCITA_4);      //FLUSSI INTERNI SONO PIU' VELOCI
    break;
  default:
    break;
  }
}


/**
 * @brief INIZIALIZZA LA STRUTTURA DATI CHE CONTIENE I DATI DELLA PIANTA
 * 
 * @param pianta PUNTATORE ALLA STRUTTURA DA INIZIALIZZARE
 * @param id     ID DELL'OGGETTO PIANTA DA INIZIALIZZARE
 */
void initPianta(struct posizione *pianta, int id){
  memset(pianta, 0, sizeof(*pianta));  //AZZERA TUTTA LA STRUTTURA: VIAGGIA INTERA SU UNA PIPE

  //ARRAY CHE CONTIENE TUTTE LE POSSIBILI COORDINATE X NELLE QUALI UNA PIANTA PUO' ESSER GENERATA
  int coordinatePiante[24];
  for (int i = 0, x=6; i < 24; i++, x+=5)
    coordinatePiante[i]=x;

  //DEFINIZIONE ID PIANTA E COORDINATA Y CASUALMENTE STABILITA
  pianta->idOggetto=id;
  pianta->y=(rand()%4)+6;
  if(pianta->y==8)
    pianta->y--;

  //LE PIANTE VENGONO GENERATE EQUAMENTE SUL PRATO SUPERIORE. VENGONO DISTRIBUITE IN 3 ZONE, 1 PER PIANTA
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
 * @brief INIZIALIZZA LA STRUTTURA DATI CHE CONTIENE LE COORDINATE DI TUTTI GLI OGGETTI CHE SI MUOVONO NELLA MAPPA
 * 
 * @param posizioni_entita ARRAY CHE CONTIENE LE COORDINATE DEGLI OGGETTI
 */
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]){

  //RESET DEL CONTENUTO DELL'ARRAY
  memset(posizioni_entita, 0, sizeof(struct posizione)*NUMERO_ENTITA);

  //INIZILIZZA OGNI ELEMENTO
  for (int i = 0; i < NUMERO_ENTITA; i++)
  {
    posizioni_entita[i].direzione=INIT_VAL;
    posizioni_entita[i].idOggetto=INIT_VAL;
    posizioni_entita[i].tipo=INIT_VAL;
    posizioni_entita[i].x=INIT_VAL;
    posizioni_entita[i].y=INIT_VAL;
    posizioni_entita[i].x_immersione=INIT_VAL;
  }
  
}


/**
 * @brief INIZIALIZZA LA STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI RIGUARDO LE COLLISIONI
 */
void initSegnaliCollisioni(struct segnali *segnaliCollisioni){
  memset(segnaliCollisioni, 0, sizeof(*segnaliCollisioni));  //AZZERA TUTTA LA STRUTTURA: VIAGGIA INTERA SU UNA PIPE
  segnaliCollisioni->idCoccodrilloTrasportoRana=-1;
  segnaliCollisioni->direzioneTrasporto=0;
  segnaliCollisioni->y_ranaSalita=INIT_VAL;
  segnaliCollisioni->x_ranaSalita=INIT_VAL;

  segnaliCollisioni->disattivaProiettileRana=false;

  segnaliCollisioni->nemicoColpito=INIT_VAL;

  segnaliCollisioni->disattivaProiettilePianta=false;
  segnaliCollisioni->idProiettilePiantaColliso=INIT_VAL;

  segnaliCollisioni->idPiantaUccisa=INIT_VAL;

  segnaliCollisioni->ranaAnnegata=false;
  segnaliCollisioni->idTanaChiusa=INIT_VAL;

  for (int i = 0; i < 15; i++)
    segnaliCollisioni->flagPuntiProgresso[i]=false;
  
}


/**
 * @brief PROCEDURA CHE INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER LE INFORMAZIONI DI GIOCO
 *        CON LE INFORMAZIONI DI GIOCO INIZIALI
 * 
 * @param playerInfo STRUTTURA DATI CHE CONTIENE PER LE INFORMAZIONI DEL GIOCATORE
 */
void initPlayerInfo(struct gameInfo *playerInfo){
  playerInfo->vite=NUMERO_VITE;
  playerInfo->taneRimaste=NUMERO_TANE;
  playerInfo->tempoResiduo=TEMPO_MANCHE;
  playerInfo->punteggio=PUNTEGGIO_INIZIALE;

  for (int i = 0; i < 5; i++)
    playerInfo->schemaTane[i]=0;
}



/**
 * @brief PROCEDURA CHE INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER TRASMETTERE I SEGNALI DI FINE MANCHE
 * 
 * @param segnaliManche STRUTTURA CHE CONTIENE I SEGNALI DI FINE MANCHE
 */
void initSegnaliManche(struct segnaliManche *segnaliManche){
  segnaliManche->ranaMorta=false;
  segnaliManche->tempoScaduto=false;
  segnaliManche->tanaChiusa=false;
  segnaliManche->idTanaChiusa=INIT_VAL;
}


/**
 * @brief PROCEDURA CHE GENERA L'EFFETTO DI IMMERSIONE DEL COCCODRILLO NEMICO OPPURE
 *        DEL COCCODRILLO BUONO QUANDO ARRIVA A BORDO SCHERMO
 * 
 * @param timeout         TIMEOUT VELOCITA' MOVIMENTO COCCODRILLO
 * @param i               VARIABILE UTILIZZATA PER CONTEGGIARE LE ITERAZIONI
 * @param pos_coccodrillo STRUTTURA CHE CONTIENE I DATI DEL COCCODRILLO
 * @param idCoccodrillo   PUNTATORE ALL'ID DEL COCCODRILLO PER TRASMETTERE MODIFICHE
 * @return true           RENDE TRUE SE COCCODRILLO E' IN STATO DI IMMERSIONE
 * @return false          RENDE FALSE SE IL COCCODRILLO NON SI STA IMMERGENDO
 */
bool immersioneCoccodrillo(int timeout, int *i, struct posizione *pos_coccodrillo, int *idCoccodrillo){

  bool immersione = false;  //INIZIALIZZA SEGNALE IMMERSIONE

  //SE COCCODRILLO NEMICO E' ARRIVATO A COORDINATE IMMERSIONE, OPPURE AD UN BORDO
  if((pos_coccodrillo->tipo==NEMICO && pos_coccodrillo->x == pos_coccodrillo->x_immersione) 
    ||(pos_coccodrillo->x + LUNGHEZZA_COCCODRILLO >= X_PLAYGROUND) 
    ||(pos_coccodrillo->x <= BORDO_SINISTRO+1))
  {
    //SEGNALA IMMERSIONE
    immersione=true;
            
    if(*i%2==0)
      pos_coccodrillo->idOggetto=ID_SPAZIO_VUOTO;       //DISEGNA SPAZIO VUOTO
    if(*i%2!=0 && *i!= 9)
      pos_coccodrillo->idOggetto=*idCoccodrillo;        //DISEGNA COCCODRILLO
    if(*i==9)
      pos_coccodrillo->idOggetto=ANNEGA_RANA;           //ID UTILE PER FARE ANNEGARE RANA SE SOPRA COCCODRILLO CHE SI IMMERGE
    if(*i>9){
      immersione=false;                                 //DOPO IMMERSIONE RESET DEI VALORI E REINIZIALIZZAZIONE DATI DEL COCCODRILLO
      *i=0;
      setTipoCoccodrillo(pos_coccodrillo);
      *idCoccodrillo=pos_coccodrillo->idOggetto;

      if(pos_coccodrillo->direzione==1)
        pos_coccodrillo->x = COCCODRILLO_START_DX;
      else if(pos_coccodrillo->direzione==2)
        pos_coccodrillo->x = COCCODRILLO_START_SX;

      napms((rand()%700)+300);                          //ATTENDE TEMPO CASUALE PRIMA DI GENERARE NUOVO COCCODRILLO
    }
    
    (*i)++;
    napms(TIMEOUT_IMMERSIONE);                          //TIMEOUT EFFETTO IMMERSIONE
  }
  else{
    *i=0;
    napms(timeout);                                     //TIMEOUT NORMALE MOVIMENTO COCCODRILLO
  }

  return immersione;                                    //RESTITUISCE SEGNALE IMMERSIONE 
}


/**
 * @brief RILEVA SOVRAPPOSIZIONE TRA L'OGGETTO RANA E COCCODRILLO
 * 
 * @param coccodrillo STRUTTURA CHE CONTIENE I DATI DEL COCCODRILLO
 * @param rana        STRUTTURA CHE CONTIENE I DATI DELLA RANA
 * @return            RENDE TRUE SE RANA SOPRA COCCODRILLO
 * @return            RENDE FALSE SE RANA FUORI DA COCCODRILLO
 */
bool isSopraCoccodrillo(struct posizione coccodrillo, struct posizione rana){

  //L'OGGETTO DEVE ESSERE UN COCCODRILLO (SPAZIO VUOTO E' UN ID TEMPORANEO MA E' IL COCCCODRILLO)
  if((coccodrillo.idOggetto>=ID_BUONO_DX && coccodrillo.idOggetto<=ID_NEMICO_SX) || coccodrillo.idOggetto==ID_SPAZIO_VUOTO){
    if(coccodrillo.y==rana.y){

      if(rana.x>=coccodrillo.x && rana.x+4 <= coccodrillo.x+14)
        return true;
    }
  }

  return false;
}


/**
 * @brief RILEVA SE LA RANA E' DENTRO IL PERIMETRO DI UNA DELLE 5 TANE
 * 
 * @param rana    STRUTTURA DATI CHE CONTIENE I DATI DELLA RANA
 * @return int    RENDE [-1] SE NON RILEVA INGRESSI NELLE TANE - [1-5] SE RILEVA INGRESSO IN UNA DELLE 5 TANE
 */
int rilevaTana(struct posizione rana){

  //RILEVA SE LA RANA SI TROVA NELLA COORDINATA VERTICALE DELLE TANE
  if (rana.y == COORDINATA_TANE_Y){

    //RILEVA SE LA RANA E' IN UNA DELLE DUE COORDINATE CHE APPARTENGONO ALLA TANA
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

  /* Reached when the frog is off the den row, and also when it is on the den
     row but between two dens. Without this the function could end without
     returning a value and the caller would read whatever was in the register. */
  return -1;
}


/**
 * @brief IN MEMORIA FUNCTIONIS QUAE DOLORES CAPITIS INNUMERABILES SOLVIT
 * 
 * @param finestra  FINESTRA STAMPA 
 * @param x         INFO DA STAMPARE
 */
void debug(WINDOW* finestra, int x){
  mvwprintw(finestra, 2, 3, "x- %d", x);
  wrefresh(finestra);
}


/**
 * @brief CONTROLLO CONDIZIONI DI FINE PARTITA (TANE O VITE ESAURITE)
 * 
 * @param playerInfo  STRUTTURA CHE CONTIENE I DATI DEL GIOCATORE
 * @return true       RENDE TRUE SE VITE O TANE TERMINATE
 * @return false      FALSE SE RIMANGONO ANCORA VITE O TANE
 */
bool checkFinePartita(struct gameInfo playerInfo){
  if(playerInfo.vite==0 || playerInfo.taneRimaste==0)
    return true;
  return false;
}


/**
 * @brief CALCOLO PUNTEGGIO DOPO TERMINAZIONE MANCHE
 * 
 * @param playerInfo 
 */
void calcolaViteETane(struct gameInfo *playerInfo){
  if(playerInfo->segnaliManche.ranaMorta==true)           //VITA RIMOSSA SE RANA MORTA
    playerInfo->vite--;
  else if(playerInfo->segnaliManche.tempoScaduto==true)   //VITA RIMOSSA SE  TEMPO SCADUTO
    playerInfo->vite--;
  else if(playerInfo->segnaliManche.tanaChiusa==true){    //DECREMENTO TANE RIMASTE SE TANA RAGGIUNTA E REGISTRO ID TANA
    playerInfo->taneRimaste--;
    /* Dens are numbered 1 to 5, schemaTane is indexed 0 to 4. Only the flag was
       checked here, never the value used as the index. */
    if(playerInfo->segnaliManche.idTanaChiusa>=1 && playerInfo->segnaliManche.idTanaChiusa<=5)
      playerInfo->schemaTane[playerInfo->segnaliManche.idTanaChiusa-1]=1;
  }
}


/**
 * @brief CONTROLLA SE VI SONO LE CONDIZIONI NECESSARIE PER TERMINARE LA MANCHE
 * 
 * @param playerInfo        STRUTTURA CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 * @param segnaliCollisioni STRUTTURA CHE CONTIENE LE INFORMAZIONI RIGUARDO LE COLLISIONI
 * @param status            PUNTATORE ALLA VARIABILE CHE CONTERRA' LO STATUS DI FINE MANCHE
 * @return true             RENDE TRUE SE MANCHE TERMINATA
 * @return false            RENDE FALSE SE MANCHE PROSEGUE
 */
bool controlloFineManche(struct gameInfo playerInfo, struct segnali segnaliCollisioni, int *status){

  if(segnaliCollisioni.ranaAnnegata){           //RANA ANNEGATA FA TERMINARE LA MANCHE
    *status=6;
    return false;
  }
  else if (segnaliCollisioni.idTanaChiusa>0)    //TANA CHIUSA FA FERMINARE LA MANCHE
  {
    *status=segnaliCollisioni.idTanaChiusa;
    return false;  
  }
  else if (playerInfo.tempoResiduo==0)          //TEMPO SCADUTO FA TERMINARE LA MANCHE
  {
    *status=0;
    return false;  
  }

  return true;                                  //MANCHE PROSEGUE NORMALMENTE
}


/**
 * @brief CARICA I DATI SALVATI SU FILE TEMPORANEO DAL PROCESSO MANCHE CONTROL
 * 
 * @param playerInfo   STRUTTURA CONTENENTE I DATI DEL GIOCATORE
 */
void caricaDatiFineManche(struct gameInfo *playerInfo){

  /* The manche control process writes this file just before exiting, so a
     missing or truncated file means that process died first. That used to call
     exit(1) with ncurses still up: the message landed on a screen nobody reads,
     the game died mid-partita and the terminal stayed in raw mode.

     The fallback is 6, "frog dead". It is the conservative reading of a manche
     that ended without reaching a den, and it keeps the game loop moving: a
     manche that changes neither vite nor taneRimaste never satisfies
     checkFinePartita, so a silent fallback of "nothing happened" would spin
     forever. The score keeps its current value rather than an unread one. */
  int punteggio = playerInfo->punteggio;
  int segnaleFineManche = 6;

  //APRE FILE IN MODALITA' LETTURA
  FILE *file = fopen("punteggio.txt", "r");
  if (file != NULL) {

    /* Both fields are taken only if fscanf reports one conversion. On a
       matching failure fscanf leaves the offending text in the stream, so a
       malformed first field makes the second read fail too and both keep the
       fallback. Values outside 0..6 are rejected here because the mapping
       below covers exactly that range and would otherwise set no flag at all. */
    int valoreLetto;
    if (fscanf(file, "%d", &valoreLetto) == 1)
      punteggio = valoreLetto;
    if (fscanf(file, "%d", &valoreLetto) == 1 && valoreLetto >= 0 && valoreLetto <= 6)
      segnaleFineManche = valoreLetto;

    //CHIUDE E RIMUOVE IL FILE TEMPORANEO
    /* The data is already read, and the next manche rewrites the file. */
    (void)fclose(file);
    (void)remove("punteggio.txt");
  }

  //COPIA IL PUNTEGGIO NELLA STRUTTURA DATI
  playerInfo->punteggio=punteggio;

  //COPIA IL VALORE DEL SEGNALE DI FINE MANCHE NELLA STRUTTURA DATI
  if(segnaleFineManche==0)
    playerInfo->segnaliManche.tempoScaduto=true;
  else if(segnaleFineManche>=1 && segnaleFineManche<=5){
    playerInfo->segnaliManche.tanaChiusa=true;
    playerInfo->segnaliManche.idTanaChiusa=segnaleFineManche;
  }
  else if(segnaleFineManche==6)
    playerInfo->segnaliManche.ranaMorta=true;

}


/**
 * @brief SALVA IL VALORE DEL PUNTEGGIO E IL VALORE DELLO STATUS DI FINE MANCHE IN UN FILE TEMPORANEO
 * 
 * @param playerInfo        STRUTTURA CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 * @param statusFineManche  VARIABILE CHE CONTIENE LO STATUS DI FINE MANCHE
 */
void salvaDatiFineManche(struct gameInfo *playerInfo, int statusFineManche) {
    
  /* This runs in the manche control child, with ncurses owning the terminal:
     perror() would scribble on the game screen and exit(1) would take the
     manche down for a file the parent can do without. The parent falls back
     when the data is not there, so failing here is silent by design. */
  FILE *file = fopen("punteggio.txt", "w");
  if (file == NULL)
    return;

  //SCRIVE PUNTEGGIO E STATUS DI FINE MANCHE
  bool scritturaRiuscita = (fprintf(file, "%d\n%d", playerInfo->punteggio, statusFineManche) >= 0);

  /* fclose is where the buffer actually reaches the disk, so it can fail even
     after fprintf reported success. A truncated file could still parse as a
     valid score with a missing status, so it is removed instead: no file is a
     state caricaDatiFineManche already handles. */
  if (fclose(file) != 0 || !scritturaRiuscita)
    (void)remove("punteggio.txt");  /* last resort: the parent checks what it reads */
}


/**
 * @brief AGGIORNA LA STRUTTURA DATI CONTENENTE LE COORDINATE DEGLI OGGETTI CHE SI MUOVONO SULLA MAPPA
 * 
 * @param r_fd_coordinate   PUNTATORE AL LATO DI LETTURA PIPE PER TRASMISSIONE COORDINATE OGGETTI CHE SI MUOVONO SU MAPPE
 * @param posizioni_entita  CONTIENE LE COORDINATE DEGLI OGGETTI CHE SI MUOVONO SULLA MAPPA
 */
void aggiornaPosizioni(int r_fd_coordinate, struct posizione posizioni_entita[NUMERO_ENTITA]){

  struct posizione valore_letto;                              //STRUTTURA DATI PRELEVATA DAL BUFFER COORDINATE
  if(!leggiDaPipe(r_fd_coordinate,&valore_letto,sizeof(valore_letto)))//LEGGE LE COORDINATE DALLA PIPE COORDINATE
    return;                                                     //NESSUNA COORDINATA LETTA

  //AGGIORNA COORDINATE RANA
  if(valore_letto.idOggetto==ID_RANA){         
    posizioni_entita[0]=valore_letto;
  }
  //AGGIORNA COORDINATE PROIETTILE RANA
  else if(valore_letto.idOggetto==ID_PROIETTILE_RANA){
    posizioni_entita[1]=valore_letto;
  }
  //AGGIORNA COORDINATE PROIETTILI PIANTA
  else if(valore_letto.idOggetto>=ID_PROIETTILE_PIANTA_1 && valore_letto.idOggetto<=ID_PROIETTILE_PIANTA_3){
    for (int id=ID_PROIETTILE_PIANTA_3, indice=2; id >= ID_PROIETTILE_PIANTA_1; id--, indice++){
      if (valore_letto.idOggetto==id){
        posizioni_entita[indice]=valore_letto;
      }
    }
  }
  //AGGIORNA COORDINATE PIANTE
  else if(valore_letto.idOggetto>=ID_PIANTA_1 && valore_letto.idOggetto<=ID_PIANTA_3){
    for (int id=ID_PIANTA_1, indice=5; id <= ID_PIANTA_3; id++, indice++){
      if (valore_letto.idOggetto==id){
        posizioni_entita[indice]=valore_letto;
      }
    }
  }
  //AGGIORNA COORDINATE COCCODRILLI
  else if(valore_letto.idOggetto==ID_SPAZIO_VUOTO || (valore_letto.idOggetto>=ID_BUONO_DX && valore_letto.idOggetto<=ID_NEMICO_SX)){
    for (int y=Y_PRIMOFLUSSO, indice=8; y >= Y_OTTAVOFLUSSO; y-=3, indice++){
      if (valore_letto.y==y){
        posizioni_entita[indice]=valore_letto;
      }
    }
  }
}


/**
 * @brief AGGIORNA LA STRUTTURA DATI CHE REGISTRA LE COLLISIONI TRA OGGETTI 
 *        E SI OCCUPA DI AGGIORNARE IL PUNTEGGIO DEL GIOCATORE IN FUNZIONE DEGLI EVENTI
 * 
 * @param r_fd_timerManche  PUNTATORE AL LATO DI LETTURA PIPE PER TRASMISSIONE TEMPO DI MANCHE
 * @param posizioni_entita  CONTIENE LE COORDINATE DEGLI OGGETTI CHE SI MUOVONO SULLA MAPPA
 * @param segnaliCollisioni CONTIENE LE INFORMAZIONI RIGUARDO LE COLLISIONI
 * @param playerInfo        CONTIENE LE INFORMAZIONI DEL GIOCATORE.
 */
void gestoreCollisioni(int r_fd_timerManche, struct posizione posizioni_entita[NUMERO_ENTITA], struct segnali *segnaliCollisioni, struct gameInfo *playerInfo){

  //LEGGE DA PIPE IL VALORE DEL TEMPO RESIDUO
  int tempoLetto;
  if(leggiDaPipe(r_fd_timerManche, &tempoLetto, sizeof(tempoLetto)))
    playerInfo->tempoResiduo = tempoLetto;
  
  //CONTROLLA SE LA RANA VIENE TRASPORTATA DA UN COCCODRILLO
  segnaliCollisioni->idCoccodrilloTrasportoRana=-1;
  for (int i = 8; i <= 15; i++)
  {
    if(isSopraCoccodrillo(posizioni_entita[i], posizioni_entita[0])){

      //RANA ANNEGA SE E' SOPRA UN COCCODRILLO CHE SI IMMERGE
      if(posizioni_entita[i].idOggetto==ANNEGA_RANA){
        segnaliCollisioni->ranaAnnegata=true;
      }
      else{
        segnaliCollisioni->idCoccodrilloTrasportoRana=i-7;
        segnaliCollisioni->y_ranaSalita=posizioni_entita[0].y;
        segnaliCollisioni->x_ranaSalita=posizioni_entita[0].x;

        //PUNTI PROGRESSO FLUSSO RAGGIUNTO
        //ATTRIBUISCE I PUNTI PROGRESSO E SEGNALA IL LORO RAGGIUNGIMENTO PER SOMMARLI UNA SOLA VOLTA
        for (int y = START_Y_RANA-PASSOY, index=0; index < 8; y-=PASSOY, index++)
        {
          if(posizioni_entita[0].y == y && !segnaliCollisioni->flagPuntiProgresso[index]){
            segnaliCollisioni->flagPuntiProgresso[index]=true;
            playerInfo->punteggio+=1000;
          }
        }
      }
    }
  }
  //RANA ANNEGA SE CADE IN ACQUA
  if(segnaliCollisioni->idCoccodrilloTrasportoRana==-1 && posizioni_entita[0].y <= 32 && posizioni_entita[0].y >= 11){
    segnaliCollisioni->ranaAnnegata=true;
  }
  //SE IL PROIETTILE NON E' STATO SPARATO O E' STATO RESETTATO, SI PONE A FALSE IL BOOLEANO
  if(posizioni_entita[1].y==-1){
    segnaliCollisioni->disattivaProiettileRana=false;
  }
  
  //SE PROIETTILE COLLIDE CON COCCODRILLO BUONO VIENE DISTRUTTO
  for (int i = 8; i <= 15; i++)
  {
    if(posizioni_entita[i].idOggetto==ID_BUONO_DX || posizioni_entita[i].idOggetto==ID_BUONO_SX)
      if(posizioni_entita[1].y >= posizioni_entita[i].y && posizioni_entita[1].y <= posizioni_entita[i].y)
        if(posizioni_entita[1].x+2 >= posizioni_entita[i].x && posizioni_entita[1].x+2 <= posizioni_entita[i].x+14)
          segnaliCollisioni->disattivaProiettileRana=true;
  }
  //SE IL COCCODRILLO E' GIA' STATO CONVERTITO IN BUONO SI REINIZIALIZZANO I PARAMETRI. nemicoColpito E' IL FLUSSO 1..8, IL SUO COCCODRILLO STA NELLO SLOT FLUSSO+7
  if(segnaliCollisioni->nemicoColpito>=1 && segnaliCollisioni->nemicoColpito<=8 && posizioni_entita[segnaliCollisioni->nemicoColpito+7].tipo==1){
    segnaliCollisioni->nemicoColpito=INIT_VAL;
  }
  //SE PROIETTILE COLLIDE CON COCCODRILLO NEMICO QUESTO DIVIENE BUONO
  for (int i = 8; i <= 15; i++)
  {
    if(posizioni_entita[i].idOggetto==ID_NEMICO_DX || posizioni_entita[i].idOggetto==ID_NEMICO_SX)
      if(posizioni_entita[1].y >= posizioni_entita[i].y && posizioni_entita[1].y <= posizioni_entita[i].y)
        if(posizioni_entita[1].x+2 >= posizioni_entita[i].x && posizioni_entita[1].x+2 <= posizioni_entita[i].x+14){
          segnaliCollisioni->disattivaProiettileRana=true;
          segnaliCollisioni->nemicoColpito=i-7;
        }
  }
  //SE PROIETTILE DI PIANTA HA COLLISO VENGONO REINIZIALIZZATI I PARAMETRI. I PROIETTILI SI NASCONDONO CON y=-1
  for (int i = 2; i < 5; i++)
  {
    if(posizioni_entita[i].idOggetto==segnaliCollisioni->idProiettilePiantaColliso && posizioni_entita[i].y==-1){
      segnaliCollisioni->disattivaProiettilePianta=false;
      segnaliCollisioni->idProiettilePiantaColliso=INIT_VAL;
    }
  }
  //SE PROIETTILE DI RANA E PIANTA COLLIDONO, ENTRAMBI SI DISTRUGGONO. UN PROIETTILE DI RANA FUORI MAPPA (y<0) NON COLLIDE
  for (int indice=2; indice<5; indice++){
      
      if(posizioni_entita[1].y >= 0 && posizioni_entita[1].y == posizioni_entita[indice].y){
        if(posizioni_entita[1].x == posizioni_entita[indice].x){
          segnaliCollisioni->disattivaProiettileRana=true;
          segnaliCollisioni->disattivaProiettilePianta=true;
          segnaliCollisioni->idProiettilePiantaColliso=posizioni_entita[indice].idOggetto;
        }
      }
  } 
  //SE PROIETTILE DI PIANTA COLPISCE RANA, RANA ANNEGA E PROIETTILE DISTRUTTO
  for (int id=ID_PROIETTILE_PIANTA_3, indice=2; id >= ID_PROIETTILE_PIANTA_1; id--, indice++){
      if(posizioni_entita[0].y == posizioni_entita[indice].y){
        if(posizioni_entita[0].x+2 == posizioni_entita[indice].x){
          segnaliCollisioni->disattivaProiettilePianta=true;
          segnaliCollisioni->idProiettilePiantaColliso=id;
          segnaliCollisioni->ranaAnnegata=true;
        }
      }
  } 
  //SE RANA COLPISCE PIANTA RANA MUORE
  for (int indice=5; indice < 8; indice++){
      if(posizioni_entita[indice].y > posizioni_entita[0].y && posizioni_entita[indice].y <= posizioni_entita[0].y+2){
        if(posizioni_entita[indice].x==posizioni_entita[0].x){
          segnaliCollisioni->ranaAnnegata=true;
        }
      }
  } 
  //SE RANA COLPISCE PIANTA CON PROIETTILE ESSA MUORE
  for (int indice=5; indice < 8; indice++){
      if(posizioni_entita[indice].y == posizioni_entita[1].y){
        if(posizioni_entita[indice].x+2==posizioni_entita[1].x){
          segnaliCollisioni->idPiantaUccisa=posizioni_entita[indice].idOggetto;
          segnaliCollisioni->disattivaProiettileRana=true;
        }
      }
  } 
  //SE LA PIANTA E' STATA COLPITA SI RIPRISTINANO LE VARIABILI E RANA +2 PUNTI
  /* idPiantaUccisa holds a plant object id, or INIT_VAL (-100) when no plant
     was hit. With INIT_VAL the index below evaluated to -106. */
  if(segnaliCollisioni->idPiantaUccisa>=ID_PIANTA_1 && segnaliCollisioni->idPiantaUccisa<=ID_PIANTA_3
     && posizioni_entita[segnaliCollisioni->idPiantaUccisa-6].x == -1){
    segnaliCollisioni->idPiantaUccisa=INIT_VAL;
    playerInfo->punteggio+=2000;
  }
  //RANA ANNEGA SE ENTRA IN TANA GIA' CHIUSA E PERDE 2 PUNTI
  segnaliCollisioni->idTanaChiusa=rilevaTana(posizioni_entita[0]);
  /* rilevaTana returns -1 whenever the frog is not in a den, which is most of
     the time, so schemaTane was read two elements before its start on almost
     every call. Dens are numbered 1 to 5, schemaTane is indexed 0 to 4. */
  if(segnaliCollisioni->idTanaChiusa>=1 && segnaliCollisioni->idTanaChiusa<=5){
    if(playerInfo->schemaTane[segnaliCollisioni->idTanaChiusa-1]==1)
      segnaliCollisioni->ranaAnnegata=true;
    //2 PUNTI SE ENTRA IN UNA TANA APERTA
    else
      playerInfo->punteggio+=2000;
  }

  //PUNTI PROGRESSO IN FUNZIONE DEL TEMPO TRASCORSO FUORI DAL PRATO DI PARTENZA
  //ATTRIBUISCE I PUNTI PROGRESSO E SEGNALA IL LORO RAGGIUNGIMENTO PER SOMMARLI UNA SOLA VOLTA
  if(posizioni_entita[0].y<START_Y_RANA){
    //SE RANA SOPPRAVVIVE PER 10 SEC 
    if(playerInfo->tempoResiduo/ISTANTE==TEMPO_MANCHE-10 && !segnaliCollisioni->flagPuntiProgresso[8]){
      segnaliCollisioni->flagPuntiProgresso[8]=true;
      playerInfo->punteggio+=500;
    }
    //SE RANA SOPPRAVVIVE PER 20 SEC
    else if(playerInfo->tempoResiduo/ISTANTE==TEMPO_MANCHE-20 && !segnaliCollisioni->flagPuntiProgresso[9]){
      segnaliCollisioni->flagPuntiProgresso[9]=true;
      playerInfo->punteggio+=500;
    }
    //SE RANA SOPPRAVVIVE PER ALMENO META' DEL TEMPO
    else if(playerInfo->tempoResiduo/ISTANTE==TEMPO_MANCHE/2 && !segnaliCollisioni->flagPuntiProgresso[10]){
      segnaliCollisioni->flagPuntiProgresso[10]=true;
      playerInfo->punteggio+=1000;
    }
  }
}