#include "frogger_lib.h"


/**
 * @brief 
 * 
 * @param coccodrillo 
 */
void muoviCoccodrillo(struct posizione *coccodrillo)
{
  if (coccodrillo->direzione == 1)
    muoviDestra(coccodrillo);
  else
    muoviSinistra(coccodrillo);
}


/**
 * @brief 
 * 
 * @param posizioneOggetto 
 * @param tastoPremuto 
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


/**
 * @brief 
 * 
 * @param posizioneOggetto 
 */
void muoviSopra(struct posizione *posizioneOggetto)
{

  // Gestisce proiettile di rana
  if (posizioneOggetto->idOggetto == ID_PROIETTILE_RANA) {
    if (posizioneOggetto->y == 5)
      posizioneOggetto->y = -1; // flag che disattiva il proiettile 
    else if (posizioneOggetto->y > 5)
      posizioneOggetto->y -= 1; // Sposta l'oggetto verso l'alto
  } 
  // Gestisce rana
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

    // Verifica e gestisce gli overflow del bordo SUPERIORE della finestra ed il movimento della rana
    if (posizioneOggetto->y - ALTEZZA_OGGETTO - PASSOY < 0 || (posizioneOggetto->y > 0 && posizioneOggetto->y - 1 != 0)) {
      posizioneOggetto->y = (posizioneOggetto->y - PASSOY < 0) ? 2 : posizioneOggetto->y - PASSOY;
    }
  }

}

/**
 * @brief 
 * 
 * @param posizioneOggetto 
 */
void muoviSotto(struct posizione *posizioneOggetto)
{
  // Se l'oggetto è un proiettile di pianta
  if (posizioneOggetto->idOggetto >= ID_PROIETTILE_PIANTA_1 && posizioneOggetto->idOggetto <= ID_PROIETTILE_PIANTA_3) {
    // Controlla e gestisce overflow del bordo INFERIORE
    if (posizioneOggetto->y > Y_PLAYGROUND)
      posizioneOggetto->y = -1; // Riporta l'oggetto all'interno della finestra
    else if (posizioneOggetto->y < Y_PLAYGROUND)
      posizioneOggetto->y += 1; // Sposta l'oggetto verso l'alto
  } 
  else { // Altrimenti (rana)
    // Controlla e gestisce overflow del bordo INFERIORE
    if (posizioneOggetto->y + ALTEZZA_OGGETTO > MAXY)
      posizioneOggetto->y = Y_PLAYGROUND - ALTEZZA_OGGETTO; // Riporta l'oggetto all'interno della finestra
    else if (posizioneOggetto->y < Y_PLAYGROUND - ALTEZZA_OGGETTO)
      posizioneOggetto->y += PASSOY; // Sposta l'oggetto verso il basso
  }
}


/**
 * @brief 
 * 
 * @param posizioneOggetto 
 */
void muoviDestra(struct posizione *posizioneOggetto)
{
  // in caso di overflow, ricolloca la rana all'interno della finestra
  if (posizioneOggetto->x + LUNGHEZZA_RANA + PASSOX > X_PLAYGROUND-PASSOX){
    posizioneOggetto->x = X_PLAYGROUND - LUNGHEZZA_RANA;
  }
  else {
    if (posizioneOggetto->idOggetto == ID_RANA) // Se è la rana
      posizioneOggetto->x += PASSOX; // Sposta verso destra
    else if (posizioneOggetto->x < X_PLAYGROUND) // Altrimenti, se non è la rana e non ha raggiunto il bordo DESTRO
      posizioneOggetto->x += PASSOX; // Sposta verso destra
  }
}


/**
 * @brief 
 * 
 * @param posizioneOggetto 
 */
void muoviSinistra(struct posizione *posizioneOggetto) {
    // Controlla se l'oggetto è la rana e se la sua posizione consente lo spostamento verso sinistra
    if ((posizioneOggetto->idOggetto == ID_RANA && posizioneOggetto->x > 1 && posizioneOggetto->x - PASSOX != 2) || 
        // Oppure, se l'oggetto non è la rana, controlla se la sua posizione consente lo spostamento verso sinistra
        (posizioneOggetto->idOggetto != ID_RANA && posizioneOggetto->x > START_X_FLUSSI)) {
        // Sposta l'oggetto verso sinistra di un passo
        posizioneOggetto->x -= PASSOX;
    }
}