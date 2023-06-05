#include "frogger_lib.h"
 


/**
 * @brief 
 * 
 * @param posizioni_entita 
 * @param ranaInfo 
 */
void movimentoRana(struct posizione posizioni_entita[NUMERO_ENTITA], struct ranaInfo *ranaInfo){


  if(ranaInfo->trasportata && trasportoAlbero(posizioni_entita, ranaInfo->temp_x_alberi)==false ){

    if((posizioni_entita[0].x==ranaInfo->temp_x+PASSOX) || (posizioni_entita[0].x==POS_MAX_DESTRA && ranaInfo->differenza_trasporto!=0))
      ranaInfo->passo_destra=true;
        
    else if((posizioni_entita[0].x==ranaInfo->temp_x-PASSOX) || (posizioni_entita[0].x==POS_MAX_SINISTRA && ranaInfo->differenza_trasporto!=0))
      ranaInfo->passo_sinistra=true;
  }
        
  ranaInfo->temp_x=posizioni_entita[0].x;  

  if(ranaInfo->trasportata && trasportoAlbero(posizioni_entita, ranaInfo->temp_x_alberi)==false) {
    ranaInfo->differenza_trasporto=ranaInfo->x_rana_trasportata-posizioni_entita[0].x;
    posizioni_entita[0].x+=ranaInfo->differenza_trasporto;

    if(ranaInfo->passo_destra){
      muoviDestra(&posizioni_entita[0]);
      ranaInfo->passo_destra=false;
    }
    else if(ranaInfo->passo_sinistra){
      muoviSinistra(&posizioni_entita[0]);
      ranaInfo->passo_sinistra=false;
    }
    
    ranaInfo->x_rana_trasportata = posizioni_entita[0].x;
  }
  
  if(trasportoAlbero(posizioni_entita, ranaInfo->temp_x_alberi)){
    ranaInfo->trasportata = true;
    ranaInfo->x_rana_trasportata = posizioni_entita[0].x;
  }
  
  ranaInfo->temp_x_alberi[0]=ranaInfo->x_rana_trasportata;
  ranaInfo->temp_x_alberi[1]=posizioni_entita[4].x;
  ranaInfo->temp_x_alberi[2]=posizioni_entita[5].x;
  ranaInfo->temp_x_alberi[3]=posizioni_entita[6].x;
}



/**
 * @brief FUNZIONE CHE RILEVA SOVRAPPOSIZIONE TRA L'OGGETTO RANA E ALBERO
 * 
 * @param albero STRUTTURA DATI CONTENENTE LA POSIZIONE DELL'ALBERO
 * @param rana STRUTTURA DATI CONTENENTE LA POSIZIONE DELLA RANA
 * @return TRUE SE RANA SOPRA ALBERO 
 * @return FALSE SE RANA FUORI DALL'ALBERO 
 */
bool isSopraAlbero(struct posizione albero, struct posizione rana){

  if((strcmp(albero.idOggetto, "primoAlberoSx")==0) || (strcmp(albero.idOggetto, "primoAlberoDx")==0)){
    if(((albero.x<=rana.x) && (rana.x+LUNGHEZZA_RANA-1 <= albero.x+LUNGHEZZA_ALBERO_C-1)) && (albero.y==rana.y))
      return true;
  }
  else{
    if(((albero.x<= rana.x) && (rana.x+LUNGHEZZA_RANA-1 <= albero.x+LUNGHEZZA_ALBERO_L-1)) && (albero.y==rana.y))
      return true;
  }

  return false;
}


/**
 * @brief INIZIALIZZA LA POSIZIONE DEL VEICOLO, ED IL TIPO DI VEICOLO, IN BASE ALLA CORSIA E RESTITUISCE IL VALORE DEL SENSO DI MARCIA
 * 
 * @param veicolo STRUTTURA DATI CONTENENTE COORDINATE DEL VEICOLO
 * @return int VALORE INTERO CHE DEFINISCE IL SENSO DI MARCIA 
 */
int initVeicolo(struct posizione *veicolo, int corsia){

  int tipoVeicolo;                                                      
  int sensoMarciaPrimaCorsia = (rand()%2)+1, sensoMarciaSecondaCorsia;
    
  if(sensoMarciaPrimaCorsia==1)
    sensoMarciaSecondaCorsia=2;
  else if(sensoMarciaPrimaCorsia==2)
    sensoMarciaSecondaCorsia=1;

  switch (corsia)
  {
    case PRIMA_CORSIA:
      tipoVeicolo = (rand()%50)+1;

      if(tipoVeicolo<=25)
        tipoVeicolo=1;
      else
        tipoVeicolo=2;
      break;
    case SECONDA_CORSIA:
      tipoVeicolo = (rand()%100)+1;

      if(tipoVeicolo<=50)
        tipoVeicolo=1;
      else
        tipoVeicolo=2;
      break;
    
    case TERZA_CORSIA:
      tipoVeicolo = (rand()%150)+1;

      if(tipoVeicolo<=75)
        tipoVeicolo=1;
      else
        tipoVeicolo=2;
      break;
  
    default:
      break;
  }


  switch (corsia)
  {
  case PRIMA_CORSIA:
    if(sensoMarciaPrimaCorsia==1){//VERSO DESTRA

      if(tipoVeicolo==1){//AUTOMOBILE
        strcpy(veicolo->idOggetto,"automobileDx");
        veicolo->x=LUNGHEZZA_AUTO;
        veicolo->y=START_Y_PRIMACORSIA;
      }
      else if(tipoVeicolo==2){//CAMION
        strcpy(veicolo->idOggetto,"camionDx");
        veicolo->x=LUNGHEZZA_CAMION;
        veicolo->y=START_Y_PRIMACORSIA;
      }
    }
    else if(sensoMarciaPrimaCorsia==2){//VERSO SINISTRA
    
      if(tipoVeicolo==1){//AUTOMOBILE
        strcpy(veicolo->idOggetto,"automobileSx");;
        veicolo->x=X_PLAYGROUND-LUNGHEZZA_AUTO;
        veicolo->y=START_Y_PRIMACORSIA;
      }
      else if(tipoVeicolo==2){//CAMION
        strcpy(veicolo->idOggetto,"camionSx");
        veicolo->x=X_PLAYGROUND-LUNGHEZZA_CAMION;
        veicolo->y=START_Y_PRIMACORSIA;
      }
    }
    break;
  
  case SECONDA_CORSIA:
    if(sensoMarciaSecondaCorsia==1){//VERSO DESTRA

      if(tipoVeicolo==1){//AUTOMOBILE
        strcpy(veicolo->idOggetto,"automobileDx");
        veicolo->x=LUNGHEZZA_AUTO;
        veicolo->y=START_Y_SECONDACORSIA;
      }
      else if(tipoVeicolo==2){//CAMION
        strcpy(veicolo->idOggetto,"camionDx");
        veicolo->x=LUNGHEZZA_CAMION;
        veicolo->y=START_Y_SECONDACORSIA;
      }
    }
    else if(sensoMarciaSecondaCorsia==2){//VERSO SINISTRA
    
      if(tipoVeicolo==1){//AUTOMOBILE
        strcpy(veicolo->idOggetto,"automobileSx");
        veicolo->x=X_PLAYGROUND-LUNGHEZZA_AUTO;
        veicolo->y=START_Y_SECONDACORSIA;
      }
      else if(tipoVeicolo==2){//CAMION
        strcpy(veicolo->idOggetto,"camionSx");
        veicolo->x=X_PLAYGROUND-LUNGHEZZA_CAMION;
        veicolo->y=START_Y_SECONDACORSIA;
      }
    }
    break;
   
  case TERZA_CORSIA:
    if(sensoMarciaPrimaCorsia==1){//VERSO DESTRA

      if(tipoVeicolo==1){//AUTOMOBILE
        strcpy(veicolo->idOggetto,"automobileDx");
        veicolo->x=LUNGHEZZA_AUTO;
        veicolo->y=START_Y_TERZACORSIA;
      }
      else if(tipoVeicolo==2){//CAMION
        strcpy(veicolo->idOggetto,"camionDx");
        veicolo->x=LUNGHEZZA_CAMION;
        veicolo->y=START_Y_TERZACORSIA;
      }
    }
    else if(sensoMarciaPrimaCorsia==2){//VERSO SINISTRA
    
      if(tipoVeicolo==1){//AUTOMOBILE
        strcpy(veicolo->idOggetto,"automobileSx");
        veicolo->x=X_PLAYGROUND-LUNGHEZZA_AUTO;
        veicolo->y=START_Y_TERZACORSIA;
      }
      else if(tipoVeicolo==2){//CAMION
        strcpy(veicolo->idOggetto,"camionSx");
        veicolo->x=X_PLAYGROUND-LUNGHEZZA_CAMION;
        veicolo->y=START_Y_TERZACORSIA;
      }
    }
    break;

  default:
    break;
  }

  if(veicolo->y == START_Y_SECONDACORSIA)
    return sensoMarciaSecondaCorsia;
  
  return sensoMarciaPrimaCorsia;
}


/**
 * @brief INIZIALIZZA LA POSIZIONE DELL'ALBERO, ED IL TIPO DI ALBERO, IN BASE AL FLUSSO E RESTITUISCE IL VALORE DEL SENSO DI MARCIA
 * 
 * @param albero STRUTTURA DATI CONTENENTE COORDINATE DELL'ALBERO
 * @return int int VALORE INTERO CHE DEFINISCE IL SENSO DI MARCIA 
 */
int initFlusso(struct posizione *albero, int flusso){

  int tipoAlbero,sensoMarcia;

  switch (flusso)
  {
    case PRIMO_FLUSSO:
      tipoAlbero = (rand()%50)+1;
      sensoMarcia = (rand()%50)+1;
  
      if(sensoMarcia<=25)
        sensoMarcia=1;
      else
        sensoMarcia=2;

      if(tipoAlbero<=25)
        tipoAlbero=1;
      else
        tipoAlbero=2;
      break;
    case SECONDO_FLUSSO:
      tipoAlbero = (rand()%100)+1;
      sensoMarcia = (rand()%100)+1;
  
      if(sensoMarcia<=50)
        sensoMarcia=1;
      else
        sensoMarcia=2;

      if(tipoAlbero<=50)
        tipoAlbero=1;
      else
        tipoAlbero=2;
      break;
    
    case TERZO_FLUSSO:
      tipoAlbero = (rand()%150)+1;
      sensoMarcia = (rand()%150)+1;
  
      if(sensoMarcia<=75)
        sensoMarcia=1;
      else
        sensoMarcia=2;

      if(tipoAlbero<=75)
        tipoAlbero=1;
      else
        tipoAlbero=2;
      break;
  
    default:
      break;
  }



  switch (flusso)
  {
  case PRIMO_FLUSSO:
    if(sensoMarcia==1){//VERSO DESTRA

      if(tipoAlbero==1){//ALBERO PICCOLO
        strcpy(albero->idOggetto,"primoAlberoDx");
        albero->x=LUNGHEZZA_ALBERO_C;
        albero->y=START_Y_PRIMOFLUSSO;
      }
      else if(tipoAlbero==2){//ALBERO GRANDE
        strcpy(albero->idOggetto,"secondoAlberoDx");
        albero->x=LUNGHEZZA_ALBERO_L;
        albero->y=START_Y_PRIMOFLUSSO;
      }
    }
    else if(sensoMarcia==2){//VERSO SINISTRA
    
      if(tipoAlbero==1){//ALBERO PICCOLO
        strcpy(albero->idOggetto,"primoAlberoSx");
        albero->x=X_PLAYGROUND-LUNGHEZZA_ALBERO_C;
        albero->y=START_Y_PRIMOFLUSSO;
      }
      else if(tipoAlbero==2){//ALBERO GRANDE
        strcpy(albero->idOggetto,"secondoAlberoSx");
        albero->x=X_PLAYGROUND-LUNGHEZZA_ALBERO_L;
        albero->y=START_Y_PRIMOFLUSSO;
      }
    }
    break;
  
  case SECONDO_FLUSSO:
    if(sensoMarcia==1){//VERSO DESTRA

      if(tipoAlbero==1){//ALBERO PICCOLO
        strcpy(albero->idOggetto,"primoAlberoDx");
        albero->x=LUNGHEZZA_ALBERO_C;
        albero->y=START_Y_SECONDOFLUSSO;
      }
      else if(tipoAlbero==2){//ALBERO GRANDE
        strcpy(albero->idOggetto,"secondoAlberoDx");
        albero->x=LUNGHEZZA_ALBERO_L;
        albero->y=START_Y_SECONDOFLUSSO;
      }
    }
    else if(sensoMarcia==2){//VERSO SINISTRA
    
      if(tipoAlbero==1){//ALBERO PICCOLO
        strcpy(albero->idOggetto,"primoAlberoSx");
        albero->x=X_PLAYGROUND-LUNGHEZZA_ALBERO_C;
        albero->y=START_Y_SECONDOFLUSSO;
      }
      else if(tipoAlbero==2){//ALBERO GRANDE
        strcpy(albero->idOggetto,"secondoAlberoSx");
        albero->x=X_PLAYGROUND-LUNGHEZZA_ALBERO_L;
        albero->y=START_Y_SECONDOFLUSSO;
      }
    }
    break;
   
  case TERZO_FLUSSO:
    if(sensoMarcia==1){//VERSO DESTRA

      if(tipoAlbero==1){//ALBERO PICCOLO
        strcpy(albero->idOggetto,"primoAlberoDx");
        albero->x=LUNGHEZZA_ALBERO_C;
        albero->y=START_Y_TERZOFLUSSO;
      }
      else if(tipoAlbero==2){//ALBERO GRANDE
        strcpy(albero->idOggetto,"secondoAlberoDx");
        albero->x=LUNGHEZZA_ALBERO_L;
        albero->y=START_Y_TERZOFLUSSO;
      }
    }
    else if(sensoMarcia==2){//VERSO SINISTRA
    
      if(tipoAlbero==1){//ALBERO PICCOLO
        strcpy(albero->idOggetto,"primoAlberoSx");
        albero->x=X_PLAYGROUND-LUNGHEZZA_ALBERO_C;
        albero->y=START_Y_TERZOFLUSSO;
      }
      else if(tipoAlbero==2){//ALBERO GRANDE
        strcpy(albero->idOggetto,"secondoAlberoSx");
        albero->x=X_PLAYGROUND-LUNGHEZZA_ALBERO_L;
        albero->y=START_Y_TERZOFLUSSO;
      }
    }
    break;

  default:
    break;
  }
  return sensoMarcia;
}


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
 * @brief PROCEDURA CHE AGGIORNA IL VETTORE "posizioni_entita" CON LE NUOVE POSIZIONI COMUNICATE
 *        DAI PROCESSI ALLA PIPE, CON LA STRUTTURA "valore_letto"
 * 
 * @param valore_letto DATI APPENA LETTI DALLA PIPE
 * @param posizioni_entita VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA"
 */
void aggiornaPosizioni(struct posizione valore_letto, struct posizione posizioni_entita[NUMERO_ENTITA],WINDOW* finestra){

  if(strcmp(valore_letto.idOggetto, "ranaFerma")==0){           /*ENTITA RANA*/
    strcpy(posizioni_entita[0].idOggetto, "ranaFerma");
    posizioni_entita[0].x=valore_letto.x;
    posizioni_entita[0].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "automobileDx")==0 || strcmp(valore_letto.idOggetto, "automobileSx")==0 || 
          strcmp(valore_letto.idOggetto, "camionDx")==0     || strcmp(valore_letto.idOggetto, "camionSx")==0){   
  
    if (valore_letto.y==START_Y_PRIMACORSIA){
      strcpy(posizioni_entita[1].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[1].x=valore_letto.x;
      posizioni_entita[1].y=valore_letto.y;
    }
    else if (valore_letto.y==START_Y_SECONDACORSIA){  
      strcpy(posizioni_entita[2].idOggetto, valore_letto.idOggetto);  
      posizioni_entita[2].x=valore_letto.x;
      posizioni_entita[2].y=valore_letto.y;
    }
    else if (valore_letto.y==START_Y_TERZACORSIA){  
      strcpy(posizioni_entita[3].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[3].x=valore_letto.x;
      posizioni_entita[3].y=valore_letto.y;
    }
  }
  else if(strcmp(valore_letto.idOggetto, "primoAlberoSx")==0 || strcmp(valore_letto.idOggetto, "primoAlberoDx")==0 || 
          strcmp(valore_letto.idOggetto, "secondoAlberoSx")==0 || strcmp(valore_letto.idOggetto, "secondoAlberoDx")==0){   /*ENTITA ALBERO*/

    if (valore_letto.y==START_Y_PRIMOFLUSSO){
      
      strcpy(posizioni_entita[4].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[4].x=valore_letto.x;
      posizioni_entita[4].y=valore_letto.y;
    }
    else if (valore_letto.y==START_Y_SECONDOFLUSSO){  
      strcpy(posizioni_entita[5].idOggetto, valore_letto.idOggetto);  
      posizioni_entita[5].x=valore_letto.x;
      posizioni_entita[5].y=valore_letto.y;
    }
    else if (valore_letto.y==START_Y_TERZOFLUSSO){  
      strcpy(posizioni_entita[6].idOggetto, valore_letto.idOggetto); 
      posizioni_entita[6].x=valore_letto.x;
      posizioni_entita[6].y=valore_letto.y;
    }
  }

  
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
 * @brief 
 * 
 * @param ranaInfo 
 */
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]){

  memset(posizioni_entita, 0, sizeof(struct posizione)*NUMERO_ENTITA);

  posizioni_entita[0].x=START_X_RANA;
  posizioni_entita[0].y=START_Y_RANA;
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
    case PRIMA_TANA_X:
      return 1;
      break;
    case SECONDA_TANA_X:
      return 2;
      break;
    case TERZA_TANA_X:
      return 3;
      break;
    case QUARTA_TANA_X:
      return 4;
      break;
    case QUINTA_TANA_X:
      return 5;
      break;
    }
  }

  return 0;                 /*NESSUN INGRESSO NELLE TANE RILEVATO*/
}

/**
 * @brief DEFINISCE IL VALORE DI TIMEOUT PER I PROCESSI CHE STAMPANO VEICOLI O ALBERI
 * 
 * @param corsia_flusso INTERO UTILIZZATO PER DISTINGUERE LE CORSIE DELLA STRADA, O I FLUSSI DEL FIUME
 * @param strada_fiume INTERO UTILIZZATO PER DISTINGUERE L'AUTOSTRADA O IL FIUME
 * @return VALORE DEL TIMEOUT RELATIVO ALLA FUNZIONE
 */
int setTimeout(int corsia_flusso, int strada_fiume){

  switch (strada_fiume)
  {
    case AUTOSTRADA:
      switch (corsia_flusso)
      {
        case PRIMA_CORSIA:
          return 150;
        break;

        case SECONDA_CORSIA:
          return 120;
        break;

        case TERZA_CORSIA:
          return 110;
        break;

        default:
          break;
      }
      break;


    case FIUME:
      switch (corsia_flusso)
      {
        case PRIMO_FLUSSO:
          return 200;
        break;

        case SECONDO_FLUSSO:
          return 300;
        break;

        case TERZO_FLUSSO:
          return 400;
        break;

        default:
          break;
      }
      break;
      break;
    
    default:
      break;
  }
}




void debug(WINDOW* finestra,  struct ranaInfo ranaInfo){
  wrefresh(finestra);
  mvwprintw(finestra, 1, 1, "alb[1]-[%d]", ranaInfo.temp_x_alberi[1]);
  mvwprintw(finestra, 2, 1, "alb[2]-[%d]", ranaInfo.temp_x_alberi[2]);
  mvwprintw(finestra, 3, 1, "alb[3]-[%d]", ranaInfo.temp_x_alberi[3]);

  mvwprintw(finestra, 1, 14, "rana t tem-[%d ]", ranaInfo.temp_x_alberi[0]);
  mvwprintw(finestra, 2, 14, "x rana trasp-[%d ]", ranaInfo.x_rana_trasportata);
  mvwprintw(finestra, 3, 14, "diff trasp-[%d ]", ranaInfo.differenza_trasporto);

  mvwprintw(finestra, 1, 35, "traspo-[%d ]", ranaInfo.trasportata);
  mvwprintw(finestra, 2, 35, "dx-[%d ]", ranaInfo.passo_destra);
  mvwprintw(finestra, 3, 35, "sx-[%d ]", ranaInfo.passo_sinistra);
}