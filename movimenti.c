#include "frogger_lib.h"



/**
 * @brief 
 * 
 * @param posizioni_entita 
 * @param ranaInfo 
 */
void movimentoRana(struct posizione posizioni_entita[NUMERO_ENTITA], struct ranaInfo *ranaInfo, WINDOW* finestra){
  
  debug(finestra, *ranaInfo);//errore sicuramente in differenza trasp
  if(ranaInfo->trasportata && trasportoAlbero(posizioni_entita, ranaInfo->temp_x_alberi)==false ){

    if((posizioni_entita[0].x==ranaInfo->temp_x+PASSOX) || (posizioni_entita[0].x==POS_MAX_DESTRA && ranaInfo->differenza_trasporto!=0))
      ranaInfo->passo_destra=true;
        
    else if((posizioni_entita[0].x==ranaInfo->temp_x-PASSOX) || (posizioni_entita[0].x==POS_MAX_SINISTRA && ranaInfo->differenza_trasporto!=0))
      ranaInfo->passo_sinistra=true;
    
    ranaInfo->temp_x=posizioni_entita[0].x;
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
  if (isSopraCoccodrillo(posizioni_entita[4], posizioni_entita[0]))
  {
    if ((posizioni_entita[4].x == temp_x_alberi[1]-PASSOX) && (posizioni_entita[0].x == temp_x_alberi[0]))
      muoviSinistra(&posizioni_entita[0]);
    else if ((posizioni_entita[4].x == temp_x_alberi[1]+PASSOX) && (posizioni_entita[0].x == temp_x_alberi[0])){
      muoviDestra(&posizioni_entita[0]);
    } 

    return true;
  }
  else if (isSopraCoccodrillo(posizioni_entita[5], posizioni_entita[0]))
  {
    if ((posizioni_entita[5].x == temp_x_alberi[2]-PASSOX) && (posizioni_entita[0].x == temp_x_alberi[0]))
      muoviSinistra(&posizioni_entita[0]);
    else if ((posizioni_entita[5].x == temp_x_alberi[2]+PASSOX) &&  (posizioni_entita[0].x == temp_x_alberi[0])){
      muoviDestra(&posizioni_entita[0]);
    } 

    return true;
  }
  else if (isSopraCoccodrillo(posizioni_entita[6], posizioni_entita[0]))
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
 * @brief AGGIORNA LE COORDINATE DEI COCCODRILLI IN FUNZIONE DELLA DIREZIONE
 *
 * @param coccodrillo STRUTTURA DATI CONTENENTE LE COORDINATE DEL coccodrillo
 * @param direzione INTERO CHE DEFINISCE LA DIREZIONE (DESTRA=1, SINISTRA=1)
 */
void muoviCoccodrillo(struct posizione *coccodrillo)
{
  /*MOVIMENTO A DESTRA*/
  if (coccodrillo->direzione == 1)
    muoviDestra(coccodrillo); /*MOVIMENTO DEL COCCODRILLO A DESTRA*/

  /*MOVIMENTO A SINISTRA*/
  else
    muoviSinistra(coccodrillo);
}

/**
 * @brief  FUNZIONE CHE AD OGNI SUA ESECUZIONE MODIFICA I PARAMETRI DI UNA STRUTTURA DATI DI TIPO POSIZIONE
 *  SULLA BASE DI UN TASTO PREMUTO DALL'UTENTE PER RAPPRESENTARE UN SINGOLO SPOSTAMENTO NELLO SCHERMO ALLA VOLTA.
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 */
void spostaOggetto(struct posizione *posizioneOggetto, int tastoPremuto)
{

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
 */
void muoviSopra(struct posizione *posizioneOggetto)
{

  if (strcmp(posizioneOggetto->idOggetto, "proiettile-rana") == 0){
    // verifica se l'oggetto si trova al di fuori del bordo SUPERIORE della finestra
    if (posizioneOggetto->y == 5)
      posizioneOggetto->y = -1; // in caso di overflow, ricolloca l'oggetto all'interno della finestra

    // previene eventuali overflow del bordo SUPERIORE
    else if (posizioneOggetto->y > 5 && posizioneOggetto->y - 1 != 4)
      posizioneOggetto->y -= 1; // sposta l'oggetto verso l'alto (decrementa coordinata y)
  }
  else{
    // gestisce i bordi delle tane
    if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 1 && posizioneOggetto->x <= 10) || (posizioneOggetto->x + 3 >= 1 && posizioneOggetto->x + 3 <= 10)))
      posizioneOggetto->y += PASSOY;
    if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 21 && posizioneOggetto->x <= 35) || (posizioneOggetto->x + 3 >= 21 && posizioneOggetto->x + 3 <= 35)))
      posizioneOggetto->y += PASSOY;
    if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 46 && posizioneOggetto->x <= 60) || (posizioneOggetto->x + 3 >= 46 && posizioneOggetto->x + 3 <= 60)))
      posizioneOggetto->y += PASSOY;
    if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 71 && posizioneOggetto->x <= 85) || (posizioneOggetto->x + 3 >= 71 && posizioneOggetto->x + 3 <= 85)))
      posizioneOggetto->y += PASSOY;
    if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 96 && posizioneOggetto->x <= 110) || (posizioneOggetto->x + 3 >= 96 && posizioneOggetto->x + 3 <= 110)))
      posizioneOggetto->y += PASSOY;
    if (posizioneOggetto->y - PASSOY < 5 && ((posizioneOggetto->x >= 121 && posizioneOggetto->x <= 130) || (posizioneOggetto->x + 3 >= 121 && posizioneOggetto->x + 3 <= 130)))
      posizioneOggetto->y += PASSOY;

    // verifica se l'oggetto si trova al di fuori del bordo SUPERIORE della finestra
    if (posizioneOggetto->y - ALTEZZA_OGGETTO - PASSOY < 0)
      posizioneOggetto->y = 2; // in caso di overflow, ricolloca l'oggetto all'interno della finestra

    // previene eventuali overflow del bordo SUPERIORE
    else if (posizioneOggetto->y > 0 && posizioneOggetto->y - 1 != 0)
      posizioneOggetto->y -= PASSOY; // sposta l'oggetto verso l'alto (decrementa coordinata y)
  }
}

/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO IL BASSO DI UN OGGETTO
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 */
void muoviSotto(struct posizione *posizioneOggetto)
{

  if (strcmp(posizioneOggetto->idOggetto, "proiettile-pianta-1") == 0 || strcmp(posizioneOggetto->idOggetto, "proiettile-pianta-2") == 0 || strcmp(posizioneOggetto->idOggetto, "proiettile-pianta-3") == 0){
    // verifica se l'oggetto si trova al di fuori del bordo SUPERIORE della finestra
    if (posizioneOggetto->y == Y_PLAYGROUND)
      posizioneOggetto->y = -1; // in caso di overflow, ricolloca l'oggetto all'interno della finestra

    // previene eventuali overflow del bordo SUPERIORE
    else if (posizioneOggetto->y < Y_PLAYGROUND+1 && posizioneOggetto->y + 1 != Y_PLAYGROUND+1)
      posizioneOggetto->y += 1; // sposta l'oggetto verso l'alto (decrementa coordinata y)
  }
  else{
    // verifica se l'oggetto si trova al di fuori del bordo INFERIORE della finestra
    if (posizioneOggetto->y + ALTEZZA_OGGETTO + PASSOY > Y_PLAYGROUND)
      posizioneOggetto->y = Y_PLAYGROUND - ALTEZZA_OGGETTO; // in caso di overflow, ricolloca l'oggetto all'interno della finestra

    // previene eventuali overflow del bordo INFERIORE
    else if (posizioneOggetto->y < MAXY - 3 && posizioneOggetto->y + 1 != MAXY - 3)
      posizioneOggetto->y += PASSOY; // sposta l'oggetto verso il basso (incrementa coordinata y)
  }
}

/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO DESTRA DI UN OGGETTO
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 */
void muoviDestra(struct posizione *posizioneOggetto)
{
  // verifica se l'oggetto si trova al di fuori del bordo DESTRO della finestra PER LA RANA
  if (strcmp(posizioneOggetto->idOggetto, "ranaFerma")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoDx")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoSx")==0){
    if (posizioneOggetto->x + LUNGHEZZA_RANA + PASSOX > X_PLAYGROUND-PASSOX)
      posizioneOggetto->x = X_PLAYGROUND - LUNGHEZZA_RANA; // in caso di overflow, ricolloca l'oggetto all'interno della finestra
  }

  // previene eventuali overflow del bordo DESTRO PER LA RANA
  if (strcmp(posizioneOggetto->idOggetto, "ranaFerma")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoDx")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoSx")==0){
    if (posizioneOggetto->x < X_PLAYGROUND - PASSOX && posizioneOggetto->x + PASSOX != X_PLAYGROUND - PASSOX)
      posizioneOggetto->x += PASSOX; // sposta l'oggetto verso destra (incrementa coordinata x)
  }
  // previene eventuali overflow del bordo DESTRO PER GLI ALTRI OGGETTI
  else if (posizioneOggetto->x < X_PLAYGROUND)
    posizioneOggetto->x += 5; // sposta l'oggetto verso destra (incrementa coordinata x)
}

/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO SINISTRA DI UN OGGETTO
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 */
void muoviSinistra(struct posizione *posizioneOggetto)
{
  // previene eventuali overflow del bordo SINISTRO PER LA RANA
  if (strcmp(posizioneOggetto->idOggetto, "ranaFerma")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoDx")==0 || strcmp(posizioneOggetto->idOggetto, "ranaSaltoSx")==0){
    if (posizioneOggetto->x > 1 && posizioneOggetto->x - PASSOX != 2)
      posizioneOggetto->x -= PASSOX; // sposta l'oggetto verso sinistra (decrementa coordinata x)
  }

  // previene eventuali overflow del bordo SINISTRO PER GLI ALTRI OGGETTI
  else if (posizioneOggetto->x > START_X_FLUSSI)
    posizioneOggetto->x -= 5; // sposta l'oggetto verso sinistra (decrementa coordinata x)
}