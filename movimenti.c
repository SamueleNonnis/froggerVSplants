#include "frogger_lib.h"

/**
 * @brief AGGIORNA LE COORDINATE DEI COCCODRILLI IN FUNZIONE DELLA DIREZIONE
 *
 * @param coccodrillo STRUTTURA DATI CONTENENTE LE COORDINATE DEL coccodrillo
 * @param direzione INTERO CHE DEFINISCE LA DIREZIONE (DESTRA=1, SINISTRA=1)
 */
void muoviCoccodrillo(struct posizione *coccodrillo)
{
  if (coccodrillo->direzione == 1)
    muoviDestra(coccodrillo);
  else
    muoviSinistra(coccodrillo);
}

/**
 * @brief  FUNZIONE CHE AD OGNI SUA ESECUZIONE MODIFICA I PARAMETRI DI UNA STRUTTURA DATI DI TIPO POSIZIONE
 *  SULLA BASE DI UN TASTO PREMUTO DALL'UTENTE PER RAPPRESENTARE UN SINGOLO SPOSTAMENTO NELLO SCHERMO ALLA VOLTA.
 *
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 */
void muoviRana(struct posizione *posizioneOggetto, int tastoPremuto)
{
  switch (tastoPremuto)
  {
    case SU: 
      muoviSopra(posizioneOggetto);
      break;

    case GIU: 
      muoviSotto(posizioneOggetto);
      break;

    case SINISTRA: 
      muoviSinistra(posizioneOggetto);
      break;

    case DESTRA:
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

  if (posizioneOggetto->idOggetto==-21){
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

  if (posizioneOggetto->idOggetto>=21 && posizioneOggetto->idOggetto<=23){
    // verifica se l'oggetto si trova al di fuori del bordo SUPERIORE della finestra
    if (posizioneOggetto->y> Y_PLAYGROUND-PASSOY)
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
  if (posizioneOggetto->idOggetto==-1){
    if (posizioneOggetto->x + LUNGHEZZA_RANA + PASSOX > X_PLAYGROUND-PASSOX)
      posizioneOggetto->x = X_PLAYGROUND - LUNGHEZZA_RANA; // in caso di overflow, ricolloca l'oggetto all'interno della finestra
  }

  // previene eventuali overflow del bordo DESTRO PER LA RANA
  if (posizioneOggetto->idOggetto==-1){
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
  if (posizioneOggetto->idOggetto==-1){
    if (posizioneOggetto->x > 1 && posizioneOggetto->x - PASSOX != 2)
      posizioneOggetto->x -= PASSOX; // sposta l'oggetto verso sinistra (decrementa coordinata x)
  }

  // previene eventuali overflow del bordo SINISTRO PER GLI ALTRI OGGETTI
  else if (posizioneOggetto->x > START_X_FLUSSI)
    posizioneOggetto->x -= 5; // sposta l'oggetto verso sinistra (decrementa coordinata x)
}