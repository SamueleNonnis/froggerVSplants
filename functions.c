#include"functions.h"

/** rileva la pressione dei tasti cursore,
 *  calcola le nuove coordinate del contadino e le comunica al processo padre
 *  per la visualizzazione.
 * @param filedes file descriptor della pipe
 */
void rana(int *filedes){

    struct posizione pos_contadino;   
    pos_contadino.c='#';                                            /* inizializzo la struttura dati guardia e le sue coordinate*/
    pos_contadino.x=MAXX/2;
    pos_contadino.y=26;
    
    close(filedes[0]);                                              /* chiusura del descrittore di lettura */
    write(filedes[1],&pos_contadino,sizeof(pos_contadino));         /* scrivo sulla pipe le coordinate iniziali*/
    
    while(1) {
	      spostaOggetto(&pos_contadino);                              /* invoco la funzione che modifica le coordinate*/
        close(filedes[0]);                                          /* chiusura del descrittore di lettura */
        write(filedes[1],&pos_contadino,sizeof(pos_contadino));     /* scrivo sulla pipe le coordinate aggiornate */
    }
}


/** si occupa di generare e mostrare le 3 trappole, nonché di visualizzare le altre entità
 *  di gioco (vespa e contadino), rilevando, identificando e gestendo
 *  opportunamente le eventuali collisioni tra i diversi oggetti;
 * @param filedes file descriptor della pipe
 */
void graphics (int *filedes){

    /* 'vespa, 'contadino', 'trappola' utilizzati distinguere i tre oggetti;*/
    /* 'valore_letto' utilizzato per immagazzinare il contenuto della pipe*/
    struct posizione valore_letto, vespa, contadino, temp_vesp, temp_cont, trap1, trap2, trap3;
    int  vite, indexTraps;


    WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);
    WINDOW *gameBox=subwin(infoWin, MAXY-2, MAXX, 2, 0);  
    
    vite = 3;     
    indexTraps=0;

    /*generaTrappole(&trap1, &trap2, &trap3);
    mvwaddch(gameBox, trap1.y,trap1.x,'X');
    mvwaddch(gameBox, trap2.y,trap2.x,'X');
    mvwaddch(gameBox, trap3.y,trap3.x,'X');
    wrefresh(gameBox);*/
        
    
    while(1) { 
        close(filedes[1]);                                          /* chiusura del descrittore di scrittura */
        read(filedes[0],&valore_letto,sizeof(valore_letto));        /* leggo dalla pipe */

        //stampaInfo(infoWin, vite);
        stampaAreaGioco(gameBox);  
        stampaSprite(gameBox, "ranaFerma", valore_letto.y, valore_letto.x);

        box(gameBox, 0, 0); 
        box(infoWin, 0, 0);
        wrefresh(infoWin);
        wrefresh(gameBox);
        wrefresh(stdscr);                                               
    }
}



void stampaAreaGioco(WINDOW* finestra){        
  int y=1, i=0, x=1;  

  do{
    mvwprintw(finestra,y, x, playGround[i]);
    mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");
    y++;
    i++;
  } while (i<Y_PLAYGROUND);     
}

void stampaInfo(WINDOW* finestra, int vite){
    mvwprintw(finestra, 1, 1,"VITE: %d", vite);                   /* stampa su schermo l'oggetto nelle rispettive coordinate ricevute da pipe*/

}

void stampaSprite(WINDOW* finestra, char id[], int y, int x){
  int i=0;
  char rigaPlayground[X_PLAYGROUND];

  if(id == "ranaFerma"){

    do{
      mvwprintw(finestra,y, x, ranaFerma[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_RANA-1),X_PLAYGROUND-(x+LUNGHEZZA_RANA-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_RANA, rigaPlayground);
      //strncpy(rigaPlayground,playGround[y-1], x);
      //mvwprintw(finestra,y, 0, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (id == "ranaSaltoDx"){
    do{
      mvwprintw(finestra,y, x, ranaSaltoDx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_RANA-1),X_PLAYGROUND-(x+LUNGHEZZA_RANA-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_RANA, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  if(id == "ranaSaltoSx"){
    do{
      mvwprintw(finestra,y, x, ranaSaltoSx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_RANA-1),X_PLAYGROUND-(x+LUNGHEZZA_RANA-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_RANA, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (id == "automobileDx"){
    do{
      mvwprintw(finestra,y, x, automobileDx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_AUTO-1),X_PLAYGROUND-(x+LUNGHEZZA_AUTO-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_AUTO, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (id == "automobileSx"){
    do{
      mvwprintw(finestra,y, x, automobileSx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_AUTO-1),X_PLAYGROUND-(x+LUNGHEZZA_AUTO-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_AUTO, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (id == "camionDx"){
    do{
      mvwprintw(finestra,y, x, camionDx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_CAMION-1),X_PLAYGROUND-(x+LUNGHEZZA_CAMION-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_CAMION, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (id == "camionSx"){
    do{
      mvwprintw(finestra,y, x, camionSx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_CAMION-1),X_PLAYGROUND-(x+LUNGHEZZA_CAMION-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_CAMION, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (id == "primoAlbero"){
    do{
      mvwprintw(finestra,y, x, primoAlbero[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_ALBERO_C-1),X_PLAYGROUND-(x+LUNGHEZZA_ALBERO_C-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_ALBERO_C, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (id == "secondoAlbero"){
    do{
      mvwprintw(finestra,y, x, secondoAlbero[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_ALBERO_L-1),X_PLAYGROUND-(x+LUNGHEZZA_ALBERO_L-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_ALBERO_L, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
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
  //verifica se l'oggetto si trova al di fuori del bordo INFERIORE della finestra
  if(posizioneOggetto->y>MAXY-3)    
    posizioneOggetto->y=Y_PLAYGROUND;   //in caso di overflow, ricolloca l'oggetto all'interno della finestra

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
  //verifica se l'oggetto si trova al di fuori del bordo SUPERIORE della finestra
  if(posizioneOggetto->y<0)
    posizioneOggetto->y=1;    //in caso di overflow, ricolloca l'oggetto all'interno della finestra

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
  //verifica se l'oggetto si trova al di fuori del bordo SINISTRO della finestra
  if(posizioneOggetto->x<0)
    posizioneOggetto->x=1;    //in caso di overflow, ricolloca l'oggetto all'interno della finestra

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
  //verifica se l'oggetto si trova al di fuori del bordo DESTRO della finestra
  if(posizioneOggetto->x>MAXX-1)
    posizioneOggetto->x=X_PLAYGROUND;   //in caso di overflow, ricolloca l'oggetto all'interno della finestra

  //previene eventuali overflow del bordo SINISTRO
  else if(posizioneOggetto->x>0 && posizioneOggetto->x-1!=0)
    posizioneOggetto->x-=PASSOX;       //sposta l'oggetto verso sinistra (decrementa coordinata x)
}




