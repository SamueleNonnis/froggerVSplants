#include "frogger_lib.h"


/**
 * @brief UTILIZZA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA
 *        PER STAMPARE LE DIVERSE SPRITE CORRISPONDENTI SULLA FINESTRA
 * 
 * @param finesta FINESTRA SULLA QUALE STAMPARE LA SPRITE
 * @param posizioni_entita VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA
 */
void aggiornaGrafica(WINDOW* infoWin, WINDOW* gameBox, struct posizione posizioni_entita[NUMERO_ENTITA], struct gameInfo playerInfo){
  
  stampaInfo(infoWin, playerInfo);
  box(infoWin, 0, 0);
  wrefresh(infoWin);
  stampaSfondo(gameBox, "playGround", playerInfo.schemaTane);                         /*STAMPA AREA DI GIOCO SU FINESTRA ADEGUATA*/
  
  for (int index = NUMERO_ENTITA-1; index >= 0; index--)
    stampaSprite(gameBox, posizioni_entita[index]);          /*CONTROLLARE BOX E REFRESH*/

  box(gameBox, 0, 0);
  wrefresh(gameBox);
}


/**
 * @brief STAMPA LA SPRITE CORRISPONDENTE  FINESTRA RICEVUTA COME PARAMETRO
 * 
 * @param finestra FINESTRA SULLA QUALE STAMPARE LA SPRITE
 * @param sfondo FINESTRA SULLA QUALE STAMPARE LA SPRITE
 */
void stampaSfondo(WINDOW* finestra, char *sfondo, int schemaTane[5]){        
  int index=0, y=0, x=0;
                                       
  for (y= 1; y <= Y_PLAYGROUND; y++)
    for (x = 1; x <= X_PLAYGROUND; x++)
      mvwprintw(finestra,y, x, " ");

  if(strcmp(sfondo, "playGround")==0){
     
    for (y=1; y <= Y_PLAYGROUND; y++)
    {
      for (x = 1; x <= X_PLAYGROUND; x++){
        mvwprintw(finestra,y, x, " ");
        if(y==1 && ((x>=10 && x<22) || (x>=35 && x<47) || (x>=60 && x<72) || (x>=85 && x<97) || (x>=110 && x< 122)))
            mvwprintw(finestra,y, x, "_");

        if((y>1 && y<5) && (x==10 || x==21 || x==35 || x==46 || x==60 || x==71 || x==85 || x==96 || x==110 || x==121))
            mvwprintw(finestra,y, x, "|");

        if(y==4 && ((x<10) || (x>=22 && x<35) || (x>=47 && x<60) || (x>=72 && x<85) || (x>=97 && x<110) || (x>=122 && x<=130)))
            mvwprintw(finestra,y, x, "_");

        if(y==24 && x%5==0)
          mvwprintw(finestra,y, x, "#");

        if(y==35 || y== 10)
          mvwprintw(finestra,y, x, "_");

        mvwprintw(finestra,y, X_PLAYGROUND, "\n");
      }
    }

    /*CHIUSURA TANE GIA' RAGGIUNTE*/
    for (x = 11, y=COORDINATA_TANE_Y, index=0; index<5; x+=25, index++)
    {
      if(schemaTane[index]==1){
        char *riga="XXXXXXXXXX";

        mvwprintw(finestra, y, x, riga);
        mvwprintw(finestra, y+1, x, riga);
        mvwprintw(finestra, y+2, x, riga);
      }
    } 
  }
  else if(strcmp(sfondo, "benvenuto")==0){
    y=10; x=38;
    do{
      mvwprintw(finestra,y, x, benvenuto[index]);       /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++; 
      index++;                                           /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
    } while (y<=Y_PLAYGROUND); 

    mvwprintw(finestra, 25, 49, "PRESS <SPACE> TO START A NEW GAME");
    mvwprintw(finestra, 27, 57, "PRESS <Q> TO QUIT");
    box(finestra, 0, 0);
    wrefresh(finestra);

  }
  else if(strcmp(sfondo, "vittoria")==0){
    y=10; x=44;
    do{
      mvwprintw(finestra,y, x, partitaVinta[index]);    /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++;   
      index++;                                          /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
    } while (y<=Y_PLAYGROUND);
    mvwprintw(finestra,25, 52, "WELL DONE! ALL DENS REACHED");
    box(finestra, 0, 0);
    wrefresh(finestra);

  }
  else if(strcmp(sfondo, "sconfitta")==0){
    y=10; x=38;
    do{
      mvwprintw(finestra,y, x, gameOver[index]);    /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++; 
      index++;                                           /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
    } while (y<=Y_PLAYGROUND); 
    mvwprintw(finestra,25, 49, "LIFE POINTS FINISHED! TRY AGAIN");
    box(finestra, 0, 0);
    wrefresh(finestra);
  }  
  else if(strcmp(sfondo, "ranaMorta")==0){
    y=10; x=37;
    do{
      mvwprintw(finestra,y, x, ranaMorta[index]);    /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++; 
      index++;                                           /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
    } while (y<=Y_PLAYGROUND); 
    box(finestra, 0, 0);
    wrefresh(finestra);
  }  
  else if(strcmp(sfondo, "tempoScaduto")==0){
    y=10; x=35;
    do{
      mvwprintw(finestra,y, x, tempoScaduto[index]);    /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++; 
      index++;                                           /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
    } while (y<=Y_PLAYGROUND); 
    box(finestra, 0, 0);
    wrefresh(finestra);
  }  
  else if(strcmp(sfondo, "tanaChiusa")==0){
    y=10; x=43;
    do{
      mvwprintw(finestra,y, x, tanaChiusa[index]);    /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++; 
      index++;                                           /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
    } while (y<=Y_PLAYGROUND); 
    box(finestra, 0, 0);
    wrefresh(finestra);
  }  

}


/**
 * @brief STAMPA INFORMAZIONI DI GIOCO SULLA FINESTRA RICEVUTA COME PARAMETRO
 * 
 * @param finestra FINESTRA SULLA QUALE STAMPARE LE INFORMAZIONI DI GIOCO
 * @param playerInfo STRUTTURA DATI CONTENENTE LE INFORMAZIONI DI GIOCO
 */
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo){

// Pulisce lo spazio sulla finestra
for (int y = 1; y <= 3; y++) {
    for (int x = 1; x <= X_PLAYGROUND; x++) {
        mvwprintw(finestra, y, x, " ");
    }
}

// Stampa la barra di avanzamento del tempo
mvwprintw(finestra, 3, 14, "[");
int num_caratteri = (int)((playerInfo.tempoResiduo / 10000) * 115 / TEMPO_MANCHE);
for (int i = 0; i < num_caratteri; i++) {
    wattron(finestra, A_REVERSE);
    mvwprintw(finestra, 3, 15 + i, " ");
    wattroff(finestra, A_REVERSE);
}
for (int i = num_caratteri; i < 115; i++) {
    mvwprintw(finestra, 3, 15 + i, " ");
}
mvwprintw(finestra, 3, 130, "]");

// Stampa le vite rimanenti
if (playerInfo.vite != 0) {
    mvwprintw(finestra, 1, X_PLAYGROUND - ((LUNGHEZZA_VITA + 1) * playerInfo.vite) - 2, "|");
    for (int index = 0, x = X_PLAYGROUND - ((LUNGHEZZA_VITA + 1) * playerInfo.vite); index < playerInfo.vite; index++, x += LUNGHEZZA_VITA + 1) {
        mvwprintw(finestra, 1, x, vita);
    }
}

// Stampa il numero di tane rimaste
mvwprintw(finestra, 1, 1, "[%d TANE RIMASTE]", playerInfo.taneRimaste - 1);
// Stampa il punteggio
mvwprintw(finestra, 1, X_PLAYGROUND / 2 - 5, "[SCORE: %d]", playerInfo.punteggio * 1000);
// Stampa il tempo residuo
mvwprintw(finestra, 3, 1, "[TIME: %ds]", playerInfo.tempoResiduo / 10000);
}

/**
 * @brief PROCEDURA CHE DATE COORDINATE, FINESTRA E NOME DELLA SPRITE, STAMPA LA SPRITE SULLA FINESTRA.
 * 
 * @param finestra FINESTRA SULLA QUALE STAMPARE LA SPRITE
 * @param entita STRUTTURA DATI CHE RAPPRESENTA L'ENTITA' A CUI LA SPRITE SI RIFERISCE
 */
void stampaSprite(WINDOW* finestra, struct posizione entita){

    int y = entita.y, x = entita.x;  // Coordinate dell'entità

    // Stampa la sprite corrispondente all'ID dell'oggetto
    switch (entita.idOggetto) {
        case ID_RANA:
            mvwprintw(finestra, y, x, "\\o o/");
            mvwprintw(finestra, y+1, x, "(###)");
            mvwprintw(finestra, y+2, x, "^   ^");
            break;
        case ID_BUONO_DX:
            mvwprintw(finestra, y, x, " \\     \\       ");
            mvwprintw(finestra, y+1, x, "-(OOOOOO)=(0)::");
            mvwprintw(finestra, y+2, x, " /     /       ");
            break;
        case ID_BUONO_SX:
            mvwprintw(finestra, y, x, "       /     / ");
            mvwprintw(finestra, y+1, x, "::(0)=(OOOOOO)-");
            mvwprintw(finestra, y+2, x, "       \\     \\ ");
            break;
        case ID_NEMICO_DX:
            mvwprintw(finestra, y, x, " \\     \\       ");
            mvwprintw(finestra, y+1, x, "-{XXXXXX}=[+]::");
            mvwprintw(finestra, y+2, x, " /     /       ");
            break;
        case ID_NEMICO_SX:
            mvwprintw(finestra, y, x, "       /     / ");
            mvwprintw(finestra, y+1, x, "::[+]={XXXXXX}-");
            mvwprintw(finestra, y+2, x, "       \\     \\");
            break;
        case ID_PROIETTILE_RANA:
        case ID_PROIETTILE_PIANTA_1 ... ID_PROIETTILE_PIANTA_3:
            mvwprintw(finestra, y, x, "o");
            break;
        case ID_PIANTA_1 ... ID_PIANTA_3:
            mvwprintw(finestra, y, x, "  $  ");
            break;
        case ID_SPAZIO_VUOTO:
            mvwprintw(finestra, y, x, "               ");
            mvwprintw(finestra, y+1, x, "               ");
            mvwprintw(finestra, y+2, x, "               ");
            break;
        default:
            break;
    }
}
  

/**
 * @brief 
 * 
 */
void graficaFineManche(WINDOW* infoWin, WINDOW* gameBox, struct gameInfo playerInfo){
  
  clear();
  refresh(); 

  if(playerInfo.segnaliManche.ranaMorta==true){
    stampaInfo(infoWin, playerInfo);
    stampaSfondo(gameBox, "ranaMorta", NULL);    //"HAI PERSO UNA VITA" OPPYURE "TANA X CHIUSA"
  }
  else if(playerInfo.segnaliManche.tempoScaduto==true){
    stampaInfo(infoWin, playerInfo);
    stampaSfondo(gameBox, "tempoScaduto", NULL);    //"HAI PERSO UNA VITA" OPPYURE "TANA X CHIUSA"
  }
  else if(playerInfo.segnaliManche.tanaChiusa==true){
    stampaInfo(infoWin, playerInfo);
    stampaSfondo(gameBox, "tanaChiusa", NULL);    //"HAI PERSO UNA VITA" OPPYURE "TANA X CHIUSA"
  }
  napms(700);
}


/**
 * @brief 
 * 
 * @param finestra 
 * @param playerInfo 
 * @return * void 
 */
void graficaFinePartita(WINDOW* finestra, struct gameInfo playerInfo){

  clear();
  refresh();

  if(playerInfo.vite==0)
    stampaSfondo(finestra, "sconfitta", NULL);
  else
    stampaSfondo(finestra, "vittoria", NULL);

  mvwprintw(finestra,27, 56, "TOTAL SCORE: %d", playerInfo.punteggio*1000);
  wrefresh(finestra);
  napms(3000);

}
    

/**
 * @brief 
 * 
 */
void gameColors(){
  start_color();
  //testo rosso su sfondo nero
  init_pair(1, COLOR_RED, COLOR_BLACK);
}


/*---------------INIZIALIZZAZIONE DELLE SPRITE---------------*/

char vita[LUNGHEZZA_VITA]= "<3";                                                 
                                                                                                                              

char benvenuto[Y_PLAYGROUND][X_PLAYGROUND]={    " _____   ____     ___     ____    ____   _____   ____",
                                                "|  ___| |  _ \\   / _ \\   / ___|  / ___| | ____| |  _ \\",
                                                "| |_    | |_) | | | | | | |  _  | |  _  |  _|   | |_) |",
                                                "|  _|   |  _ <  | |_| | | |_| | | |_| | | |___  |  _ <",
                                                "|_|     |_| \\_\\  \\___/   \\____|  \\____| |_____| |_| \\_\\",
                                                " ",//9
                                                "                        _   _",//10
                                                "                       (.)_(.)",//11                                                  
                                                "                    _ (   _   ) _",//12
                                                "                   / \\/`-----'\\/ \\",//13
                                                "                 __\\ ( (     ) ) /__",//14
                                                "                 )   /\\ \\._./ /\\   (",//15
                                                "                  )_/ /|\\   /|\\ \\_(",//16
                                            };





char partitaVinta[Y_PLAYGROUND][X_PLAYGROUND]={ 

                                                "__   _____  _   _  __        _____ _   _ _",
                                                "\\ \\ / / _ \\| | | | \\ \\      / /_ _| \\ | | |",
                                                " \\ V / | | | | | |  \\ \\ /\\ / / | ||  \\| | |",
                                                "  | || |_| | |_| |   \\ V  V /  | || |\\  |_|",
                                                "  |_| \\___/ \\___/     \\_/\\_/  |___|_| \\_(_)",
                                                " ",//9  
                                                "                  _   _",//10
                                                "                 (.)_(.)",//11                                                  
                                                "              _ (   _   ) _",//12
                                                "             / \\/`-----'\\/ \\",//13
                                                "           __\\ ( (     ) ) /__",//14
                                                "           )   /\\ \\._./ /\\   (",//15
                                                "            )_/ /|\\   /|\\ \\_(",//16
                                            };
       

char gameOver[Y_PLAYGROUND][X_PLAYGROUND]= {
                                                "  ____    _    __  __ _____    _____     _______ ____  ",
                                                " / ___|  / \\  |  \\/  | ____|  / _ \\ \\   / / ____|  _ \\ ",
                                                "| |  _  / _ \\ | |\\/| |  _|   | | | \\ \\ / /|  _| | |_) |",
                                                "| |_| |/ ___ \\| |  | | |___  | |_| |\\ V / | |___|  _ < ",
                                                " \\____/_/   \\_\\_|  |_|_____|  \\___/  \\_/  |_____|_| \\_\\",
                                                " ",//9  
                                                "                        _   _",//10
                                                "                       (-)_(-)",//11                                                  
                                                "                    _ ( .---. ) _",//12
                                                "                   / \\/`-----'\\/ \\",//13
                                                "                 __\\ ( (     ) ) /__",//14
                                                "                 )   /\\ \\._./ /\\   (",//15
                                                "                  )_/ /|\\   /|\\ \\_(",//16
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

