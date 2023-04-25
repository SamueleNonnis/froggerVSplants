#include "frogger_lib.h"


/**
 * @brief STAMPA LA SPRITE RELATIVA ALL'AREA DI GIOCO SULLA FINESTRA RICEVUTA COME PARAMETRO
 * 
 * @param finestra FINESTRA SULLA QUALE STAMPARE LA SPRITE
 */
void stampaAreaGioco(WINDOW* finestra){        
  int y=1, x=1;                                     /*COORDINATE PER STAMPA SU FINESTA*/    

  do{
    mvwprintw(finestra,y, x, playGround[y-1]);      /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
    mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
    y++;                                            /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
  } while (y<=Y_PLAYGROUND);                        /*ITERAZIONE FINO AD ESAURIMENTO COORDINATE DELLA FINESTRA*/
}


/**
 * @brief STAMPA INFORMAZIONI DI GIOCO SULLA FINESTRA RICEVUTA COME PARAMETRO
 * 
 * @param finestra FINESTRA SULLA QUALE STAMPARE LE INFORMAZIONI DI GIOCO
 * @param playerInfo STRUTTURA DATI CONTENENTE LE INFORMAZIONI DI GIOCO
 */
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo){

    /*STAMPA VALORE EFFETTIVO DEL TEMPO RESIDUO, POI UN CARATTERE SEPARATORE*/
    mvwprintw(finestra, 1, 2,"%2.1f", playerInfo.tempoResiduo);                            
    mvwprintw(finestra, 1, 6,"|");

    /*STAMPA PROGRESS BAR RELATIVA AL TEMPO RESIDUO, POI UN CARATTERE SEPARATORE*/
    for (int index = 0, x=7; index < playerInfo.tempoResiduo/2; index++, x++)
      mvwprintw(finestra, 1, x, "#");
    mvwprintw(finestra, 1, X_PLAYGROUND-12,"|"); 

    /*STAMPA SPRITE VITE PER UN NUMERO PARI ALLE VITE RIMASTE*/
    for (int index = 0, x=X_PLAYGROUND-11; index < playerInfo.vite; index++, x+=LUNGHEZZA_VITA+1)
      mvwprintw(finestra, 1, x, vita);

    box(finestra, 0, 0);      /*AGGIORNA I BORDI DELLA FINESTRA*/
    wrefresh(finestra);       /*AGGIORNA LA FINESTRA*/
}


/**
 * @brief PROCEDURA CHE DATE COORDINATE, FINESTRA E NOME DELLA SPRITE, STAMPA LA SPRITE SULLA FINESTRA.
 * 
 * @param finestra FINESTRA SULLA QUALE STAMPARE LA SPRITE
 * @param entita STRUTTURA DATI CHE RAPPRESENTA L'ENTITA' A CUI LA SPRITE SI RIFERISCE
 */
void stampaSprite(WINDOW* finestra, struct posizione entita){

  int y = entita.y;                       /*COORDINATA Y POSIZIONE ENTITA*/
  int x = entita.x;                       /*COORDINATA X POSIZIONE ENTITA*/
  int i=0;                                /*INDICE PER SCANSIONE RIGHE SPRITE*/                              
  char rigaPlayground[X_PLAYGROUND];      /*STRINGA CHE CONTIENE UNA RIGA DELLA SPRITE PLAYGROUND*/

  //VIENE COMMENTATO SOLO IL PRIMO CASO, SONO PRESENTI 9 SPRITE CIASCUNA IDENTIFICATA DA UNA STRINGA DIFFERENTE
  if(strcmp(entita.idOggetto, "ranaFerma") == 0){
    do{
      //viene selezionata UNA RIGA della sprite "playGround"
      //la riga selezionata e' la stessa riga sulla quale si sta stampando una riga della sprite
      //"strncpy" seleziona una sottostringa di tale riga (playGround[y-1])
      //la sottostringa contiene gli elementi posti A SINISTRA della sprite stampata
      strncpy(rigaPlayground,playGround[y-1], x);
      //la sottostringa viene stampata A SINISTRA della sprite, per ricreare l'area di gioco nella stessa riga
      mvwprintw(finestra,y, 1, rigaPlayground);

      //la stringa viene ripulita
      memset(rigaPlayground, 0, sizeof(rigaPlayground));

      //stampa riga della sprite corrispondente all'indice i, nella posizione y dell'area di gioco
      mvwprintw(finestra,y, x, ranaFerma[i]);

      //in questo caso invece, la sottostringa contiene gli elementi posti A DESTRA della sprite stampata
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_RANA-1),X_PLAYGROUND-(x+LUNGHEZZA_RANA-1));
      //la sottostringa viene stampata A DESTRA della sprite, per ricreare l'area di gioco nella stessa riga
      mvwprintw(finestra,y, x+LUNGHEZZA_RANA, rigaPlayground);

      y++;    //si incrementa indice relativo alla sprite "playGround" 
      i++;    //si incrementa indice relativo alla sprite selezionata

    } while (i<ALTEZZA_OGGETTO); //il procedimento si itera per tutte le righe della sprite
  }
  else if (strcmp(entita.idOggetto, "ranaSaltoDx") == 0){
    do{
      strncpy(rigaPlayground,playGround[y-1], x);
      mvwprintw(finestra,y, 1, rigaPlayground);
      memset(rigaPlayground, 0, sizeof(rigaPlayground));
      mvwprintw(finestra,y, x, ranaSaltoDx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_RANA-1),X_PLAYGROUND-(x+LUNGHEZZA_RANA-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_RANA, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  if(strcmp(entita.idOggetto, "ranaSaltoSx") == 0){
    do{
      strncpy(rigaPlayground,playGround[y-1], x);
      mvwprintw(finestra,y, 1, rigaPlayground);
      memset(rigaPlayground, 0, sizeof(rigaPlayground));
      mvwprintw(finestra,y, x, ranaSaltoSx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_RANA-1),X_PLAYGROUND-(x+LUNGHEZZA_RANA-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_RANA, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (strcmp(entita.idOggetto, "automobileDx") == 0){
    do{
      strncpy(rigaPlayground,playGround[y-1], x);
      mvwprintw(finestra,y, 1, rigaPlayground);
      memset(rigaPlayground, 0, sizeof(rigaPlayground));
      mvwprintw(finestra,y, x, automobileDx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_AUTO-1),X_PLAYGROUND-(x+LUNGHEZZA_AUTO-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_AUTO, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (strcmp(entita.idOggetto, "automobileSx") == 0){
    do{
      strncpy(rigaPlayground,playGround[y-1], x);
      mvwprintw(finestra,y, 1, rigaPlayground);
      memset(rigaPlayground, 0, sizeof(rigaPlayground));
      mvwprintw(finestra,y, x, automobileSx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_AUTO-1),X_PLAYGROUND-(x+LUNGHEZZA_AUTO-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_AUTO, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (strcmp(entita.idOggetto, "camionDx") == 0){
    do{
      strncpy(rigaPlayground,playGround[y-1], x);
      mvwprintw(finestra,y, 1, rigaPlayground);
      memset(rigaPlayground, 0, sizeof(rigaPlayground));
      mvwprintw(finestra,y, x, camionDx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_CAMION-1),X_PLAYGROUND-(x+LUNGHEZZA_CAMION-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_CAMION, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (strcmp(entita.idOggetto, "camionSx") == 0){
    do{
      strncpy(rigaPlayground,playGround[y-1], x);
      mvwprintw(finestra,y, 1, rigaPlayground);
      memset(rigaPlayground, 0, sizeof(rigaPlayground));
      mvwprintw(finestra,y, x, camionSx[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_CAMION-1),X_PLAYGROUND-(x+LUNGHEZZA_CAMION-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_CAMION, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (strcmp(entita.idOggetto, "primoAlbero") == 0){
    do{
      strncpy(rigaPlayground,playGround[y-1], x);
      mvwprintw(finestra,y, 1, rigaPlayground);
      memset(rigaPlayground, 0, sizeof(rigaPlayground));
      mvwprintw(finestra,y, x, primoAlbero[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_ALBERO_C-1),X_PLAYGROUND-(x+LUNGHEZZA_ALBERO_C-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_ALBERO_C, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }
  else if (strcmp(entita.idOggetto, "secondoAlbero") == 0){
    do{
      strncpy(rigaPlayground,playGround[y-1], x);
      mvwprintw(finestra,y, 1, rigaPlayground);
      memset(rigaPlayground, 0, sizeof(rigaPlayground));
      mvwprintw(finestra,y, x, secondoAlbero[i]);
      strncpy(rigaPlayground,playGround[y-1]+(x+LUNGHEZZA_ALBERO_L-1),X_PLAYGROUND-(x+LUNGHEZZA_ALBERO_L-1));
      mvwprintw(finestra,y, x+LUNGHEZZA_ALBERO_L, rigaPlayground);
      y++;
      i++;
    } while (i<ALTEZZA_OGGETTO);
  }

  box(finestra, 0, 0);      /*AGGIORNA I BORDI DELLA FINESTRA*/
  wrefresh(finestra);       /*AGGIORNA LA FINESTRA*/
}


/*---------------INIZIALIZZAZIONE DELLE SPRITE---------------*/

char primoAlbero[ALTEZZA_OGGETTO][LUNGHEZZA_ALBERO_C]= {        " ,___,__ ",
                                                                "()__>___)",
                                                                " ~^~  ~^~",
                                                        };

char secondoAlbero[ALTEZZA_OGGETTO][LUNGHEZZA_ALBERO_L]= {     " ,____,____ ",
                                                                "()__>___>__)",
                                                                " ~^~ ~^~ ~^~",
                                                         };

char automobileSx[ALTEZZA_OGGETTO][LUNGHEZZA_AUTO]= {       "  __  ",
                                                            "_/_|\\_",
                                                            "o----o",
                                                    };

char automobileDx[ALTEZZA_OGGETTO][LUNGHEZZA_AUTO]= {       "  __  ",
                                                            "_/|_\\_",
                                                            "o----o",
                                                    };

char camionSx[ALTEZZA_OGGETTO][LUNGHEZZA_CAMION]=   {       " __   ___ ",
                                                            "/_||_[$$$]",
                                                            "'-O--O--O'",
                                                    };

char camionDx[ALTEZZA_OGGETTO][LUNGHEZZA_CAMION]=    {      " ___   __ ",
                                                            "[$$$]_||_\\",
                                                            "'O--O--O-'",
                                                    };                         

char ranaFerma[ALTEZZA_OGGETTO][LUNGHEZZA_RANA]=    {       "\\oo/",
                                                            "()()",
                                                            "^  ^",
                                                    };

char ranaSaltoSx[ALTEZZA_OGGETTO][LUNGHEZZA_RANA]= {        "(O\\ ",
                                                            "/( )",
                                                            "  \\\\"
                                                   };
                    
char ranaSaltoDx[ALTEZZA_OGGETTO][LUNGHEZZA_RANA]= {        " /O)",
                                                            "( )\\",
                                                            "//  "
                                                   };

char vita[LUNGHEZZA_VITA]= "<3";                                                 

char playGround[Y_PLAYGROUND][X_PLAYGROUND]={   "    -----     -----     -----     -----     -----   ",//0
                                                "   |     |   |     |   |     |   |     |   |     |  ",//1
                                                "   |     |   |     |   |     |   |     |   |     |  ",//2
                                                "___|     |___|     |___|     |___|     |___|     |__",//3
                                                "                                                    ",//4
                                                "                                                    ",//5
                                                "                                                    ",//6
                                                "                                                    ",//7
                                                "                                                    ",//8
                                                "                                                    ",//9
                                                "                                                    ",//10
                                                "                                                    ",//11
                                                "                                                    ",//12
                                                "____________________________________________________",//13
                                                "                                                    ",//14                                                  
                                                "____________________________________________________",//15
                                                "                                                    ",//16
                                                "                                                    ",//17
                                                "                                                    ",//18
                                                "                                                    ",//19
                                                "                                                    ",//20
                                                "                                                    ",//21
                                                "                                                    ",//22
                                                "                                                    ",//23
                                                "                                                    ",//24
                                                "____________________________________________________",//25
                                                "                                                    ",//26
                                                "                                                    ",//27
                                            };