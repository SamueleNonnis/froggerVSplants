#include "frogger_lib.h"

bool trasportoAlbero(struct posizione posizioni_entita[NUMERO_ENTITA], int temp_x_alberi[3]){

  if(isSopraAlbero(posizioni_entita[4], posizioni_entita[0])){
    if(((strcmp(posizioni_entita[4].idOggetto, "primoAlberoSx") == 0) || (strcmp(posizioni_entita[4].idOggetto, "secondoAlberoSx") == 0)) && (posizioni_entita[4].x < temp_x_alberi[0])){
        muoviSinistra(&posizioni_entita[0]);
    }
    else if(((strcmp(posizioni_entita[4].idOggetto, "primoAlberoDx") == 0) || (strcmp(posizioni_entita[4].idOggetto, "secondoAlberoDx") == 0)) && (posizioni_entita[4].x > temp_x_alberi[0]) ) {
        muoviDestra(&posizioni_entita[0]);
    }

    return true;
  }
  else if(isSopraAlbero(posizioni_entita[5], posizioni_entita[0])){
    if((strcmp(posizioni_entita[5].idOggetto, "primoAlberoSx") == 0) || (strcmp(posizioni_entita[5].idOggetto, "secondoAlberoSx") == 0)){
      muoviSinistra(&posizioni_entita[0]);
    }
    else {
      muoviDestra(&posizioni_entita[0]);
    }

    return true;
  }
  else if(isSopraAlbero(posizioni_entita[6], posizioni_entita[0])){
    if((strcmp(posizioni_entita[6].idOggetto, "primoAlberoSx") == 0) || (strcmp(posizioni_entita[6].idOggetto, "secondoAlberoSx") == 0)){
      muoviSinistra(&posizioni_entita[0]);
    }
    else {
      muoviDestra(&posizioni_entita[0]);
    }

    return true;
  }
  else 
    return false;
}
  /*if(isSopraAlbero(posizioni_entita[4], posizioni_entita[0]) && (posizioni_entita[0].y==START_Y_PRIMOFLUSSO) && (posizioni_entita[4].x != temp_x_alberi[0])){
    if((strcmp(posizioni_entita[4].idOggetto, "primoAlberoSx") == 0) || (strcmp(posizioni_entita[4].idOggetto, "secondoAlberoSx") == 0) && (posizioni_entita[4].x < temp_x_alberi[0])){
        muoviSinistra(&posizioni_entita[0]);
    }
    else {
        muoviDestra(&posizioni_entita[0]);
    }    
    return true;
  }
  else if(isSopraAlbero(posizioni_entita[5], posizioni_entita[0]) && (posizioni_entita[0].y==START_Y_SECONDOFLUSSO) && (posizioni_entita[5].x != temp_x_alberi[1])){
    if((strcmp(posizioni_entita[5].idOggetto, "primoAlberoSx") == 0) || (strcmp(posizioni_entita[5].idOggetto, "secondoAlberoSx") == 0)){
      muoviSinistra(&posizioni_entita[0]);
    }
    else {
      muoviDestra(&posizioni_entita[0]);
    }
    return true;
  }
  else if(isSopraAlbero(posizioni_entita[6], posizioni_entita[0]) && (posizioni_entita[0].y==START_Y_TERZOFLUSSO) && (posizioni_entita[6].x != temp_x_alberi[2])){
    if((strcmp(posizioni_entita[6].idOggetto, "primoAlberoSx") == 0) || (strcmp(posizioni_entita[6].idOggetto, "secondoAlberoSx") == 0)){
      muoviSinistra(&posizioni_entita[0]);
    }
    else {
      muoviDestra(&posizioni_entita[0]);
    }
    return true;
  }
  else if(isSopraAlbero(posizioni_entita[4], posizioni_entita[0])==false && isSopraAlbero(posizioni_entita[5], posizioni_entita[0])==false && isSopraAlbero(posizioni_entita[6], posizioni_entita[0])==false)
    return false;
}*/


/**
 * @brief 
 * 
 * @param veicolo 
 * @param sensoMarcia 
 */
void veicoliCorsia(struct posizione *veicolo, int sensoMarcia){
  if(strcmp(veicolo->idOggetto, "automobileDx")==0 || strcmp(veicolo->idOggetto, "automobileSx")==0){
    if(sensoMarcia==1){
	    muoviDestra(veicolo);                              
      if(veicolo->x+LUNGHEZZA_AUTO-PASSOX > X_PLAYGROUND){
        veicolo->x=START_X_CORSIE;
          strcpy(veicolo->idOggetto,"camionDx");
      }
    }
        
    else if(sensoMarcia==2){
	    muoviSinistra(veicolo);                            
      if(veicolo->x<=START_X_CORSIE){
        veicolo->x=X_PLAYGROUND-LUNGHEZZA_CAMION+PASSOX;
        strcpy(veicolo->idOggetto,"camionSx");
      }
    }
  }
  else if(strcmp(veicolo->idOggetto, "camionDx")==0 || strcmp(veicolo->idOggetto, "camionSx")==0){
    if(sensoMarcia==1){
	    muoviDestra(veicolo);                              
      if(veicolo->x+LUNGHEZZA_CAMION-PASSOX > X_PLAYGROUND){
        veicolo->x=START_X_CORSIE;
        strcpy(veicolo->idOggetto,"automobileDx");
      }
    }
    else if(sensoMarcia==2){
	    muoviSinistra(veicolo);                            
      if(veicolo->x<=START_X_CORSIE){
        veicolo->x=X_PLAYGROUND-LUNGHEZZA_AUTO+PASSOX;
        strcpy(veicolo->idOggetto,"automobileSx");
      }
    }
  }
}


/**
 * @brief 
 * 
 * @param veicolo 
 * @param sensoMarcia 
 */
int alberiFlusso(struct posizione *albero, int sensoMarcia){
  if((strcmp(albero->idOggetto, "primoAlberoSx") == 0) || (strcmp(albero->idOggetto, "primoAlberoDx") == 0)){
    if(sensoMarcia==1){
	    muoviDestra(albero);                              
      if(albero->x+LUNGHEZZA_ALBERO_C > X_PLAYGROUND){
          strcpy(albero->idOggetto, "primoAlberoSx");
          return 2;
      }
      else return 1;
    }
        
    else if(sensoMarcia==2){
	    muoviSinistra(albero);                            
      if(albero->x<=START_X_FLUSSI){
        strcpy(albero->idOggetto, "primoAlberoDx");
        return 1;
      }
      else return 2;
    }
  }
  
  else if((strcmp(albero->idOggetto, "secondoAlberoSx") == 0) || (strcmp(albero->idOggetto, "secondoAlberoDx") == 0)){
    if(sensoMarcia==1){
	    muoviDestra(albero);                              
      if(albero->x+LUNGHEZZA_ALBERO_L > X_PLAYGROUND){
        strcpy(albero->idOggetto, "secondoAlberoSx");
        return 2;
      }
      else return 1;
    }
        
    else if(sensoMarcia==2){
	    muoviSinistra(albero);                            
      if(albero->x<=START_X_FLUSSI){
        strcpy(albero->idOggetto, "secondoAlberoDx");
        return 1;
      }
      else return 2;
      
    }
  }
}


/* FUNZIONE CHE AD OGNI SUA ESECUZIONE MODIFICA I PARAMETRI DI UNA STRUTTURA DATI DI TIPO POSIZIONE
*  SULLA BASE DI UN TASTO PREMUTO DALL'UTENTE PER RAPPRESENTARE UN SINGOLO SPOSTAMENTO NELLO SCHERMO ALLA VOLTA.
*
* -posizioneOggetto: PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO*/
void spostaOggetto(struct posizione *posizioneOggetto){
/*
  if(trasporto==true){
    posizioneOggetto->x=trasporto_rana_x;
    trasporto = false;
    napms(150);
  }
  else{*/

    int tastoPremuto=getch();                                     /* tasto scelto dall'utente*/          
        
    switch(tastoPremuto) {      
    
      case SU:                                                    /* movimento verso l'alto    - richiama funzione dedicata*/
        muoviSopra(posizioneOggetto);
        break;
    
      case GIU:                                                   /* movimento verso il basso  - richiama funzione dedicata*/
        muoviSotto(posizioneOggetto);
        break;

      case SINISTRA:                                              /* movimento verso sinistra  - richiama funzione dedicata*/
        muoviSinistra(posizioneOggetto);
        break;
        
      case DESTRA:                                                /* movimento verso destra    - richiama funzione dedicata*/
        muoviDestra(posizioneOggetto);
        break;
    }
  //}
}




/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO L'ALTO DI UN OGGETTO
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 * @param maxx NUMERO DI COLONNE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 * @param maxy NUMERO DI RIGHE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 */
void muoviSopra(struct posizione *posizioneOggetto){

  //gestisce i bordi delle tane
  if(posizioneOggetto->y-PASSOY<5 && ((posizioneOggetto->x>=1 && posizioneOggetto->x<=4)||(posizioneOggetto->x+3>=1 && posizioneOggetto->x+3<=4)))
    posizioneOggetto->y+=PASSOY;
  if(posizioneOggetto->y-PASSOY<5 && ((posizioneOggetto->x>=10 && posizioneOggetto->x<=14)||(posizioneOggetto->x+3>=10 && posizioneOggetto->x+3<=14)))
    posizioneOggetto->y+=PASSOY;
  if(posizioneOggetto->y-PASSOY<5 && ((posizioneOggetto->x>=20 && posizioneOggetto->x<=24)||(posizioneOggetto->x+3>=20 && posizioneOggetto->x+3<=24)))
    posizioneOggetto->y+=PASSOY;
  if(posizioneOggetto->y-PASSOY<5 && ((posizioneOggetto->x>=30 && posizioneOggetto->x<=34)||(posizioneOggetto->x+3>=30 && posizioneOggetto->x+3<=34)))
    posizioneOggetto->y+=PASSOY; 
  if(posizioneOggetto->y-PASSOY<5 && ((posizioneOggetto->x>=40 && posizioneOggetto->x<=44)||(posizioneOggetto->x+3>=40 && posizioneOggetto->x+3<=44)))
    posizioneOggetto->y+=PASSOY;
  if(posizioneOggetto->y-PASSOY<5 && ((posizioneOggetto->x>=50 && posizioneOggetto->x<=52)||(posizioneOggetto->x+3>=50 && posizioneOggetto->x+3<=52)))
    posizioneOggetto->y+=PASSOY; 
   
  //verifica se l'oggetto si trova al di fuori del bordo SUPERIORE della finestra
  if(posizioneOggetto->y-ALTEZZA_OGGETTO-PASSOY<0)
    posizioneOggetto->y=2;    //in caso di overflow, ricolloca l'oggetto all'interno della finestra


  //previene eventuali overflow del bordo SUPERIORE
  else if(posizioneOggetto->y>0 && posizioneOggetto->y-1!=0)                                   
    posizioneOggetto->y-=PASSOY;   //sposta l'oggetto verso l'alto (decrementa coordinata y)
}




/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO IL BASSO DI UN OGGETTO
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 * @param maxx NUMERO DI COLONNE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 * @param maxy NUMERO DI RIGHE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 */
void muoviSotto(struct posizione *posizioneOggetto){

  //verifica se l'oggetto si trova al di fuori del bordo INFERIORE della finestra
  if(posizioneOggetto->y+ALTEZZA_OGGETTO+PASSOY>Y_PLAYGROUND)    
    posizioneOggetto->y=Y_PLAYGROUND-ALTEZZA_OGGETTO+1;   //in caso di overflow, ricolloca l'oggetto all'interno della finestra

  //previene eventuali overflow del bordo INFERIORE
  else if(posizioneOggetto->y<MAXY-3 && posizioneOggetto->y+1!=MAXY-3)
    posizioneOggetto->y+=PASSOY;   //sposta l'oggetto verso il basso (incrementa coordinata y)
}




/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO DESTRA DI UN OGGETTO
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 * @param maxx NUMERO DI COLONNE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 * @param maxy NUMERO DI RIGHE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 */
void muoviDestra(struct posizione *posizioneOggetto){

  //gestisce i bordi delle tane
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==5 && posizioneOggetto->x+PASSOX>=7))
    posizioneOggetto->x-=PASSOX;
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==15 && posizioneOggetto->x+PASSOX>=17))
    posizioneOggetto->x-=PASSOX;
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==25 && posizioneOggetto->x+PASSOX>=27))
    posizioneOggetto->x-=PASSOX;
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==35 && posizioneOggetto->x+PASSOX>=37))
    posizioneOggetto->x-=PASSOX;
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==45 && posizioneOggetto->x+PASSOX>=47))
    posizioneOggetto->x-=PASSOX;

  //verifica se l'oggetto si trova al di fuori del bordo DESTRO della finestra
  if(posizioneOggetto->x+LUNGHEZZA_RANA+PASSOX>X_PLAYGROUND)
    posizioneOggetto->x=X_PLAYGROUND-LUNGHEZZA_RANA+1;   //in caso di overflow, ricolloca l'oggetto all'interno della finestra
  //previene eventuali overflow del bordo DESTRO
  else if(posizioneOggetto->x<MAXX-1 && posizioneOggetto->x+1!=MAXX-1)
    posizioneOggetto->x+=PASSOX;   //sposta l'oggetto verso destra (incrementa coordinata x)
}




/** ------[VERSIONE AD-HOC PER VESPA-CONTADINO (le dimensioni della finestra possono variare)]------
 * @brief PROCEDURA CHE AD OGNI SUA ESECUZIONE MODIFICA LE COORDINATE DI UNA STRUTTURA DATI
 *        SIMULANDO UNO SPOSTAMENTO VERSO SINISTRA DI UN OGGETTO
 * 
 * @param posizioneOggetto PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO
 * @param maxx NUMERO DI COLONNE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 * @param maxy NUMERO DI RIGHE DELLO STDSCR O FINESTRA IN CUI SI MUOVE L'OGGETTO
 */
void muoviSinistra(struct posizione *posizioneOggetto){
  //gestisce i bordi delle tane
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==5 && posizioneOggetto->x-PASSOX<4))
    posizioneOggetto->x+=PASSOX;
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==15 && posizioneOggetto->x-PASSOX<14))
    posizioneOggetto->x+=PASSOX;
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==25 && posizioneOggetto->x-PASSOX<24))
    posizioneOggetto->x+=PASSOX;
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==35 && posizioneOggetto->x-PASSOX<34))
    posizioneOggetto->x+=PASSOX;
  if(posizioneOggetto->y==2 && (posizioneOggetto->x==45 && posizioneOggetto->x-PASSOX<44))
    posizioneOggetto->x+=PASSOX;
  
  //verifica se l'oggetto si trova al di fuori del bordo SINISTRO della finestra
  if(posizioneOggetto->x<0)
    posizioneOggetto->x=1;    //in caso di overflow, ricolloca l'oggetto all'interno della finestra

  //previene eventuali overflow del bordo SINISTRO
  else if(posizioneOggetto->x>0 && posizioneOggetto->x-1!=0)
    posizioneOggetto->x-=PASSOX;       //sposta l'oggetto verso sinistra (decrementa coordinata x)
}