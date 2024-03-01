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
void aggiornaPosizioni(int r_fd_coordinate, struct posizione posizioni_entita[NUMERO_ENTITA]){

  struct posizione valore_letto;

    read(r_fd_coordinate,&valore_letto,sizeof(valore_letto));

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


void initSegnali(struct segnali *segnaliCollisioni){
  segnaliCollisioni->trasportoRana=false;
  segnaliCollisioni->coccodrilloTrasporto=-1;
  segnaliCollisioni->direzioneTrasporto=0;
  segnaliCollisioni->y_ranaSalita=-1;
  segnaliCollisioni->x_ranaSalita=-1;

  segnaliCollisioni->disattivaProiettileRana=false;

  segnaliCollisioni->convertiNemico=false;
  segnaliCollisioni->nemicoColpito=-1;

  segnaliCollisioni->disattivaProiettilePianta=false;
  segnaliCollisioni->idProiettilePianta=-100;

  segnaliCollisioni->piantaUccisa=false;
  segnaliCollisioni->idPiantaUccisa=-100;

  segnaliCollisioni->ranaAnnegata=false;
  segnaliCollisioni->idTanaChiusa=-1;

  for (int i = 0; i < 9; i++)
  {
    segnaliCollisioni->flagPuntiProgresso[i]=false;
  }
  
}


/**
 * @brief 
 * 
 * @param posizioni_entita 
 * @param fd_segnali 
 */
void gestoreCollisioni(int r_fd_timerManche, struct posizione posizioni_entita[NUMERO_ENTITA], struct segnali *segnaliCollisioni, struct gameInfo *playerInfo){

  read(r_fd_timerManche, &playerInfo->tempoResiduo,sizeof(int));

/*
  
  //CONTROLLA SE LA RANA VIENE TRASPORTATA DA UN COCCODRILLO
  segnaliCollisioni->trasportoRana=false;
  for (int i = 8; i <= 15; i++)
  {
    if(isSopraCoccodrillo(posizioni_entita[i], posizioni_entita[0])){

      //RANA ANNEGA SE E' SOPRA UN COCCODRILLO CHE SI IMMERGE
      if(posizioni_entita[i].idOggetto==ANNEGA_RANA)
        segnaliCollisioni->ranaAnnegata=true;
      else{
        segnaliCollisioni->trasportoRana=true;
        segnaliCollisioni->coccodrilloTrasporto=i-7;
        segnaliCollisioni->y_ranaSalita=posizioni_entita[0].y;
        segnaliCollisioni->x_ranaSalita=posizioni_entita[0].x;
      }
    }
  }

  //RANA ANNEGA SE CADE IN ACQUA
  if(segnaliCollisioni->trasportoRana==false && posizioni_entita[0].y <= 32 && posizioni_entita[0].y >= 11){
    segnaliCollisioni->ranaAnnegata=true;
    playerInfo->punteggio-=1;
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

  

  //SE IL COCCODRILLO E' GIA' STATO CONVERTITO IN BUONO SI REINIZIALIZZANO I PARAMETRI
  if(segnaliCollisioni->convertiNemico==true && posizioni_entita[segnaliCollisioni->nemicoColpito].tipo==1){
    segnaliCollisioni->convertiNemico=false;
    segnaliCollisioni->nemicoColpito=-100;
  }
  //SE PROIETTILE COLLIDE CON COCCODRILLO NEMICO QUESTO DIVIENE BUONO
  for (int i = 8; i <= 15; i++)
  {
    if(posizioni_entita[i].idOggetto==ID_NEMICO_DX || posizioni_entita[i].idOggetto==ID_NEMICO_SX)
      if(posizioni_entita[1].y >= posizioni_entita[i].y && posizioni_entita[1].y <= posizioni_entita[i].y)
        if(posizioni_entita[1].x+2 >= posizioni_entita[i].x && posizioni_entita[1].x+2 <= posizioni_entita[i].x+14){
          segnaliCollisioni->disattivaProiettileRana=true;
          segnaliCollisioni->convertiNemico=true;
          segnaliCollisioni->nemicoColpito=i-7;
        }
  }
  //SE PROIETTILE DI PIANTA HA COLLISO VENGONO REINIZIALIZZATI I PARAMETRI
  for (int i = 2; i < 5; i++)
  {
    if(posizioni_entita[i].idOggetto==segnaliCollisioni->idProiettilePianta && posizioni_entita[i].x==-1){
      segnaliCollisioni->disattivaProiettilePianta=false;
      segnaliCollisioni->idProiettilePianta=-100;
    }
  }

  //SE PROIETTILE DI RANA E PIANTA COLLIDONO, ENTRAMBI SI DISTRUGGONO
  for (int id=ID_PROIETTILE_PIANTA_3, indice=2; id >= ID_PROIETTILE_PIANTA_1; id--, indice++){
      if(posizioni_entita[1].y == posizioni_entita[indice].y){
        if(posizioni_entita[1].x == posizioni_entita[indice].x){
          segnaliCollisioni->disattivaProiettileRana=true;
          segnaliCollisioni->disattivaProiettilePianta=true;
          segnaliCollisioni->idProiettilePianta=id;
        }
      }
  } 
  
  //SE PROIETTILE DI PIANTA COLPISCE RANA, RANA ANNEGA E PROIETTILE DISTRUTTO
  for (int id=ID_PROIETTILE_PIANTA_3, indice=2; id >= ID_PROIETTILE_PIANTA_1; id--, indice++){
      if(posizioni_entita[0].y == posizioni_entita[indice].y){
        if(posizioni_entita[0].x+2 == posizioni_entita[indice].x){
          segnaliCollisioni->disattivaProiettilePianta=true;
          segnaliCollisioni->idProiettilePianta=id;
          segnaliCollisioni->ranaAnnegata=true;
        }
      }
  } 

  
  //SE RANA COLPISCE PIANTA RANA MUORE
  for (int indice=5; indice < 8; indice++){
      if(posizioni_entita[indice].y > posizioni_entita[0].y && posizioni_entita[indice].y <= posizioni_entita[0].y+2){
        if(posizioni_entita[indice].x==posizioni_entita[0].x){
          segnaliCollisioni->ranaAnnegata=true;
          playerInfo->punteggio-=2;
        }
      }
  } 

  //SE RANA COLPISCE PIANTA CON PROIETTILE ESSA MUORE
  for (int indice=5; indice < 8; indice++){
      if(posizioni_entita[indice].y == posizioni_entita[1].y){
        if(posizioni_entita[indice].x+2==posizioni_entita[1].x){
          segnaliCollisioni->idPiantaUccisa=posizioni_entita[indice].idOggetto;
          segnaliCollisioni->piantaUccisa=true;
          segnaliCollisioni->disattivaProiettileRana=true;
        }
      }
  } 
  
  //SE LA PIANTA E' STATA COLPITA SI RIPRISTINANO LE VARIABILI E RANA +2 PUNTI
  if(segnaliCollisioni->piantaUccisa==true && posizioni_entita[segnaliCollisioni->idPiantaUccisa-6].x == -1){
    segnaliCollisioni->idPiantaUccisa=-100;
    segnaliCollisioni->piantaUccisa=false;
    playerInfo->punteggio+=2;
  }
*/
  //RANA ANNEGA SE ENTRA IN TANA GIÀ CHIUSA E PERDE 2 PUNTI
  segnaliCollisioni->idTanaChiusa=rilevaTana(posizioni_entita[0]);
  if(playerInfo->schemaTane[segnaliCollisioni->idTanaChiusa-1]==1){
    segnaliCollisioni->ranaAnnegata=true;
    playerInfo->punteggio-=2;
  }
  //2 PUNTI SE ENTRA IN UNA TANA APERTA
  else if(segnaliCollisioni->idTanaChiusa>0){
    playerInfo->punteggio+=2;
  }


  for (int y = START_Y_RANA-PASSOY, index=0; index < 8; y-=PASSOY, index++)
  {
    if(posizioni_entita[0].y == y && !segnaliCollisioni->flagPuntiProgresso[index] &&  y%2==0 ){
      segnaliCollisioni->flagPuntiProgresso[index]=true;
      playerInfo->punteggio+=1;
    }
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
    return -1;
}


void debug(WINDOW* finestra, int x){
  mvwprintw(finestra, 2, 3, "x- %d", x);
  wrefresh(finestra);
}

/**
 * @brief PROCEDURA CHE INIZIALIZZA LA STRUTTURA DATI UTILIZZATA PER LE INFORMAZIONI DI GIOCO
 *        CON LE INFORMAZIONI DI GIOCO INIZIALI
 * 
 * @param playerInfo STRUTTURA DATI PER LE INFORMAZIONI DI GIOCO
 */
void initPlayerInfo(struct gameInfo *playerInfo){
  playerInfo->vite=5;
  playerInfo->taneRimaste=6;
  playerInfo->tempoResiduo=200000;
  playerInfo->punteggio=0;

  for (int i = 0; i < 5; i++)
    playerInfo->schemaTane[i]=0;

}

void initSegnaliManche(struct segnaliManche *segnaliManche){
  segnaliManche->ranaMorta=false;
  segnaliManche->tempoScaduto=false;
  segnaliManche->tanaChiusa=false;
  segnaliManche->idTanaChiusa=-100;
}

/**
 * @brief 
 * 
 * @param playerInfo 
 * @return true 
 * @return false 
 */
bool checkPunteggio(struct gameInfo playerInfo){

  if(playerInfo.vite==0 || playerInfo.taneRimaste==0)
    return true;
}


/**
 * @brief 
 * 
 * @param playerInfo 
 */
void calcolaPunteggio(struct gameInfo *playerInfo){
  if(playerInfo->segnaliManche.ranaMorta==true)
    playerInfo->vite--;
  else if(playerInfo->segnaliManche.tempoScaduto==true)
    playerInfo->vite--;
  else if(playerInfo->segnaliManche.tanaChiusa==true){
    playerInfo->taneRimaste--;
    playerInfo->schemaTane[playerInfo->segnaliManche.idTanaChiusa-1]=1;
  }

}


/**
 * @brief 
 * 
 * @param infoWin 
 * @param gameBox 
 */
void gestoreProcessi(struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox) {

    int fd_coordinate[2];         // Pipe per la comunicazione dal primo figlio al padre
    int fd_giocoAttivo[2];        // Pipe per la comunicazione dal padre al primo figlio
    int fd_segnali[2];            // Pipe per la comunicazione dal padre al primo figlio
    int fd_trasporto[2];            // Pipe per la comunicazione TRA FIGLIO COCCODRILLO SCRIVE A RANA CHE LEGGE
    int fd_timerManche[2];            

    pid_t children[NUMERO_PROCESSI]; // Array di PID dei processi figli
    int i;

    // Creo le pipe
    if (pipe(fd_coordinate) < 0 || pipe(fd_giocoAttivo) < 0 || pipe(fd_segnali) < 0 || pipe(fd_trasporto) < 0 || pipe(fd_timerManche) < 0) {
        perror("Pipe error");
        exit(1);
    }

    //PIPE TIMER NON BLOCCANTE
    fcntl(fd_timerManche[0], F_SETFL, O_NONBLOCK);

    while (1) {

      for (i = 0; i < NUMERO_PROCESSI; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Fork error");
            exit(1);
        } 
        else if (pid == 0) { // Processo figlio

          switch (i) { 	
		        case 0: 
              close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe3
              close(fd_giocoAttivo[1]); // Chiudo il lato di scrittura della pipe1
              close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_timerManche[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
              close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre

              rana(fd_coordinate[1], fd_giocoAttivo[0], fd_segnali[0], fd_trasporto[0]);
			        break;//causa l'uscita immediata dallo switch  

		        case 1 ... 8: 
              close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe3
              close(fd_trasporto[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_giocoAttivo[1]); // Chiudo il lato di scrittura della pipe1
              close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_timerManche[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
              close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre

              coccodrillo(fd_coordinate[1], fd_trasporto[1], fd_giocoAttivo[0], fd_segnali[0], i);
			        break;//causa l'uscita immediata dallo switch  

		        case 9 ... 11: 
              close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe3
              close(fd_giocoAttivo[1]); // Chiudo il lato di scrittura della pipe1
              close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_timerManche[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
              close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre

              pianta(fd_coordinate[1], fd_giocoAttivo[0], fd_segnali[0], i+2);
			        break;//causa l'uscita immediata dallo switch  

		        case 12: 
              close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe3
              close(fd_coordinate[1]); // Chiudo il lato di lettura della pipe3
              close(fd_giocoAttivo[0]); // Chiudo il lato di scrittura della pipe1
              close(fd_giocoAttivo[1]); // Chiudo il lato di scrittura della pipe1
              close(fd_segnali[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_timerManche[0]); // Chiudo il lato di scrittura della pipe2 nel processo padre

              timerManche(fd_timerManche[1]);
			        break;//causa l'uscita immediata dallo switch   

            case 13: 
              close(fd_giocoAttivo[0]); // Chiudo il lato di lettura della pipe1
              close(fd_segnali[0]); // Chiudo il lato di lettura della pipe3
              close(fd_coordinate[1]); // Chiudo il lato di scrittura della pipe3
              close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre
              close(fd_trasporto[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2

              int datiFineManche=mancheControl(fd_giocoAttivo[1], fd_segnali[1], fd_coordinate[0], fd_timerManche[0], playerInfo, infoWin, gameBox);

              exit(datiFineManche);
			        break; 
    
		        default: 
			        break; 
		       } 

        }
        else // Processo padre
          children[i] = pid; // Salvo il PID del processo figlio
      }

      close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe1 nel processo padre
      close(fd_coordinate[1]); // Chiudo il lato di scrittura della pipe1 nel processo padre
      close(fd_giocoAttivo[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
      close(fd_giocoAttivo[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre
      close(fd_segnali[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
      close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre
      close(fd_trasporto[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
      close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre
      close(fd_timerManche[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
      close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre

      int datiFineManche=-1;

      // Aspetto che tutti i processi figli terminino
      for (i = 0; i < NUMERO_PROCESSI-1; i++)
        waitpid(children[i], NULL, 0);
      // Aspetto che il processo mancheControl termini e prelevo exit status
      waitpid(children[13], &datiFineManche, 0);

      elaboraDatiFineManche(datiFineManche, playerInfo);

      break;
    }
}


/**
 * @brief 
 * 
 * @param datiFineManche 
 * @param playerInfo 
 */
void elaboraDatiFineManche(int datiFineManche, struct gameInfo *playerInfo){
      int statusFineManche;
      
      playerInfo->punteggio=((WEXITSTATUS(datiFineManche) >> 3) & 0b11111);
      statusFineManche= WEXITSTATUS(datiFineManche) & 0b111;

      if (WIFEXITED(datiFineManche)) {

        if(statusFineManche==6)
          playerInfo->segnaliManche.ranaMorta=true;
        else if(statusFineManche>=1 && statusFineManche<=5){
          playerInfo->segnaliManche.tanaChiusa=true;
          playerInfo->segnaliManche.idTanaChiusa=statusFineManche;
        }
        else if(statusFineManche==0)
          playerInfo->segnaliManche.tempoScaduto=true;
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
bool controlloFineManche(struct gameInfo playerInfo, struct segnali segnaliCollisioni, int *status){

  if(segnaliCollisioni.ranaAnnegata){
    *status=6;
    return false;
  }
  else if (segnaliCollisioni.idTanaChiusa>0)
  {
    *status=segnaliCollisioni.idTanaChiusa;
    return false;  
  }
  else if (playerInfo.tempoResiduo==0)
  {
    *status=0;
    return false;  
  }

  return true;
}



void aggiornaPunteggio(int r_fd_timerManche, struct posizione pos_rana, struct gameInfo *playerInfo){

  read(r_fd_timerManche, &playerInfo->tempoResiduo,sizeof(int));

  //if(pos_rana.y>START_Y_RANA-PASSOY)
    //playerInfo->punteggio+=1;
}


// Funzione per ottenere il primo valore dalla variabile intera
int getPunteggio( int combined) {
    return combined >> 3; // Sposta i primi 3 bit verso destra per ottenere il punteggio
}

// Funzione per ottenere il secondo valore dalla variabile intera
int getStatus( int combined) {
    return combined & 0x7; // Maschera per ottenere gli ultimi 3 bit per ottenere lo status
}

// Funzione per combinare i due valori in un'unica variabile intera
int combinaValori(struct gameInfo *playerInfo, int statusFineManche) {
    if(playerInfo->punteggio<0)
        playerInfo->punteggio=0;
    
    else if(playerInfo->punteggio>31)
        playerInfo->punteggio=31;

    unsigned char status = 0; // Usiamo un byte per la variabile status

    // Memorizziamo i 5 bit del primo valore negli 5 bit più significativi
    status |= playerInfo->punteggio << 3;

    // Memorizziamo i 3 bit del secondo valore negli 3 bit meno significativi
    status |= statusFineManche & 0b111;

    return status;
}