#include"frogger_lib.h"

/** rileva la pressione dei tasti cursore,
 *  calcola le nuove coordinate del contadino e le comunica al processo padre
 *  per la visualizzazione.
 * @param filedes file descriptor della pipe
 */
void rana(int *filedes){

    struct posizione pos_rana;   
    pos_rana.idOggetto="ranaFerma";  
                                              /* inizializzo la struttura dati guardia e le sue coordinate*/
    pos_rana.x=MAXX/2;
    pos_rana.y=26;
    
    close(filedes[0]);                                              /* chiusura del descrittore di lettura */
    write(filedes[1],&pos_rana,sizeof(pos_rana));         /* scrivo sulla pipe le coordinate iniziali*/
    
    while(1) {
	      spostaOggetto(&pos_rana);                              /* invoco la funzione che modifica le coordinate*/
        close(filedes[0]);                                          /* chiusura del descrittore di lettura */
        write(filedes[1],&pos_rana,sizeof(pos_rana));     /* scrivo sulla pipe le coordinate aggiornate */
    }
}

void initPlayerInfo(struct gameInfo *playerInfo){
  playerInfo->vite=4;
  playerInfo->tempoResiduo=60;
  playerInfo->punteggio=0;
  playerInfo->manche=0;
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




/* FUNZIONE CHE AD OGNI SUA ESECUZIONE MODIFICA I PARAMETRI DI UNA STRUTTURA DATI DI TIPO POSIZIONE
*  SULLA BASE DI UN TASTO PREMUTO DALL'UTENTE PER RAPPRESENTARE UN SINGOLO SPOSTAMENTO NELLO SCHERMO ALLA VOLTA.
*
* -posizioneOggetto: PUNTATORE ALLA STRUTTURA DATI DA MODIFICARE PER SEGNALARE LO SPOSTAMENTO*/
void spostaOggetto(struct posizione *posizioneOggetto){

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