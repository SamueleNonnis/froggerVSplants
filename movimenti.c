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
 * @brief RILEVA INGRESSO DELLA RANA SULL'ALBERO E AGGIORNA LA POSIZIONE DELLA RANA IN FUNZIONE DELLO SPOSTAMENTO DELL'ALBERO
 *
 * @param posizioni_entita STRUTTURA DATI CONTENENTE LE COORDINATE DELLE VARIE ENTITA
 * @param temp_x_alberi MATRICE CONTENENTE LE COORDINATE ORIZZONTALI TEMPORANEE DEGLI ALBERI
 * @return TRUE SE LA RANA VIENE TRASPORTATA
 * @return FALSE SE LA RANA NON VIENE TRASPORTATA
 */
bool trasportoAlbero(struct posizione posizioni_entita[NUMERO_ENTITA], int temp_x_alberi[4])
{
  if (isSopraAlbero(posizioni_entita[4], posizioni_entita[0]))
  {
    if ((posizioni_entita[4].x == temp_x_alberi[1]-PASSOX) && (posizioni_entita[0].x == temp_x_alberi[0]))
      muoviSinistra(&posizioni_entita[0]);
    else if ((posizioni_entita[4].x == temp_x_alberi[1]+PASSOX) && (posizioni_entita[0].x == temp_x_alberi[0])){
      muoviDestra(&posizioni_entita[0]);
    } 

    return true;
  }
  else if (isSopraAlbero(posizioni_entita[5], posizioni_entita[0]))
  {
    if ((posizioni_entita[5].x == temp_x_alberi[2]-PASSOX) && (posizioni_entita[0].x == temp_x_alberi[0]))
      muoviSinistra(&posizioni_entita[0]);
    else if ((posizioni_entita[5].x == temp_x_alberi[2]+PASSOX) &&  (posizioni_entita[0].x == temp_x_alberi[0])){
      muoviDestra(&posizioni_entita[0]);
    } 

    return true;
  }
  else if (isSopraAlbero(posizioni_entita[6], posizioni_entita[0]))
  {
    if ((posizioni_entita[6].x == temp_x_alberi[3]-PASSOX) &&  (posizioni_entita[0].x == temp_x_alberi[0]))
      muoviSinistra(&posizioni_entita[0]);
    else if ((posizioni_entita[6].x == temp_x_alberi[3]+PASSOX) &&  (posizioni_entita[0].x == temp_x_alberi[0])){
      muoviDestra(&posizioni_entita[0]);
    } 

    return true;
  }
  else
    return false;
}

/**
 * @brief AGGIORNA LE COORDINATE DEI VEICOLI IN FUNZIONE DEL SENSO DI MARCIA
 *
 * @param veicolo STRUTTURA DATI CONTENENTE LE COORDINATE DEL VEICOLO
 * @param sensoMarcia INTERO CHE DEFINISCE IL SENSO DI MARCIA (DESTRA=1, SINISTRA=1)
 */
void veicoliCorsia(struct posizione *veicolo, int sensoMarcia)
{
  /*NEL CASO IL VEICOLO SIA UN AUTO*/
  if (strcmp(veicolo->idOggetto, "automobileDx") == 0 || strcmp(veicolo->idOggetto, "automobileSx") == 0)
  {
    /*MARCIA A DESTRA*/
    if (sensoMarcia == 1)
    {
      /*MOVIMENTO DEL VEICOLO A DESTRA*/
      muoviDestra(veicolo);
      /*RIPRISTINO POSIZIONE VEICOLO SE BORDO RAGGIUNTO*/
      if (veicolo->x + LUNGHEZZA_AUTO - PASSOX > X_PLAYGROUND)
      {
        veicolo->x = START_X_CORSIE;
        /*VIENE POSTO L'ID DEL CAMION*/
        strcpy(veicolo->idOggetto, "camionDx");
      }
    }
    /*IDENTICO PROCEDIMENTO MA NEL CASO DI MARCIA A SINISTRA*/
    else if (sensoMarcia == 2)
    {
      muoviSinistra(veicolo);
      if (veicolo->x <= START_X_CORSIE)
      {
        veicolo->x = X_PLAYGROUND - LUNGHEZZA_CAMION + PASSOX;
        strcpy(veicolo->idOggetto, "camionSx");
      }
    }
  }
  /*IDENTICO PROCEDIMENTO MA NEL CASO DEL VEICOLO CAMION. A BORDO RAGGIUNTO VIENE POSTO L'ID DELL'AUTO*/
  else if (strcmp(veicolo->idOggetto, "camionDx") == 0 || strcmp(veicolo->idOggetto, "camionSx") == 0)
  {
    if (sensoMarcia == 1)
    {
      muoviDestra(veicolo);
      if (veicolo->x + LUNGHEZZA_CAMION - PASSOX > X_PLAYGROUND)
      {
        veicolo->x = START_X_CORSIE;
        strcpy(veicolo->idOggetto, "automobileDx");
      }
    }
    else if (sensoMarcia == 2)
    {
      muoviSinistra(veicolo);
      if (veicolo->x <= START_X_CORSIE)
      {
        veicolo->x = X_PLAYGROUND - LUNGHEZZA_AUTO + PASSOX;
        strcpy(veicolo->idOggetto, "automobileSx");
      }
    }
  }
}

/**
 * @brief AGGIORNA LE COORDINATE DEGLI ALBERI IN FUNZIONE DEL SENSO DI MARCIA E INVERTE QUEST'ULTIMO
 *        QUANDO L'ALBERO RIMBALZA
 *
 * @param albero STRUTTURA DATI CONTENENTE LE COORDINATE DELL'ALBERO
 * @param sensoMarcia VALORE INTERO DEL SENSO DI MARCIA ATTUALE
 * @return int VALORE INTERO DEL SENSO DI MARCIA (INVERTITO OPPURE NO)
 */
int alberiFlusso(struct posizione *albero, int sensoMarcia)
{
  /*NEL CASO L'ALBERO SIA QUELLO DI DIMENSIONE MINORE*/
  if ((strcmp(albero->idOggetto, "primoAlberoSx") == 0) || (strcmp(albero->idOggetto, "primoAlberoDx") == 0))
  {
    /*MARCIA A DESTRA*/
    if (sensoMarcia == 1)
    {
      /*MOVIMENTO DELL'ALBERO A DESTRA*/
      muoviDestra(albero);
      /*INVERSIONE DEL SENSO DI MARCIA SE BORDO RAGGIUNTO*/
      if (albero->x + LUNGHEZZA_ALBERO_C > X_PLAYGROUND-PASSOX)
      {
        strcpy(albero->idOggetto, "primoAlberoSx");
        /*RESTITUISCE IL SENSO DI MARCIA INVERTITO*/
        return 2;
      }
      /*RESTITUISCE IL SENSO DI MARCIA ATTUALE*/
      else
        return 1;
    }
    /*IDENTICO PROCEDIMENTO MA NEL CASO DI MARCIA A SINISTRA*/
    else if (sensoMarcia == 2)
    {
      muoviSinistra(albero);
      if (albero->x <= START_X_FLUSSI + PASSOX)
      {
        strcpy(albero->idOggetto, "primoAlberoDx");
        return 1;
      }
      else
        return 2;
    }
  }
  /*IDENTICO PROCEDIMENTO MA NEL CASO DELL'ALBERO CON DIMENSIONE MAGGIORE*/
  else if ((strcmp(albero->idOggetto, "secondoAlberoSx") == 0) || (strcmp(albero->idOggetto, "secondoAlberoDx") == 0))
  {
    if (sensoMarcia == 1)
    {
      muoviDestra(albero);
      if (albero->x + LUNGHEZZA_ALBERO_L > X_PLAYGROUND-PASSOX)
      {
        strcpy(albero->idOggetto, "secondoAlberoSx");
        return 2;
      }
      else
        return 1;
    }

    else if (sensoMarcia == 2)
    {
      muoviSinistra(albero);
      if (albero->x <= START_X_FLUSSI + PASSOX)
      {
        strcpy(albero->idOggetto, "secondoAlberoDx");
        return 1;
      }
      else
        return 2;
    }
  }
}

/**
 * @brief  FUNZIONE CHE AD OGNI SUA ESECUZIONE MODIFICA I PARAMETRI DI UNA STRUTTURA DATI DI TIPO POSIZIONE
 *  SULLA BASE DI UN TASTO PREMUTO DALL'UTENTE PER RAPPRESENTARE UN SINGOLO SPOSTAMENTO NELLO SCHERMO ALLA VOLTA.
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 */
void spostaOggetto(struct posizione *posizioneOggetto)
{

  int tastoPremuto = getch(); /* tasto scelto dall'utente*/

  switch (tastoPremuto)
  {

  case SU: /* movimento verso l'alto    - richiama funzione dedicata*/
    muoviSopra(posizioneOggetto);
    break;

  case GIU: /* movimento verso il basso  - richiama funzione dedicata*/
    muoviSotto(posizioneOggetto);
    break;

  case SINISTRA: /* movimento verso sinistra  - richiama funzione dedicata*/
    muoviSinistra(posizioneOggetto);
    break;

  case DESTRA: /* movimento verso destra    - richiama funzione dedicata*/
    muoviDestra(posizioneOggetto);
    break;
  }
}

/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO L'ALTO DI UN OGGETTO
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 * @param maxx NUMERO DI COLONNE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 * @param maxy NUMERO DI RIGHE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 */
void muoviSopra(struct posizione *posizioneOggetto)
{

  // gestisce i bordi delle tane
  if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 1 && posizioneOggetto->x <= 4) || (posizioneOggetto->x + 3 >= 1 && posizioneOggetto->x + 3 <= 4)))
    posizioneOggetto->y += PASSOY;
  if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 10 && posizioneOggetto->x <= 14) || (posizioneOggetto->x + 3 >= 10 && posizioneOggetto->x + 3 <= 14)))
    posizioneOggetto->y += PASSOY;
  if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 20 && posizioneOggetto->x <= 24) || (posizioneOggetto->x + 3 >= 20 && posizioneOggetto->x + 3 <= 24)))
    posizioneOggetto->y += PASSOY;
  if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 30 && posizioneOggetto->x <= 34) || (posizioneOggetto->x + 3 >= 30 && posizioneOggetto->x + 3 <= 34)))
    posizioneOggetto->y += PASSOY;
  if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 40 && posizioneOggetto->x <= 44) || (posizioneOggetto->x + 3 >= 40 && posizioneOggetto->x + 3 <= 44)))
    posizioneOggetto->y += PASSOY;
  if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 50 && posizioneOggetto->x <= 52) || (posizioneOggetto->x + 3 >= 50 && posizioneOggetto->x + 3 <= 52)))
    posizioneOggetto->y += PASSOY;

  // verifica se l'oggetto si trova al di fuori del bordo SUPERIORE della finestra
  if (posizioneOggetto->y - ALTEZZA_OGGETTO - PASSOY < 0)
    posizioneOggetto->y = 2; // in caso di overflow, ricolloca l'oggetto all'interno della finestra

  // previene eventuali overflow del bordo SUPERIORE
  else if (posizioneOggetto->y > 0 && posizioneOggetto->y - 1 != 0)
    posizioneOggetto->y -= PASSOY; // sposta l'oggetto verso l'alto (decrementa coordinata y)
}

/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO IL BASSO DI UN OGGETTO
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 * @param maxx NUMERO DI COLONNE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 * @param maxy NUMERO DI RIGHE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 */
void muoviSotto(struct posizione *posizioneOggetto)
{

  // verifica se l'oggetto si trova al di fuori del bordo INFERIORE della finestra
  if (posizioneOggetto->y + ALTEZZA_OGGETTO + PASSOY > Y_PLAYGROUND)
    posizioneOggetto->y = Y_PLAYGROUND - ALTEZZA_OGGETTO + 1; // in caso di overflow, ricolloca l'oggetto all'interno della finestra

  // previene eventuali overflow del bordo INFERIORE
  else if (posizioneOggetto->y < MAXY - 3 && posizioneOggetto->y + 1 != MAXY - 3)
    posizioneOggetto->y += PASSOY; // sposta l'oggetto verso il basso (incrementa coordinata y)
}

/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO DESTRA DI UN OGGETTO
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 * @param maxx NUMERO DI COLONNE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 * @param maxy NUMERO DI RIGHE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 */
void muoviDestra(struct posizione *posizioneOggetto)
{

  // gestisce i bordi delle tane
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 5 && posizioneOggetto->x + PASSOX >= 7) || (posizioneOggetto->x ==6 && posizioneOggetto->x + PASSOX >= 8)))
    posizioneOggetto->x -= PASSOX;
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 15 && posizioneOggetto->x + PASSOX >= 17) || (posizioneOggetto->x ==16 && posizioneOggetto->x + PASSOX >= 18)))
    posizioneOggetto->x -= PASSOX;
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 25 && posizioneOggetto->x + PASSOX >= 27) || (posizioneOggetto->x ==26 && posizioneOggetto->x + PASSOX >= 28)))
    posizioneOggetto->x -= PASSOX;
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 35 && posizioneOggetto->x + PASSOX >= 37) || (posizioneOggetto->x ==36 && posizioneOggetto->x + PASSOX >= 38)))
    posizioneOggetto->x -= PASSOX;
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 45 && posizioneOggetto->x + PASSOX >= 47) || (posizioneOggetto->x ==46 && posizioneOggetto->x + PASSOX >= 48)))
    posizioneOggetto->x -= PASSOX;

  // verifica se l'oggetto si trova al di fuori del bordo DESTRO della finestra PER LA RANA
  if (strcmp(posizioneOggetto->idOggetto, "ranaFerma")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoDx")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoSx")==0){
    if (posizioneOggetto->x + LUNGHEZZA_RANA + PASSOX > X_PLAYGROUND-PASSOX)
      posizioneOggetto->x = X_PLAYGROUND - LUNGHEZZA_RANA; // in caso di overflow, ricolloca l'oggetto all'interno della finestra
  }
  // verifica se l'oggetto si trova al di fuori del bordo DESTRO della finestra PER GLI ALTRI OGGETTI
  else if (posizioneOggetto->x + LUNGHEZZA_RANA + PASSOX > X_PLAYGROUND)
    posizioneOggetto->x = X_PLAYGROUND - LUNGHEZZA_RANA; // in caso di overflow, ricolloca l'oggetto all'interno della finestra


  // previene eventuali overflow del bordo DESTRO PER LA RANA
  if (strcmp(posizioneOggetto->idOggetto, "ranaFerma")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoDx")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoSx")==0){
    if (posizioneOggetto->x < X_PLAYGROUND - PASSOX && posizioneOggetto->x + PASSOX != X_PLAYGROUND - PASSOX)
      posizioneOggetto->x += PASSOX; // sposta l'oggetto verso destra (incrementa coordinata x)
  }
  // previene eventuali overflow del bordo DESTRO PER GLI ALTRI OGGETTI
  else if (posizioneOggetto->x < MAXX - 1 && posizioneOggetto->x + 1 != MAXX - 1)
    posizioneOggetto->x += PASSOX; // sposta l'oggetto verso destra (incrementa coordinata x)
}

/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO SINISTRA DI UN OGGETTO
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 * @param maxx NUMERO DI COLONNE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 * @param maxy NUMERO DI RIGHE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 */
void muoviSinistra(struct posizione *posizioneOggetto)
{
  // gestisce i bordi delle tane
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 5 && posizioneOggetto->x - PASSOX < 4) || (posizioneOggetto->x == 6 && posizioneOggetto->x - PASSOX < 5)))
    posizioneOggetto->x += PASSOX;
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 15 && posizioneOggetto->x - PASSOX < 14) || (posizioneOggetto->x == 16 && posizioneOggetto->x - PASSOX < 15)))
    posizioneOggetto->x += PASSOX;
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 25 && posizioneOggetto->x - PASSOX < 24) || (posizioneOggetto->x == 26 && posizioneOggetto->x - PASSOX < 25)))
    posizioneOggetto->x += PASSOX;
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 35 && posizioneOggetto->x - PASSOX < 34) || (posizioneOggetto->x == 36 && posizioneOggetto->x - PASSOX < 35)))
    posizioneOggetto->x += PASSOX;
  if (posizioneOggetto->y == 2 && ((posizioneOggetto->x == 45 && posizioneOggetto->x - PASSOX < 44) || (posizioneOggetto->x == 46 && posizioneOggetto->x - PASSOX < 45)))
    posizioneOggetto->x += PASSOX;

  // verifica se l'oggetto si trova al di fuori del bordo SINISTRO della finestra
  if (posizioneOggetto->x < 2)
    posizioneOggetto->x = 2; // in caso di overflow, ricolloca l'oggetto all'interno della finestra

  // previene eventuali overflow del bordo SINISTRO PER LA RANA
  else if (strcmp(posizioneOggetto->idOggetto, "ranaFerma")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoDx")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoSx")==0){
    if (posizioneOggetto->idOggetto,(posizioneOggetto->x > 1 && posizioneOggetto->x - 2 != 0))
      posizioneOggetto->x -= PASSOX; // sposta l'oggetto verso sinistra (decrementa coordinata x)
  }

  // previene eventuali overflow del bordo SINISTRO PER GLI ALTRI OGGETTI
  else if (posizioneOggetto->x > 0 && posizioneOggetto->x - 1 != 0)
    posizioneOggetto->x -= PASSOX; // sposta l'oggetto verso sinistra (decrementa coordinata x)
}