#include "frogger_lib.h"

/**
 * @brief ESEGUE LE PROCEDURE DI MOVIMENTO SULLA STRUTTURA DATI DEL COCCODRILLO
 *        PER SPOSTARLO IN FUNZIONE DEL VALORE DEL PARAMETRO "DIREZIONE"
 * 
 * @param coccodrillo PUNTATORE ALLA STRUTTURA DATI CONTENENTE LE COORDINATE DEL COCCODRILLO
 */
void muoviCoccodrillo(struct posizione *coccodrillo)
{
  if (coccodrillo->direzione == VERSO_DESTRA) //SPOSTAMENTO A DESTRA
    muoviDestra(coccodrillo);                 
  else
    muoviSinistra(coccodrillo);               //SPOSTAMENTO A SINISTRA
}



/**
 * @brief ESEGUE LE PROCEDURE DI MOVIMENTO SULLA STRUTTURA DATI DELLA RANA PER SPOSTARLA
 *        IN FUNZIONE DEL VALORE DEL TASTO PREMUTO DALL'UTENTE
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI CONTENENTE LE COORDINATE DELLA RANA
 * @param tastoPremuto     VARIABILE CHE CONTIENE IL VALORE INTERO DEL TASTO PREMUTO DALL'UTENTE
 */
void muoviRana(struct posizione *posizioneOggetto, int tastoPremuto)
{
  //SWITCH CASE SUL VALORE DEL TASTO PREMUTO E SUCCESSIVA MODIFICA DELLE COORDINATE DELL'OGGETTO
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



/**
 * @brief DECREMENTA LE COORDINATE Y DI UN OGGETTO PER SPOSTARLO VERSO L'ALTO
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DELL'OGGETTO DA SPOSTARE
 */
void muoviSopra(struct posizione *posizioneOggetto)
{

  //GESTISCE MOVIMENTO PROIETTILE DI RANA
  if (posizioneOggetto->idOggetto == ID_PROIETTILE_RANA) {
    if (posizioneOggetto->y == 5)
      posizioneOggetto->y = HIDE;                             //NASCONDE L'OGGETTO 
    else if (posizioneOggetto->y > 5)
      posizioneOggetto->y -= PASSO_PROIETTILE_Y;              //SPOSTA IL PROIETTILE VERSO L'ALTO
  } 
  //GESTISCE MOVIMENTO RANA
  else{
    
    //GESTISCE I BORDI DELLE TANE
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

    //VERIFICA E GESTISCE GLI OVERFLOW DEL BORDO SUPERIORE DELLA FINESTRA ED IL MOVIMENTO DELLA RANA
    if (posizioneOggetto->y - ALTEZZA_OGGETTO - PASSOY < 0 || (posizioneOggetto->y > 0 && posizioneOggetto->y - 1 != 0)) {
      posizioneOggetto->y = (posizioneOggetto->y - PASSOY < 0) ? 2 : posizioneOggetto->y - PASSOY;
    }
  }
}



/**
 * @brief INCREMENTA LE COORDINATE Y DI UN OGGETTO PER SPOSTARLO VERSO IL BASSO
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DELL'OGGETTO DA SPOSTARE
 */
void muoviSotto(struct posizione *posizioneOggetto)
{
  //SE L'OGGETTO E' UN PROIETTILE DI PIANTA
  if (posizioneOggetto->idOggetto >= ID_PROIETTILE_PIANTA_1 && posizioneOggetto->idOggetto <= ID_PROIETTILE_PIANTA_3) {
    if (posizioneOggetto->y == Y_PLAYGROUND)                    //CONTROLLA E GESTISCE OVERFLOW DEL BORDO INFERIORE
      posizioneOggetto->y = HIDE;                               //NASCONDE L'OGGETTO
    else if (posizioneOggetto->y < Y_PLAYGROUND)
      posizioneOggetto->y += PASSO_PROIETTILE_Y;                //OPPURE SPOSTA L'OGGETTO VERSO IL BASSO
  } 
  //SE L'OGGETTO E' LA RANA
  else {
    if (posizioneOggetto->y + ALTEZZA_OGGETTO > MAXY)           //CONTROLLA E GESTISCE OVERFLOW DEL BORDO INFERIORE
      posizioneOggetto->y = Y_PLAYGROUND - ALTEZZA_OGGETTO;     //RIPORTA L'OGGETTO ALL'INTERNO DELLA FINESTRA
    else if (posizioneOggetto->y < Y_PLAYGROUND - ALTEZZA_OGGETTO)
      posizioneOggetto->y += PASSOY;                            //ALTRIMENTI SPOSTA L'OGGETTO VERSO IL BASSO
  }
}



/**
 * @brief INCREMENTA LE COORDINATE X DI UN OGGETTO PER SPOSTARLO A DESTRA
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DELL'OGGETTO DA SPOSTARE
 */
void muoviDestra(struct posizione *posizioneOggetto)
{
  //IN CASO DI OVERFLOW, RICOLLOCA LA RANA ALL'INTERNO DELLA FINESTRA
  if (posizioneOggetto->x + LUNGHEZZA_RANA + PASSOX > X_PLAYGROUND-PASSOX){
    posizioneOggetto->x = X_PLAYGROUND - LUNGHEZZA_RANA;
  }
  else {
    if (posizioneOggetto->idOggetto == ID_RANA)   //SE E' LA RANA
      posizioneOggetto->x += PASSOX;              //SPOSTA OGGETTO VERSO DESTRA
    else if (posizioneOggetto->x < X_PLAYGROUND)  //ALTRIMENTI, SE NON E' LA RANA E NON HA RAGGIUNTO IL BORDO DESTRO
      posizioneOggetto->x += PASSOX;              //SPOSTA OGGETTO VERSO DESTRA
  }
}



/**
 * @brief DECREMENTA LE COORDINATE X DI UN OGGETTO PER SPOSTARLO A SINISTRA
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DELL'OGGETTO DA SPOSTARE
 */
void muoviSinistra(struct posizione *posizioneOggetto) {
    //CONTROLLA SE L'OGGETTO E' LA RANA E SE LA SUA POSIZIONE CONSENTE LO SPOSTAMENTO VERSO SINISTRA
    if ((posizioneOggetto->idOggetto == ID_RANA && posizioneOggetto->x > 1 && posizioneOggetto->x - PASSOX != 2) || 
      //OPPURE, SE L'OGGETTO NON E' LA RANA, CONTROLLA SE LA SUA POSIZIONE CONSENTE LO SPOSTAMENTO VERSO SINISTRA
      (posizioneOggetto->idOggetto != ID_RANA && posizioneOggetto->x > BORDO_SINISTRO)) 
    {
      // SPOSTA L'OGGETTO VERSO SINISTRA DI UN PASSO
      posizioneOggetto->x -= PASSOX;
    }
}