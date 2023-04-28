 #include "frogger_lib.h"
 

/**
 * @brief PROCEDURA CHE AGGIORNA IL VETTORE "posizioni_entita" CON LE NUOVE POSIZIONI COMUNICATE
 *        DAI PROCESSI ALLA PIPE, CON LA STRUTTURA "valore_letto"
 * 
 * @param valore_letto DATI APPENA LETTI DALLA PIPE
 * @param posizioni_entita VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA"
 */
void aggiornaPosizioni(struct posizione valore_letto, struct posizione posizioni_entita[NUMERO_ENTITA]){

  if(strcmp(valore_letto.idOggetto, "ranaFerma")==0){           /*ENTITA RANA*/
    posizioni_entita[0].idOggetto="ranaFerma";
    posizioni_entita[0].x=valore_letto.x;
    posizioni_entita[0].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "automobileDx")==0){   /*ENTITA AUTOMOBILE*/
    posizioni_entita[1].idOggetto="automobileDx";   
    posizioni_entita[1].x=valore_letto.x;
    posizioni_entita[1].y=valore_letto.y;
  }
  else if(strcmp(valore_letto.idOggetto, "secondoAlbero")==0){   /*ENTITA ALBERO*/
    posizioni_entita[1].idOggetto="secondoAlbero";   
    posizioni_entita[1].x=valore_letto.x;
    posizioni_entita[1].y=valore_letto.y;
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


/*FUNZIONE CHE RESTITUISCE UN VALORE BOOLEANO PARI A:
* TRUE = I DUE OGGETTI SI TROVANO NELLO STESSO PUNTO DELLO SCHERMO;
* FALSE = I DUE OGGETTI SI TROVANO IN POSIZIONI DIFFERENTI;*/
bool isSovrapposto(struct posizione *posizionePrimoOggetto, struct posizione *posizioneSecondoOggetto){

  if (posizionePrimoOggetto->x == posizioneSecondoOggetto->x && posizionePrimoOggetto->y == posizioneSecondoOggetto->y){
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

