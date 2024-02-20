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

  coccodrillo->direzione = (rand()%2)+1;            /*VIENE STABILITO LA DIREZIONE*/

  setTipoCoccodrillo(coccodrillo);
  
  for (int i = PRIMO_FLUSSO, y = START_Y_PRIMOFLUSSO; i <= OTTAVO_FLUSSO; i++, y-=3)
  {
    if(i == flusso){
      coccodrillo->y=y;
      if(coccodrillo->direzione==1)//VERSO DESTRA
        coccodrillo->x=COCCODRILLO_START_DX;
      else if(coccodrillo->direzione==2)//VERSO SINISTRA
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

  coccodrillo->tipo = (rand()%2)+1;   /*VIENE STABILIO IN MODO CASUALE*/
  int coordinateImmersione[16];
  for (int i = 0, x=31; i < 16; i++, x+=5)
    coordinateImmersione[i]=x;

  if(coccodrillo->tipo==1){
    if(coccodrillo->direzione==1)
      coccodrillo->idOggetto=1;
    else
      coccodrillo->idOggetto=2;
  }
  else{
    if(coccodrillo->direzione==1)
      coccodrillo->idOggetto=3;
    else
      coccodrillo->idOggetto=4;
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

  pianta->idOggetto=id;
  switch (id)
  {
    case ID_PIANTA_1:
        pianta->x=coordinatePiante[(rand()%8)+0];  
        pianta->y=(rand()%4)+6;
      break;

    case ID_PIANTA_2:
        pianta->x=coordinatePiante[(rand()%8)+8];
        pianta->y=(rand()%4)+6;
      break;
    
    case ID_PIANTA_3:
        pianta->x=coordinatePiante[(rand()%8)+16];  
        pianta->y=(rand()%4)+6;
      break;

    default:
      break;
  }

  if(pianta->y==8)
    pianta->y--;
}


/**
 * @brief PROCEDURA CHE INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER LE INFORMAZIONI DI GIOCO
 *        CON LE INFORMAZIONI DI GIOCO INIZIALI
 * 
 * @param playerInfo STRUTTURA DATI PER LE INFORMAZIONI DI GIOCO
 */
void initPlayerInfo(struct gameInfo *playerInfo){
  playerInfo->vite=5;
  playerInfo->taneRimaste=5;
  playerInfo->tempoResiduo=60;
  playerInfo->punteggio=0;
  playerInfo->bonusPoints=0;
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
    posizioni_entita->direzione=-100;
    posizioni_entita->idOggetto=-100;
    posizioni_entita->tipo=-100;
    posizioni_entita->x=-100;
    posizioni_entita->y=-100;
    posizioni_entita->x_immersione=-100;
  }
  
}


/**
 * 
*/
bool animazioneCoccodrilloNemico(int i, struct posizione *pos_coccodrillo, int idCoccodrillo){
  bool immersione = false;
  bool azzera=false;

  if(pos_coccodrillo->x == pos_coccodrillo->x_immersione)
  { 
    immersione=true;
            
    if(i==0 || i==2 || i==4 || i==6 || i==8)
      pos_coccodrillo->idOggetto=ID_SPAZIO_VUOTO;
    if(i==1 || i==3 || i==5 || i==7)
      pos_coccodrillo->idOggetto=idCoccodrillo;
    if(i==9)
      pos_coccodrillo->idOggetto=ANNEGA_RANA;
    if(i>9){
        immersione=false;
        i=0;
        setTipoCoccodrillo(pos_coccodrillo);
        idCoccodrillo=pos_coccodrillo->idOggetto;
        azzera=true;
      }
    }

  if(azzera){
    if(pos_coccodrillo->direzione==1)
      pos_coccodrillo->x = COCCODRILLO_START_DX;
    else if(pos_coccodrillo->direzione==2)
      pos_coccodrillo->x = COCCODRILLO_START_SX;

    azzera=false;
    napms((rand()%400)+200);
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
bool animazioneCoccodrilloBuono(int i, struct posizione *pos_coccodrillo, int idCoccodrillo){

  bool animazione = false;
  
  if(pos_coccodrillo->direzione == 1 && pos_coccodrillo->x + LUNGHEZZA_COCCODRILLO >= X_PLAYGROUND)
  { 
    animazione=true;
            
    if(i==0 || i==2 || i==4 || i==6 || i==8)
      pos_coccodrillo->idOggetto=ID_SPAZIO_VUOTO;
    if(i==1 || i==3 || i==5 || i==7)
      pos_coccodrillo->idOggetto=idCoccodrillo;
    if(i==9)
      pos_coccodrillo->idOggetto=ANNEGA_RANA;
    if(i>9){
        pos_coccodrillo->x = COCCODRILLO_START_DX;
        animazione=false;
        i=0;
        setTipoCoccodrillo(pos_coccodrillo);
        idCoccodrillo=pos_coccodrillo->idOggetto;
        napms((rand()%400)+200);
    }
  }
  else if(pos_coccodrillo->direzione == 2 && pos_coccodrillo->x <= START_X_FLUSSI+1)
  {
      animazione=true;
            
      if(i==0 || i==2 || i==4 || i==6 || i==8)
        pos_coccodrillo->idOggetto=ID_SPAZIO_VUOTO;
      if(i==1 || i==3 || i==5 || i==7)
        pos_coccodrillo->idOggetto=idCoccodrillo;
      if(i==9)
        pos_coccodrillo->idOggetto=ANNEGA_RANA;
      if(i>9){
        pos_coccodrillo->x = COCCODRILLO_START_SX;
        animazione=false;
        i=0;
        setTipoCoccodrillo(pos_coccodrillo);
        idCoccodrillo=pos_coccodrillo->idOggetto;
        napms((rand()%400)+200);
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
void aggiornaPosizioni(int *fd_coordinate, struct posizione posizioni_entita[NUMERO_ENTITA]){

  struct posizione valore_letto;

    read(fd_coordinate[0],&valore_letto,sizeof(valore_letto));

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
      for (int y=START_Y_PRIMOFLUSSO, indice=8; y >= START_Y_OTTAVOFLUSSO; y-=3, indice++){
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


void initSegnali(struct segnali *segnaliGioco){
  segnaliGioco->trasportoRana=false;
  segnaliGioco->coccodrilloTrasporto=-1;
  segnaliGioco->direzioneTrasporto=0;
  segnaliGioco->y_ranaSalita=-1;
  segnaliGioco->x_ranaSalita=-1;

  segnaliGioco->ranaAnnegata=false;
  segnaliGioco->disattivaProiettileRana=false;

  segnaliGioco->convertiNemico=false;
  segnaliGioco->nemicoColpito=-1;

  segnaliGioco->disattivaProiettilePianta=false;
  segnaliGioco->idProiettilePianta=-100;

  segnaliGioco->piantaUccisa=false;
  segnaliGioco->idPiantaUccisa=-100;
}


/**
 * @brief 
 * 
 * @param posizioni_entita 
 * @param fd_segnali 
 */
void gestoreCollisioni(int *fd_segnali, struct posizione posizioni_entita[NUMERO_ENTITA], struct segnali *segnaliGioco){


  /*CONTROLLA SE LA RANA VIENE TRASPORTATA DA UN COCCODRILLO*/
  segnaliGioco->trasportoRana=false;
  for (int i = 8; i <= 15; i++)
  {
    if(isSopraCoccodrillo(posizioni_entita[i], posizioni_entita[0])){

      /*RANA ANNEGA SE E' SOPRA UN COCCODRILLO CHE SI IMMERGE*/
      if(posizioni_entita[i].idOggetto==ANNEGA_RANA)
        segnaliGioco->ranaAnnegata=true;
      else{
        segnaliGioco->trasportoRana=true;
        segnaliGioco->coccodrilloTrasporto=i-7;
        segnaliGioco->y_ranaSalita=posizioni_entita[0].y;
        segnaliGioco->x_ranaSalita=posizioni_entita[0].x;
      }
    }
  }

  /*RANA ANNEGA SE CADE IN ACQUA*/
  if(segnaliGioco->trasportoRana==false && posizioni_entita[0].y <= 32 && posizioni_entita[0].y >= 11)  
    segnaliGioco->ranaAnnegata=true;
  


  /*SE IL PROIETTILE NON E' STATO SPARATO O E' STATO RESETTATO, SI PONE A FALSE IL BOOLEANO*/
  if(posizioni_entita[1].y==-1){
    segnaliGioco->disattivaProiettileRana=false;
  }
    
  /*SE PROIETTILE COLLIDE CON COCCODRILLO BUONO VIENE DISTRUTTO*/
  for (int i = 8; i <= 15; i++)
  {
    if(posizioni_entita[i].idOggetto==ID_BUONO_DX || posizioni_entita[i].idOggetto==ID_BUONO_SX)
      if(posizioni_entita[1].y >= posizioni_entita[i].y && posizioni_entita[1].y <= posizioni_entita[i].y)
        if(posizioni_entita[1].x+2 >= posizioni_entita[i].x && posizioni_entita[1].x+2 <= posizioni_entita[i].x+14)
          segnaliGioco->disattivaProiettileRana=true;
  }

  /*SE IL COCCODRILLO E' GIA' STATO CONVERTITO IN BUONO SI REINIZIALIZZANO I PARAMETRI*/
  if(segnaliGioco->convertiNemico==true && posizioni_entita[segnaliGioco->nemicoColpito].tipo==1){
    segnaliGioco->convertiNemico=false;
    segnaliGioco->nemicoColpito=-100;
  }

  /*SE PROIETTILE COLLIDE CON COCCODRILLO NEMICO QUESTO DIVIENE BUONO*/
  for (int i = 8; i <= 15; i++)
  {
    if(posizioni_entita[i].idOggetto==ID_NEMICO_DX || posizioni_entita[i].idOggetto==ID_NEMICO_SX)
      if(posizioni_entita[1].y >= posizioni_entita[i].y && posizioni_entita[1].y <= posizioni_entita[i].y)
        if(posizioni_entita[1].x+2 >= posizioni_entita[i].x && posizioni_entita[1].x+2 <= posizioni_entita[i].x+14){
          segnaliGioco->disattivaProiettileRana=true;
          segnaliGioco->convertiNemico=true;
          segnaliGioco->nemicoColpito=i-7;
        }
  }

  /*SE PROIETTILE DI PIANTA HA COLLISO VENGONO REINIZIALIZZATI I PARAMETRI*/
  for (int i = 2; i < 5; i++)
  {
    if(posizioni_entita[i].idOggetto==segnaliGioco->idProiettilePianta && posizioni_entita[i].x==-1){
      segnaliGioco->disattivaProiettilePianta=false;
      segnaliGioco->idProiettilePianta=-100;
    }
  }

  /*SE PROIETTILE DI RANA E PIANTA COLLIDONO, ENTRAMBI SI DISTRUGGONO*/
  for (int id=ID_PROIETTILE_PIANTA_3, indice=2; id >= ID_PROIETTILE_PIANTA_1; id--, indice++){
      if(posizioni_entita[1].y == posizioni_entita[indice].y){
        if(posizioni_entita[1].x == posizioni_entita[indice].x){
          segnaliGioco->disattivaProiettileRana=true;
          segnaliGioco->disattivaProiettilePianta=true;
          segnaliGioco->idProiettilePianta=id;
        }
      }
  } 

  /*SE PROIETTILE DI PIANTA COLPISCE RANA, RANA ANNEGA E PROIETTILE DISTRUTTO*/
  for (int id=ID_PROIETTILE_PIANTA_3, indice=2; id >= ID_PROIETTILE_PIANTA_1; id--, indice++){
      if(posizioni_entita[0].y == posizioni_entita[indice].y){
        if(posizioni_entita[0].x+2 == posizioni_entita[indice].x){
          segnaliGioco->disattivaProiettilePianta=true;
          segnaliGioco->idProiettilePianta=id;
          segnaliGioco->ranaAnnegata=true;
        }
      }
  } 

  /*SE RANA COLPISCE PIANTA RANA MUORE*/
  for (int indice=5; indice < 8; indice++){
      if(posizioni_entita[indice].y > posizioni_entita[0].y && posizioni_entita[indice].y <= posizioni_entita[0].y+2)
        if(posizioni_entita[indice].x==posizioni_entita[0].x)
          segnaliGioco->ranaAnnegata=true;
  } 

  /*SE RANA COLPISCE PIANTA RANA MUORE*/
  for (int indice=5; indice < 8; indice++){
      if(posizioni_entita[indice].y == posizioni_entita[1].y){
        if(posizioni_entita[indice].x+2==posizioni_entita[1].x){
          segnaliGioco->idPiantaUccisa=posizioni_entita[indice].idOggetto;
          segnaliGioco->piantaUccisa=true;
          segnaliGioco->disattivaProiettileRana=true;
        }
      }
  } 
  
  /*SE LA PIANTA E' STATA COLPITA SI RIPRISTINANO LE VARIABILI*/
  if(segnaliGioco->piantaUccisa==true && posizioni_entita[segnaliGioco->idPiantaUccisa-6].x == -1){
    segnaliGioco->idPiantaUccisa=-100;
    segnaliGioco->piantaUccisa=false;
  }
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
    return 0;
}


void debug(WINDOW* finestra, int x){
  mvwprintw(finestra, 2, 3, "x- %d", x);
  wrefresh(finestra);
}


/**
 * @brief 
 * 
 * @param playerInfo 
 * @return true 
 * @return false 
 */
bool checkPunteggio(struct gameInfo playerInfo){

  if(playerInfo.vite==0)
    return true;
  else if(playerInfo.taneRimaste==0)
    return true;
  else if(playerInfo.tempoResiduo==0)
    return true;
}