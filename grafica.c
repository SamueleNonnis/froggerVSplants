#include "frogger_lib.h"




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
    WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);  
    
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

        stampaInfo(infoWin, vite);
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
    mvwprintw(finestra, 1, 2,"VITE:");                   /* stampa su schermo l'oggetto nelle rispettive coordinate ricevute da pipe*/
    mvwprintw(finestra, 1, 8,vita);                       /* stampa su schermo l'oggetto nelle rispettive coordinate ricevute da pipe*/
        mvwprintw(finestra, 1, 11,vita);                       /* stampa su schermo l'oggetto nelle rispettive coordinate ricevute da pipe*/
}


/**
 * @brief PROCEDURA CHE DATE COORDINATE, FINESTRA E NOME DELLA SPRITE, STAMPA LA SPRITE SULLA FINESTRA.
 * 
 * @param finestra finestra sulla quale stampare la sprite
 * @param idSprite stringa per identificare la sprite da stampare
 * @param y        coordinata y per stampare la sprite
 * @param x        coordinata x per stampare la sprite
 */
void stampaSprite(WINDOW* finestra, char idSprite[], int y, int x){

  int i=0;                                //indice per scandire le RIGHE della sprite                               
  char rigaPlayground[X_PLAYGROUND];      //stringa che contiene UNA RIGA della sprite "playGround"


  //VIENE COMMENTATO SOLO IL PRIMO CASO, SONO PRESENTI 9 SPRITE CIASCUNA IDENTIFICATA DA UNA STRINGA DIFFERENTE
  if(idSprite == "ranaFerma"){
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
  else if (idSprite == "ranaSaltoDx"){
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
  if(idSprite == "ranaSaltoSx"){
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
  else if (idSprite == "automobileDx"){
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
  else if (idSprite == "automobileSx"){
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
  else if (idSprite == "camionDx"){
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
  else if (idSprite == "camionSx"){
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
  else if (idSprite == "primoAlbero"){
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
  else if (idSprite == "secondoAlbero"){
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
}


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

char vita[2]= "<3";                                                 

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