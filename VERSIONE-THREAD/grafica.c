#include "frogger_lib.h"



/**
 * @brief 
 * 
 * @param gameBox 
 * @param sfondo 
 * @param schemaTane 
 */
void stampaSfondo(char *sfondo, int schemaTane[5]){        
  int index=0, y=0, x=0;
                                       
  for (y= 1; y <= Y_PLAYGROUND; y++)
    for (x = 1; x <= X_PLAYGROUND; x++)
      mvwprintw(gameBox,y, x, " ");

  if(strcmp(sfondo, "playGround")==0){
    for (y=1; y <= Y_PLAYGROUND; y++){
      for (x = 0; x <= X_PLAYGROUND; x++){
        mvwprintw(gameBox,y, x, " ");

        if(y==1){
          wattron(gameBox, COLOR_PAIR(7));
          if((x>=10 && x<22) || (x>=35 && x<47) || (x>=60 && x<72) || (x>=85 && x<97) || (x>=110 && x< 122))
            mvwprintw(gameBox,y, x, "_");
          else 
            mvwprintw(gameBox,y, x, " ");
          wattroff(gameBox, COLOR_PAIR(7));
        }
        else if(y>1 && y<5){
          wattron(gameBox, COLOR_PAIR(7));
          mvwprintw(gameBox,y, x, " ");

          if((x==10 || x==21 || x==35 || x==46 || x==60 || x==71 || x==85 || x==96 || x==110 || x==121))
            mvwprintw(gameBox,y, x, "|");
          else if((x>10 && x<21) || (x>35 && x<46) || (x>60 && x<71) || (x>85 && x<96) || (x>110 && x<121)){
            wattron(gameBox, COLOR_PAIR(1) | A_REVERSE);
            mvwprintw(gameBox,y, x, " ");
            wattroff(gameBox, COLOR_PAIR(1) | A_REVERSE);
          }
          wattroff(gameBox, COLOR_PAIR(7));
        }
        else if(y==4 && ((x<10) || (x>=22 && x<35) || (x>=47 && x<60) || (x>=72 && x<85) || (x>=97 && x<110) || (x>=122 && x<=130))){
          wattron(gameBox, COLOR_PAIR(7));
          mvwprintw(gameBox,y, x, "_");
          wattroff(gameBox, COLOR_PAIR(7));
        }
        else if(y>4 && y<10){
          wattron(gameBox, COLOR_PAIR(1) | A_REVERSE);
          mvwprintw(gameBox,y, x, " ");
          wattroff(gameBox, COLOR_PAIR(1) | A_REVERSE);
        }
        else if(y==10){
          wattron(gameBox, COLOR_PAIR(1) | A_REVERSE);
          mvwprintw(gameBox,y, x, "_");
          wattroff(gameBox, COLOR_PAIR(1) | A_REVERSE);
        }
        //else if(y==24 && x%5==0){mvwprintw(gameBox,y, x, "#");} //PER DEBUG
        else if(y==34){
          wattron(gameBox, COLOR_PAIR(0));
          mvwprintw(gameBox,y, x, "_");
          wattroff(gameBox, COLOR_PAIR(0));
        }
        else if(y<35 && y>10){
          wattron(gameBox, COLOR_PAIR(4));
        }
        else if(y>=35 && y <= Y_PLAYGROUND){
          wattron(gameBox, COLOR_PAIR(1) | A_REVERSE);
          mvwprintw(gameBox,y, x, " ");
          wattroff(gameBox, COLOR_PAIR(1) | A_REVERSE);
        }
      }
      mvwprintw(gameBox,y, X_PLAYGROUND, "\n");
    }

    /*CHIUSURA TANE GIA' RAGGIUNTE*/
    for (x = 11, y=COORDINATA_TANE_Y, index=0; index<5; x+=25, index++){
        if(schemaTane[index]==1){
            char *riga="XXXXXXXXXX";

            mvwprintw(gameBox, y, x, riga);
            mvwprintw(gameBox, y+1, x, riga);
            mvwprintw(gameBox, y+2, x, riga);
        }
    } 
  }
  else if(strcmp(sfondo, "benvenuto")==0){
    y=10; x=38;

    do{
      mvwprintw(gameBox,y, x, benvenuto[index]);       
      mvwprintw(gameBox,y, x+X_PLAYGROUND,"\n");    
      y++; 
      index++;                                           
    } while (y<=Y_PLAYGROUND); 

    mvwprintw(gameBox, 25, 49, "PRESS <SPACE> TO START A NEW GAME");
    mvwprintw(gameBox, 27, 57, "PRESS <Q> TO QUIT");

    box(gameBox, 0, 0);
    wrefresh(gameBox);

  }
  else if(strcmp(sfondo, "vittoria")==0){
    y=10; x=44;
    do{
      mvwprintw(gameBox,y, x, partitaVinta[index]);   
      mvwprintw(gameBox,y, x+X_PLAYGROUND,"\n");     
      y++;   
      index++;                                         
    } while (y<=Y_PLAYGROUND);
    mvwprintw(gameBox,25, 52, "WELL DONE! ALL DENS REACHED");
    box(gameBox, 0, 0);
    wrefresh(gameBox);

  }
  else if(strcmp(sfondo, "sconfitta")==0){
    y=10; x=38;
    do{
      mvwprintw(gameBox,y, x, gameOver[index]);    
      mvwprintw(gameBox,y, x+X_PLAYGROUND,"\n");     
      y++; 
      index++;                                          
    } while (y<=Y_PLAYGROUND); 
    mvwprintw(gameBox,25, 49, "LIFE POINTS FINISHED! TRY AGAIN");
    box(gameBox, 0, 0);
    wrefresh(gameBox);
  }  
  else if(strcmp(sfondo, "ranaMorta")==0){
    y=10; x=37;
    do{
      mvwprintw(gameBox,y, x, ranaMorta[index]);    
      mvwprintw(gameBox,y, x+X_PLAYGROUND,"\n");    
      y++; 
      index++;                                         
    } while (y<=Y_PLAYGROUND); 
    box(gameBox, 0, 0);
    wrefresh(gameBox);
  }  
  else if(strcmp(sfondo, "tempoScaduto")==0){
    y=10; x=35;
    do{
      mvwprintw(gameBox,y, x, tempoScaduto[index]);    
      mvwprintw(gameBox,y, x+X_PLAYGROUND,"\n");     
      y++; 
      index++;                                           
    } while (y<=Y_PLAYGROUND); 
    box(gameBox, 0, 0);
    wrefresh(gameBox);
  }  
  else if(strcmp(sfondo, "tanaChiusa")==0){
    y=10; x=43;
    do{
      mvwprintw(gameBox,y, x, tanaChiusa[index]); 
      mvwprintw(gameBox,y, x+X_PLAYGROUND,"\n");    
      y++; 
      index++;                                          
    } while (y<=Y_PLAYGROUND); 
    box(gameBox, 0, 0);
    wrefresh(gameBox);
  }
}


/**
 * @brief 
 * 
 * @param finestra 
 * @param playerInfo 
 */
void stampaInfo(struct gameInfo playerInfo){

  // Pulisce lo spazio sulla finestra
  for (int y = 1; y <= 3; y++) 
    for (int x = 1; x <= X_PLAYGROUND; x++) 
      mvwprintw(infoWin, y, x, " ");
    

  // Stampa la barra di avanzamento del tempo
  mvwprintw(infoWin, 3, 14, "[");
  int num_caratteri = (int)((playerInfo.tempoResiduo/ISTANTE) * 115 / TEMPO_MANCHE);
  int colore;
  for (int i = 0; i < num_caratteri; i++) {

    if(playerInfo.tempoResiduo/ISTANTE > TEMPO_MANCHE/2)
      colore=1;
    if((playerInfo.tempoResiduo/ISTANTE <=  TEMPO_MANCHE/2))
      colore=2;
    if(playerInfo.tempoResiduo/ISTANTE <= TEMPO_MANCHE/4)
      colore=3;

    wattron(infoWin, COLOR_PAIR(colore));
      wattron(infoWin, A_REVERSE);
        mvwprintw(infoWin, 3, 15 + i, " ");
      wattroff(infoWin, A_REVERSE);
    wattroff(infoWin, COLOR_PAIR(colore));
  }
  for (int i = num_caratteri; i < 115; i++)
    mvwprintw(infoWin, 3, 15 + i, " ");
  mvwprintw(infoWin, 3, 130, "]");

  // Stampa le vite rimanenti
  if (playerInfo.vite != 0) {
    mvwprintw(infoWin, 1, X_PLAYGROUND - ((LUNGHEZZA_VITA + 1) * playerInfo.vite) - 2, "|");
    for (int index = 0, x = X_PLAYGROUND - ((LUNGHEZZA_VITA + 1) * playerInfo.vite); index < playerInfo.vite; index++, x += LUNGHEZZA_VITA + 1) {
        wattron(infoWin,COLOR_PAIR(3));
          mvwprintw(infoWin, 1, x, vita);
        wattroff(infoWin,COLOR_PAIR(3));
    }
  }

  // Stampa il numero di tane rimaste
  if(playerInfo.taneRimaste-1!=1)
    mvwprintw(infoWin, 1, 1, "[%d TANE RIMASTE]", playerInfo.taneRimaste - 1);
  else
    mvwprintw(infoWin, 1, 1, "[%d TANA RIMASTA]", playerInfo.taneRimaste - 1);
  // Stampa il punteggio
  mvwprintw(infoWin, 1, X_PLAYGROUND / 2 - 5, "[SCORE: %d]", playerInfo.punteggio * 1000);
  // Stampa il tempo residuo
  mvwprintw(infoWin, 3, 1, "[TIME: %ds]", playerInfo.tempoResiduo/ISTANTE);
}


/**
 * @brief 
 * 
 * @param finestra 
 * @param entita 
 */
void stampaSprite(struct posizione entita){

    int y = entita.y, x = entita.x, colore;

    // Stampa la sprite corrispondente all'ID dell'oggetto
    switch (entita.idOggetto) {
        case ID_RANA:
            if(y>=35 || y<=10)
              colore=1;
            else 
              colore=4;
            wattron(gameBox,COLOR_PAIR(colore));
            if(colore==1)
              wattron(gameBox, A_REVERSE);
            
            mvwprintw(gameBox, y, x,   "\\o o/");
            mvwprintw(gameBox, y+1, x, "(###)");
            mvwprintw(gameBox, y+2, x, "^   ^");

            if(colore==1)
              wattroff(gameBox, A_REVERSE);
            wattroff(gameBox,COLOR_PAIR(colore));
            break;

        case ID_BUONO_DX:
            wattron(gameBox,COLOR_PAIR(4));
            mvwprintw(gameBox, y, x,   " \\     \\       ");
            mvwprintw(gameBox, y+1, x, "-(OOOOOO)=(0)::");
            mvwprintw(gameBox, y+2, x, " /     /       ");
            wattroff(gameBox,COLOR_PAIR(4));
            break;

        case ID_BUONO_SX:
            wattron(gameBox,COLOR_PAIR(4));
            mvwprintw(gameBox, y, x,   "       /     / ");
            mvwprintw(gameBox, y+1, x, "::(0)=(OOOOOO)-");
            mvwprintw(gameBox, y+2, x, "       \\     \\ ");
            wattroff(gameBox,COLOR_PAIR(4));
            break;

        case ID_NEMICO_DX:
            wattron(gameBox,COLOR_PAIR(5));
            mvwprintw(gameBox, y, x,   " \\     \\       ");
            mvwprintw(gameBox, y+1, x, "-{XXXXXX}=[+]::");
            mvwprintw(gameBox, y+2, x, " /     /       ");
            wattroff(gameBox,COLOR_PAIR(5));
            break;

        case ID_NEMICO_SX:
            wattron(gameBox,COLOR_PAIR(5));
            mvwprintw(gameBox, y, x,   "       /     / ");
            mvwprintw(gameBox, y+1, x, "::[+]={XXXXXX}-");
            mvwprintw(gameBox, y+2, x, "       \\     \\");
            wattroff(gameBox,COLOR_PAIR(5));
            break;

        case ID_PROIETTILE_RANA:
        case ID_PROIETTILE_PIANTA_1 ... ID_PROIETTILE_PIANTA_3:
            if(y>=35 || y<=10)
              colore=1;
            else 
              colore=4;
            wattron(gameBox,COLOR_PAIR(colore));
            if(colore==1)
              wattron(gameBox, A_REVERSE);
            mvwprintw(gameBox, y, x, "o");
            if(colore==1)
              wattroff(gameBox, A_REVERSE);
            wattroff(gameBox,COLOR_PAIR(colore));
            break;

        case ID_PIANTA_1 ... ID_PIANTA_3:
            wattron(gameBox,COLOR_PAIR(1));
            wattron(gameBox,A_REVERSE);
            mvwprintw(gameBox, y, x, "  $  ");
            wattroff(gameBox,COLOR_PAIR(1));
            wattroff(gameBox,A_REVERSE);
            break;

        case ID_SPAZIO_VUOTO:
            wattron(gameBox, COLOR_PAIR(4));
            mvwprintw(gameBox, y, x, "               ");
            mvwprintw(gameBox, y+1, x, "               ");
            mvwprintw(gameBox, y+2, x, "               ");
            wattroff(gameBox, COLOR_PAIR(4));
            break;

        default:
            break;
    }
}


/**
 * @brief 
 * 
 * @param infoWin 
 * @param gameBox 
 * @param posizioni_entita 
 * @param playerInfo 
 */
void aggiornaGrafica(struct posizione posizioni_entita[NUMERO_ENTITA]){
  
  stampaInfo(playerInfo);
  box(infoWin, 0, 0);
  wrefresh(infoWin);
  stampaSfondo("playGround", playerInfo.schemaTane);                         /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
  
  for (int index = NUMERO_ENTITA-1; index >= 0; index--)
    stampaSprite(posizioni_entita[index]);          /*CONTROLLARE BOX E REFRESH*/

  box(gameBox, 0, 0);
  wrefresh(gameBox);
}
  

/**
 * @brief 
 * 
 * @param infoWin 
 * @param gameBox 
 * @param playerInfo 
 */
void graficaFineManche(){
  
  clear();
  refresh(); 

  stampaInfo(playerInfo); 
  if(playerInfo.segnaliManche.ranaMorta)
    stampaSfondo("ranaMorta", NULL);    //"HAI PERSO UNA VITA" OPPYURE "TANA X CHIUSA"
  
  else if(playerInfo.segnaliManche.tempoScaduto)
    stampaSfondo("tempoScaduto", NULL);    //"HAI PERSO UNA VITA" OPPYURE "TANA X CHIUSA"
  
  else if(playerInfo.segnaliManche.tanaChiusa)
    stampaSfondo("tanaChiusa", NULL);    //"HAI PERSO UNA VITA" OPPYURE "TANA X CHIUSA"
  
  napms(INTERVALLO_FINE_MANCHE);
}


/**
 * @brief 
 * 
 * @param finestra 
 * @param playerInfo 
 */
void graficaFinePartita(){

  clear();
  refresh();

  if(playerInfo.vite==0)
    stampaSfondo("sconfitta", NULL);
  else
    stampaSfondo("vittoria", NULL);

  mvwprintw(gameBox,27, 56, "TOTAL SCORE: %d", playerInfo.punteggio*1000);
  wrefresh(gameBox);
  napms(INTERVALLO_FINE_GIOCO);
}
    

/**
 * @brief 
 * 
 */
void gameColors(){
  start_color();

  init_color(COLOR_BLACK, 0, 0, 0);                // Definisce il colore nero
  init_color(MARRONE_CUSTOM_COLOR, 300, 150, 60);  // Definisce il colore marrone

  init_pair(1, COLOR_GREEN, COLOR_BLACK);
  init_pair(2, COLOR_YELLOW, COLOR_BLACK);
  init_pair(3, COLOR_RED, COLOR_BLACK);
  init_pair(4, COLOR_BLACK, COLOR_BLUE); 
  init_pair(5, COLOR_RED, COLOR_BLUE); 
  init_pair(6, COLOR_GREEN, COLOR_BLUE);
  init_pair(7, COLOR_BLACK, MARRONE_CUSTOM_COLOR);
}


/*---------------INIZIALIZZAZIONE DELLE SPRITE---------------*/

char vita[LUNGHEZZA_VITA]= "<3";                                                 
                                                                                                                              
char benvenuto[Y_PLAYGROUND][X_PLAYGROUND]={    " _____   ____     ___     ____    ____   _____   ____",
                                                "|  ___| |  _ \\   / _ \\   / ___|  / ___| | ____| |  _ \\",
                                                "| |_    | |_) | | | | | | |  _  | |  _  |  _|   | |_) |",
                                                "|  _|   |  _ <  | |_| | | |_| | | |_| | | |___  |  _ <",
                                                "|_|     |_| \\_\\  \\___/   \\____|  \\____| |_____| |_| \\_\\",
                                                " ",
                                                "                        _   _",
                                                "                       (.)_(.)",                                               
                                                "                    _ (   _   ) _",
                                                "                   / \\/`-----'\\/ \\",
                                                "                 __\\ ( (     ) ) /__",
                                                "                 )   /\\ \\._./ /\\   (",
                                                "                  )_/ /|\\   /|\\ \\_(",
                                            };


char partitaVinta[Y_PLAYGROUND][X_PLAYGROUND]={ 

                                                "__   _____  _   _  __        _____ _   _ _",
                                                "\\ \\ / / _ \\| | | | \\ \\      / /_ _| \\ | | |",
                                                " \\ V / | | | | | |  \\ \\ /\\ / / | ||  \\| | |",
                                                "  | || |_| | |_| |   \\ V  V /  | || |\\  |_|",
                                                "  |_| \\___/ \\___/     \\_/\\_/  |___|_| \\_(_)",
                                                " ",
                                                "                  _   _",
                                                "                 (.)_(.)",                                                
                                                "              _ (   _   ) _",
                                                "             / \\/`-----'\\/ \\",
                                                "           __\\ ( (     ) ) /__",
                                                "           )   /\\ \\._./ /\\   (",
                                                "            )_/ /|\\   /|\\ \\_(",
                                            };
       

char gameOver[Y_PLAYGROUND][X_PLAYGROUND]= {
                                                "  ____    _    __  __ _____    _____     _______ ____  ",
                                                " / ___|  / \\  |  \\/  | ____|  / _ \\ \\   / / ____|  _ \\ ",
                                                "| |  _  / _ \\ | |\\/| |  _|   | | | \\ \\ / /|  _| | |_) |",
                                                "| |_| |/ ___ \\| |  | | |___  | |_| |\\ V / | |___|  _ < ",
                                                " \\____/_/   \\_\\_|  |_|_____|  \\___/  \\_/  |_____|_| \\_\\",
                                                " ",
                                                "                        _   _",
                                                "                       (-)_(-)",                                                
                                                "                    _ ( .---. ) _",
                                                "                   / \\/`-----'\\/ \\",
                                                "                 __\\ ( (     ) ) /__",
                                                "                 )   /\\ \\._./ /\\   (",
                                                "                  )_/ /|\\   /|\\ \\_(",
                                            };


char tempoScaduto[Y_PLAYGROUND][X_PLAYGROUND]={
                                                " _   _                                  _              _ _ ",
                                                "| |_(_)_ __ ___   ___    _____  ___ __ (_)_ __ ___  __| | |",
                                                "| __| | '_ ` _ \\ / _ \\  / _ \\ \\/ / '_ \\| | '__/ _ \\/ _` | |",
                                                "| |_| | | | | | |  __/ |  __/>  <| |_) | | | |  __/ (_| |_|",
                                                " \\__|_|_| |_| |_|\\___|  \\___/_/\\_\\ .__/|_|_|  \\___|\\__,_(_)",
                                                "                                 |_|                       ",
                                              };
                                            

char ranaMorta[Y_PLAYGROUND][X_PLAYGROUND]={   
                                                "         _     _ _  __                    _       _   ",
                                                "        / |   | (_)/ _| ___   _ __   ___ (_)_ __ | |_ ",
                                                " _____  | |   | | | |_ / _ \\ | '_ \\ / _ \\| | '_ \\| __|",
                                                "|_____| | |   | | |  _|  __/ | |_) | (_) | | | | | |_ ",
                                                "        |_|   |_|_|_|  \\___| |  __/ \\___/|_|_| |_|\\__|",
                                                "                             |_|                     "
                                            };


char tanaChiusa[Y_PLAYGROUND][X_PLAYGROUND]={   
                                                "              _ _       _                  _ ",
                                                "__      _____| | |   __| | ___  _ __   ___| |",
                                                "\\ \\ /\\ / / _ \\ | |  / _` |/ _ \\| '_ \\ / _ \\ |",
                                                " \\ V  V /  __/ | | | (_| | (_) | | | |  __/_|",
                                                "  \\_/\\_/ \\___|_|_|  \\__,_|\\___/|_| |_|\\___(_)",
                                              };