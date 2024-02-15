 #include "frogger_lib.h"


/**
 * @brief INIZIALIZZA LA STRUTTURA DATI CHE CONTIENE LE COORDINATE DELLA RANA CON LE COORDINATE E L'ID
 * 
 * @param rana STRUTTURA DATI DA INIZIALIZZARE
 */
void initRana(struct posizione *rana){
  strcpy(rana->idOggetto,"ranaFerma");
  rana->x=START_X_RANA;
  rana->y=START_Y_RANA;
}


/**
 * @brief 
 * 
 * @param proiettile 
 */
void initProiettile(struct posizione *proiettile, struct posizione pos_oggettoPartenza){

  if(strcmp(pos_oggettoPartenza.idOggetto, "ranaFerma")==0 || strcmp(pos_oggettoPartenza.idOggetto, "ranaSaltoDx")==0 || strcmp(pos_oggettoPartenza.idOggetto, "ranaSaltoSx")==0)
    strcpy(proiettile->idOggetto,"proiettile-rana");
  else if(strcmp(pos_oggettoPartenza.idOggetto, "pianta-1") == 0)
    strcpy(proiettile->idOggetto,"proiettile-pianta-1");
  else if(strcmp(pos_oggettoPartenza.idOggetto, "pianta-2") == 0)
    strcpy(proiettile->idOggetto,"proiettile-pianta-2");
  else if(strcmp(pos_oggettoPartenza.idOggetto, "pianta-3") == 0)
    strcpy(proiettile->idOggetto,"proiettile-pianta-3");
  
  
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

  coccodrillo->direzione = (rand()%2)+1;            /*VIENE STABILITO LA DIREZIONE*/

  setTipoCoccodrillo(coccodrillo);
  
  for (int i = PRIMO_FLUSSO, y = START_Y_PRIMOFLUSSO; i <= OTTAVO_FLUSSO; i++, y-=3)
  {
    if(i == flusso){
      coccodrillo->y=y;
      if(coccodrillo->direzione==1)//VERSO DESTRA
        coccodrillo->x=START_X_FLUSSI-PASSOX+1;
      else if(coccodrillo->direzione==2)//VERSO SINISTRA
        coccodrillo->x=X_PLAYGROUND-LUNGHEZZA_COCCODRILLO+PASSOX;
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

  coccodrillo->tipo = (rand()%2)+1;   /*VIENE STABILIO IN MODO CASUALE*/
  int coordinateImmersione[16];
  for (int i = 0, x=31; i < 16; i++, x+=5)
    coordinateImmersione[i]=x;

  if(coccodrillo->tipo==1){
    if(coccodrillo->direzione==1)
      strcpy(coccodrillo->idOggetto,"buonoDx");
    else
      strcpy(coccodrillo->idOggetto,"buonoSx");
  }
  else{
    if(coccodrillo->direzione==1)
      strcpy(coccodrillo->idOggetto,"cattivoDx");
    else
      strcpy(coccodrillo->idOggetto,"cattivoSx");

    do{
      coccodrillo->x_immersione = coordinateImmersione[(rand()%16)+0];
    }while(coccodrillo->x_immersione%2==0);
    
  }
}


/**
 * @brief 
 * 
 * @param proiettile 
 */
void initPianta(struct posizione *pianta, int id){

  int coordinatePiante[24];
  for (int i = 0, x=6; i < 24; i++, x+=5)
    coordinatePiante[i]=x;

  switch (id)
  {
    case 1:
        strcpy(pianta->idOggetto,"pianta-1");
        pianta->x=coordinatePiante[(rand()%8)+0];  
        pianta->y=(rand()%4)+6;
      break;

    case 2:
        strcpy(pianta->idOggetto,"pianta-2");
        pianta->x=coordinatePiante[(rand()%8)+8];
        pianta->y=(rand()%4)+6;
      break;
    
    case 3:
        strcpy(pianta->idOggetto,"pianta-3");
        pianta->x=coordinatePiante[(rand()%8)+16];  
        pianta->y=(rand()%4)+6;
      break;

    default:
      break;
  }
}


/**
 * @brief PROCEDURA CHE INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER LE INFORMAZIONI DI SPOSTAMENTO
 *        E TRASPORTO DELLA RANA
 * 
 * @param ranaInfo STRUTTURA DATI PER LE INFORMAZIONI DELLA RANA
 */
void initRanaInfo(struct ranaInfo *ranaInfo){

  ranaInfo->x_rana_trasportata=0;
  ranaInfo->differenza_trasporto=0;
  ranaInfo->temp_x=0;

  memset(ranaInfo->temp_x_alberi, 0, sizeof(ranaInfo->temp_x_alberi));
  ranaInfo->temp_x_alberi[0]=START_X_RANA;
  
  ranaInfo->passo_destra=false;
  ranaInfo->passo_sinistra=false;
  ranaInfo->trasportata=false;
}


/**
 * @brief PROCEDURA CHE INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER LE INFORMAZIONI DI GIOCO
 *        CON LE INFORMAZIONI DI GIOCO INIZIALI
 * 
 * @param playerInfo STRUTTURA DATI PER LE INFORMAZIONI DI GIOCO
 */
void initPlayerInfo(struct gameInfo *playerInfo){
  playerInfo->vite=4;
  playerInfo->tempoResiduo=60;
  playerInfo->punteggio=0;
  playerInfo->manche=1;
  playerInfo->bonusPoints=0;
  playerInfo->puntiPenalita=0;
}


/**
 * @brief 
 * 
 * @param ranaInfo 
 */
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]){

  memset(posizioni_entita, 0, sizeof(struct posizione)*NUMERO_ENTITA);

  posizioni_entita[0].x=START_X_RANA;
  posizioni_entita[0].y=START_Y_RANA;
}


/**
 * 
*/
bool animazioneCoccodrilloCattivo(int i, struct posizione *pos_coccodrillo, char idCoccodrillo[9]){
  bool immersione = false;
  bool azzera=false;

  if(pos_coccodrillo->x == pos_coccodrillo->x_immersione)
  { 
    immersione=true;
            
    if(i==0 || i==2 || i==4 || i==6 || i==8)
      strcpy(pos_coccodrillo->idOggetto, "vuoto-coccodrillo");
    if(i==1 || i==3 || i==5 || i==7)
      strcpy(pos_coccodrillo->idOggetto, idCoccodrillo);
    if(i>8){
        immersione=false;
        i=0;
        setTipoCoccodrillo(pos_coccodrillo);
        strcpy(idCoccodrillo, pos_coccodrillo->idOggetto);
        azzera=true;
      }
    }

  if(azzera){
    if(pos_coccodrillo->direzione==1)
      pos_coccodrillo->x = START_X_FLUSSI-PASSOX+1;
    else if(pos_coccodrillo->direzione==2)
      pos_coccodrillo->x = X_PLAYGROUND-LUNGHEZZA_COCCODRILLO+PASSOX;

    azzera=false;
  }

  return immersione;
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
bool animazioneCoccodrilloBuono(int i, struct posizione *pos_coccodrillo, char idCoccodrillo[9]){

  bool animazione = false;
  
  if(pos_coccodrillo->direzione == 1 && pos_coccodrillo->x + LUNGHEZZA_COCCODRILLO >= X_PLAYGROUND)
  { 
    animazione=true;
            
    if(i==0 || i==2 || i==4 || i==6 || i==8)
      strcpy(pos_coccodrillo->idOggetto, "vuoto-coccodrillo");
    if(i==1 || i==3 || i==5 || i==7)
      strcpy(pos_coccodrillo->idOggetto, idCoccodrillo);
    if(i>8){
        pos_coccodrillo->x = START_X_FLUSSI-PASSOX+1;
        animazione=false;
        i=0;
        setTipoCoccodrillo(pos_coccodrillo);
        strcpy(idCoccodrillo, pos_coccodrillo->idOggetto);
      }
    }

  else if(pos_coccodrillo->direzione == 2 && pos_coccodrillo->x <= START_X_FLUSSI+1)
  {
      animazione=true;
            
      if(i==0 || i==2 || i==4 || i==6 || i==8)
        strcpy(pos_coccodrillo->idOggetto, "vuoto-coccodrillo");
      if(i==1 || i==3 || i==5 || i==7)
        strcpy(pos_coccodrillo->idOggetto, idCoccodrillo);
      if(i>8){
        pos_coccodrillo->x = X_PLAYGROUND-LUNGHEZZA_COCCODRILLO+PASSOX;
        animazione=false;
        i=0;
        setTipoCoccodrillo(pos_coccodrillo);
        strcpy(idCoccodrillo, pos_coccodrillo->idOggetto);
      }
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
void aggiornaPosizioni(struct posizione valore_letto, struct posizione posizioni_entita[NUMERO_ENTITA]){

  if(strcmp(valore_letto.idOggetto, "ranaFerma")==0){           /*ENTITA RANA*/
    strcpy(posizioni_entita[0].idOggetto, "ranaFerma");
    posizioni_entita[0].x=valore_letto.x;
    posizioni_entita[0].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "proiettile-rana")==0){
    strcpy(posizioni_entita[1].idOggetto, valore_letto.idOggetto); 
    posizioni_entita[1].x=valore_letto.x;
    posizioni_entita[1].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "proiettile-pianta-1")==0){
    strcpy(posizioni_entita[2].idOggetto, valore_letto.idOggetto); 
    posizioni_entita[2].x=valore_letto.x;
    posizioni_entita[2].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "proiettile-pianta-2")==0){
    strcpy(posizioni_entita[3].idOggetto, valore_letto.idOggetto); 
    posizioni_entita[3].x=valore_letto.x;
    posizioni_entita[3].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "proiettile-pianta-3")==0){
    strcpy(posizioni_entita[4].idOggetto, valore_letto.idOggetto); 
    posizioni_entita[4].x=valore_letto.x;
    posizioni_entita[4].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "pianta-1")==0){
      strcpy(posizioni_entita[5].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[5].x=valore_letto.x;
      posizioni_entita[5].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "pianta-2")==0){
      strcpy(posizioni_entita[6].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[6].x=valore_letto.x;
      posizioni_entita[6].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "pianta-3")==0){
      strcpy(posizioni_entita[7].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[7].x=valore_letto.x;
      posizioni_entita[7].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "buonoDx")==0 || strcmp(valore_letto.idOggetto, "buonoSx")==0 
          || strcmp(valore_letto.idOggetto, "cattivoSx")==0 || strcmp(valore_letto.idOggetto, "cattivoDx")==0 || strcmp(valore_letto.idOggetto, "vuoto-coccodrillo")==0){   
  
    if (valore_letto.y==START_Y_PRIMOFLUSSO){
      strcpy(posizioni_entita[8].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[8].x=valore_letto.x;
      posizioni_entita[8].y=valore_letto.y;
      posizioni_entita[8].direzione=valore_letto.direzione;
      posizioni_entita[8].tipo=valore_letto.tipo;
    }
    else if (valore_letto.y==START_Y_SECONDOFLUSSO){  
      strcpy(posizioni_entita[9].idOggetto, valore_letto.idOggetto);  
      posizioni_entita[9].x=valore_letto.x;
      posizioni_entita[9].y=valore_letto.y;
      posizioni_entita[9].direzione=valore_letto.direzione;
      posizioni_entita[9].tipo=valore_letto.tipo;
    }
    else if (valore_letto.y==START_Y_TERZOFLUSSO){  
      strcpy(posizioni_entita[10].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[10].x=valore_letto.x;
      posizioni_entita[10].y=valore_letto.y;
      posizioni_entita[10].direzione=valore_letto.direzione;
      posizioni_entita[10].tipo=valore_letto.tipo;
    }
    else if (valore_letto.y==START_Y_QUARTOFLUSSO){  
      strcpy(posizioni_entita[11].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[11].x=valore_letto.x;
      posizioni_entita[11].y=valore_letto.y;
      posizioni_entita[11].direzione=valore_letto.direzione;
      posizioni_entita[11].tipo=valore_letto.tipo;
    }
    else if (valore_letto.y==START_Y_QUINTOFLUSSO){  
      strcpy(posizioni_entita[12].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[12].x=valore_letto.x;
      posizioni_entita[12].y=valore_letto.y;
      posizioni_entita[12].direzione=valore_letto.direzione;
      posizioni_entita[12].tipo=valore_letto.tipo;
    }
    else if (valore_letto.y==START_Y_SESTOFLUSSO){  
      strcpy(posizioni_entita[13].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[13].x=valore_letto.x;
      posizioni_entita[13].y=valore_letto.y;
      posizioni_entita[13].direzione=valore_letto.direzione;
      posizioni_entita[13].tipo=valore_letto.tipo;
    }
    else if (valore_letto.y==START_Y_SETTIMOFLUSSO){  
      strcpy(posizioni_entita[14].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[14].x=valore_letto.x;
      posizioni_entita[14].y=valore_letto.y;
      posizioni_entita[14].direzione=valore_letto.direzione;
      posizioni_entita[14].tipo=valore_letto.tipo;
    }
    else if (valore_letto.y==START_Y_OTTAVOFLUSSO){  
      strcpy(posizioni_entita[15].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[15].x=valore_letto.x;
      posizioni_entita[15].y=valore_letto.y;
      posizioni_entita[15].direzione=valore_letto.direzione;
      posizioni_entita[15].tipo=valore_letto.tipo;
    }
  }
}


void initSegnali(struct segnali *segnaliGioco){
  segnaliGioco->trasportoRana=false;
  segnaliGioco->coccodrilloTrasporto=-1;
  segnaliGioco->direzioneTrasporto=0;
  segnaliGioco->y_ranaSalita=-1;
  segnaliGioco->x_ranaSalita=-1;
}


/**
 * @brief 
 * 
 * @param posizioni_entita 
 * @param fd_segnali 
 */
void gestoreCollisioni(struct posizione posizioni_entita[NUMERO_ENTITA], int *fd_segnali, struct segnali *segnaliGioco){

  initSegnali(segnaliGioco);
  for (int i = 8; i <= 15; i++)
  {
    if(posizioni_entita[i].y==posizioni_entita[0].y){
      if(posizioni_entita[0].x>=posizioni_entita[i].x && posizioni_entita[0].x+4 <= posizioni_entita[i].x+14){
        segnaliGioco->trasportoRana=true;
        segnaliGioco->coccodrilloTrasporto=i-7;
        segnaliGioco->y_ranaSalita=posizioni_entita[0].y;
        segnaliGioco->x_ranaSalita=posizioni_entita[0].x;

      }
    }
  }
    segnaliGioco->y_ranaSalita=posizioni_entita[0].y;        
    segnaliGioco->x_ranaSalita=posizioni_entita[0].x;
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

  if((strcmp(coccodrillo.idOggetto, "BuonoDx")==0) || (strcmp(coccodrillo.idOggetto, "cattivoDx")==0)){
    if(((coccodrillo.x<=rana.x) && (rana.x+LUNGHEZZA_RANA-1 <= coccodrillo.x+LUNGHEZZA_COCCODRILLO-1)) && (coccodrillo.y==rana.y))
      return true;
  }

  return false;
}


/*FUNZIONE CHE RESTITUISCE UN VALORE BOOLEANO PARI A:
* TRUE = I DUE OGGETTI SI TROVANO NELLO STESSO PUNTO DELLO SCHERMO;
* FALSE = I DUE OGGETTI SI TROVANO IN POSIZIONI DIFFERENTI;*/
bool isSovrapposto(struct posizione posizionePrimoOggetto, struct posizione posizioneSecondoOggetto){

  if (posizionePrimoOggetto.x == posizioneSecondoOggetto.x && posizionePrimoOggetto.y == posizioneSecondoOggetto.y){
    return true;
  }

  return false;
}


/**
 * @brief RILEVA SE L'ENTITA RANA HA EFFETTUATO L'INGRESSO IN UNA DELLE 5 TANE
 * 
 * @param rana STRUTTURA DATI CHE RAPPRESENTA ENTITA RANA
 * @return int [0] SE NON RILEVA INGRESSI NELLE TANE - [1-5] SE RILEVA INGRESSO IN UNA DELLE 5 TANE
 */
int rilevaIngressoTana(struct posizione rana){

  /*RILEVA SE LA RANA SI TROVA NELLA COORDINATA VERTICALE DELLE TANE*/
  if (rana.y == COORDINATA_TANE_Y){

    switch (rana.x)         /*RILEVA SE LA RANA SI TROVA IN UNA DELLE COORDINATE ORIZZONTALI DELLE 5 TANE*/
    {
    case PRIMA_TANA_X1:
      return 1;
      break;
    case PRIMA_TANA_X2:
      return 1;
      break;
    case SECONDA_TANA_X1:
      return 2;
      break;
    case SECONDA_TANA_X2:
      return 2;
      break;
    case TERZA_TANA_X1:
      return 3;
      break;
    case TERZA_TANA_X2:
      return 3;
      break;
    case QUARTA_TANA_X1:
      return 4;
      break;
    case QUARTA_TANA_X2:
      return 4;
      break;
    case QUINTA_TANA_X1:
      return 5;
      break;
    case QUINTA_TANA_X2:
      return 5;
      break;
    }
  }

  return 0;                 /*NESSUN INGRESSO NELLE TANE RILEVATO*/
}

/**
 * @brief DEFINISCE IL VALORE DI TIMEOUT PER I PROCESSI CHE STAMPANO COCCODRILLI
 * 
 * @param flusso INTERO UTILIZZATO PER DISTINGUERE I FLUSSI
 * @return VALORE DEL TIMEOUT RELATIVO ALLA FUNZIONE
 */
int setTimeout(int flusso){
  return (rand()%600)+1;
}


void debug(WINDOW* finestra,  struct ranaInfo ranaInfo){
  //wrefresh(finestra);
  
  mvwprintw(finestra, 1, 1, "ran-tem-x-[%d]", ranaInfo.temp_x_alberi[0]);
  mvwprintw(finestra, 2, 1, "ran-tra-x-[%d ]", ranaInfo.x_rana_trasportata);
  mvwprintw(finestra, 3, 1, "dif-tra-[%d ]", ranaInfo.differenza_trasporto);

  mvwprintw(finestra, 1, 16, "tr-[%d ]", ranaInfo.trasportata);
  mvwprintw(finestra, 2, 16, "dx-[%d ]", ranaInfo.passo_destra);
  mvwprintw(finestra, 3, 16, "sx-[%d ]", ranaInfo.passo_sinistra);

  mvwprintw(finestra, 1, 24, "temp_x-[%d ]", ranaInfo.temp_x);
}

