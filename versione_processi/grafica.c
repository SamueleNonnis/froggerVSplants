#include "frogger_lib.h"

/**
 * @brief STAMPA L'AREA DI GIOCO E ALTRE SCHERMATE
 * 
 * @param finestra    PUNTATORE FINESTRA PER STAMPA AREA DI GIOCO O SCHERMATE DI GIOCO
 * @param sfondo      PUNTATORE PER PASSAGGIO ID SFONDO
 * @param schemaTane  SCHEMA PER TENERE TRACCIA DI QUALI TANE DEVONO ESSERE CHIUSE
 */
void stampaSfondo(WINDOW* finestra, char *sfondo, int schemaTane[5]){        
  
  int index=0, y=0, x=0;                        //INDICI E COORDINATE PER DISEGNARE LE SPRITE SULLO SCHERMO

  //PULIZIA FINESTRA                              
  for (y= 1; y <= Y_PLAYGROUND; y++)            
    for (x = 1; x <= X_PLAYGROUND; x++)
      mvwprintw(finestra,y, x, " ");            

  //STAMPA LA SPRITE PER L'AREA DI GIOCO
  if(strcmp(sfondo, "playGround")==0){        
    for (y=1; y <= Y_PLAYGROUND; y++){
      for (x = 0; x <= X_PLAYGROUND; x++){
        mvwprintw(finestra,y, x, " ");

        if(y==1){
          wattron(finestra, COLOR_PAIR(7));
          if((x>=10 && x<22) || (x>=35 && x<47) || (x>=60 && x<72) || (x>=85 && x<97) || (x>=110 && x< 122))
            mvwprintw(finestra,y, x, "_");
          else 
            mvwprintw(finestra,y, x, " ");
          wattroff(finestra, COLOR_PAIR(7));
        }
        else if(y>1 && y<5){
          wattron(finestra, COLOR_PAIR(7));
          mvwprintw(finestra,y, x, " ");

          if((x==10 || x==21 || x==35 || x==46 || x==60 || x==71 || x==85 || x==96 || x==110 || x==121))
            mvwprintw(finestra,y, x, "|");
          else if((x>10 && x<21) || (x>35 && x<46) || (x>60 && x<71) || (x>85 && x<96) || (x>110 && x<121)){
            wattron(finestra, COLOR_PAIR(1) | A_REVERSE);
            mvwprintw(finestra,y, x, " ");
            wattroff(finestra, COLOR_PAIR(1) | A_REVERSE);
          }
          wattroff(finestra, COLOR_PAIR(7));
        }
        else if(y==4 && ((x<10) || (x>=22 && x<35) || (x>=47 && x<60) || (x>=72 && x<85) || (x>=97 && x<110) || (x>=122 && x<=130))){
          wattron(finestra, COLOR_PAIR(7));
          mvwprintw(finestra,y, x, "_");
          wattroff(finestra, COLOR_PAIR(7));
        }
        else if(y>4 && y<10){
          wattron(finestra, COLOR_PAIR(1) | A_REVERSE);
          mvwprintw(finestra,y, x, " ");
          wattroff(finestra, COLOR_PAIR(1) | A_REVERSE);
        }
        else if(y==10){
          wattron(finestra, COLOR_PAIR(1) | A_REVERSE);
          mvwprintw(finestra,y, x, "_");
          wattroff(finestra, COLOR_PAIR(1) | A_REVERSE);
        }
        //else if(y==24 && x%5==0){mvwprintw(finestra,y, x, "#");} //PER DEBUG
        else if(y==34){
          wattron(finestra, COLOR_PAIR(0));
          mvwprintw(finestra,y, x, "_");
          wattroff(finestra, COLOR_PAIR(0));
        }
        else if(y<35 && y>10){
          wattron(finestra, COLOR_PAIR(4));
        }
        else if(y>=35 && y <= Y_PLAYGROUND){
          wattron(finestra, COLOR_PAIR(1) | A_REVERSE);
          mvwprintw(finestra,y, x, " ");
          wattroff(finestra, COLOR_PAIR(1) | A_REVERSE);
        }
      }
      mvwprintw(finestra,y, X_PLAYGROUND, "\n");
    }

    //CHIUSURA TANE GIA' RAGGIUNTE
    for (x = 11, y=COORDINATA_TANE_Y, index=0; index<5; x+=25, index++){
        if(schemaTane[index]==1){
            char *riga="XXXXXXXXXX";

            mvwprintw(finestra, y, x,  "%s", riga);
            mvwprintw(finestra, y+1, x,  "%s", riga);
            mvwprintw(finestra, y+2, x,  "%s", riga);
        }
    } 
  }
  //STAMPA LA SPRITE PER LA SCHERMATA INIZIALE ALL'APERTURA DEL GIOCO
  else if(strcmp(sfondo, "benvenuto")==0){
    y=10; x=38;

    do{
      mvwprintw(finestra,y, x, "%s", benvenuto[index]);       
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");    
      y++; 
      index++;                                           
    } while (y<=Y_PLAYGROUND); 

    mvwprintw(finestra, 25, 49, "PRESS <SPACE> TO START A NEW GAME");  
    mvwprintw(finestra, 27, 57, "PRESS <Q> TO QUIT");

    box(finestra, 0, 0);
    wrefresh(finestra);

  }
  //STAMPA LA SPRITE PER LA SCHERMATA DI VITTORIA
  else if(strcmp(sfondo, "vittoria")==0){
    y=10; x=44;
    do{
      mvwprintw(finestra,y, x,  "%s", partitaVinta[index]);   
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     
      y++;   
      index++;                                         
    } while (y<=Y_PLAYGROUND);
    mvwprintw(finestra,25, 52, "WELL DONE! ALL DENS REACHED");
    box(finestra, 0, 0);
    wrefresh(finestra);

  }
  //STAMPA LA SPRITE PER LA SCHERMATA DI SCONFITTA
  else if(strcmp(sfondo, "sconfitta")==0){
    y=10; x=38;
    do{
      mvwprintw(finestra,y, x,  "%s", gameOver[index]);    
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     
      y++; 
      index++;                                          
    } while (y<=Y_PLAYGROUND); 
    mvwprintw(finestra,25, 49, "LIFE POINTS FINISHED! TRY AGAIN");
    box(finestra, 0, 0);
    wrefresh(finestra);
  }  
  //STAMPA LA SPRITE PER LA SCHERMATA IN CASO DI MORTE DELLA RANA
  else if(strcmp(sfondo, "ranaMorta")==0){
    y=10; x=37;
    do{
      mvwprintw(finestra,y, x,  "%s", ranaMorta[index]);    
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");    
      y++; 
      index++;                                         
    } while (y<=Y_PLAYGROUND); 
    box(finestra, 0, 0);
    wrefresh(finestra);
  } 
  //STAMPA LA SPRITE PER LA SCHERMATA IN CASO DI TEMPO SCADUTO
  else if(strcmp(sfondo, "tempoScaduto")==0){
    y=10; x=35;
    do{
      mvwprintw(finestra,y, x,  "%s", tempoScaduto[index]);    
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     
      y++; 
      index++;                                           
    } while (y<=Y_PLAYGROUND); 
    box(finestra, 0, 0);
    wrefresh(finestra);
  } 
  //STAMPA LA SPRITE PER LA SCHERMATA IN CASO DI TANA RAGGIUNTA
  else if(strcmp(sfondo, "tanaChiusa")==0){
    y=10; x=43;
    do{
      mvwprintw(finestra,y, x,  "%s", tanaChiusa[index]); 
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");    
      y++; 
      index++;                                          
    } while (y<=Y_PLAYGROUND); 
    box(finestra, 0, 0);
    wrefresh(finestra);
  }
}



/**
 * @brief STAMPA LE INFORMAZIONI DI GIOCO SULLA FINESTRA APPOSITA
 * 
 * @param finestra    PUNTATORE FINESTRA PER STAMPA INFORMAZIONI DI GIOCO
 * @param playerInfo  STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 */
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo){

  //RIPULISCE LA FINESTRA
  for (int y = 1; y <= 3; y++)                                
    for (int x = 1; x <= X_PLAYGROUND; x++) 
      mvwprintw(finestra, y, x, " ");
    
  //STAMPA BARRA DI AVANZAMENTO DEL TEMPO
  mvwprintw(finestra, 3, 14, "[");
  int num_caratteri = (int)((playerInfo.tempoResiduo/ISTANTE) * 115 / TEMPO_MANCHE);
  int colore;
  for (int i = 0; i < num_caratteri; i++) {
    //BARRA DEL TEMPO CAMBIA COLORE MAN MANO CHE SI ESAURISCE IL TEMPO
    if(playerInfo.tempoResiduo/ISTANTE > TEMPO_MANCHE/2) 
      colore=1;
    if((playerInfo.tempoResiduo/ISTANTE <=  TEMPO_MANCHE/2))
      colore=2;
    if(playerInfo.tempoResiduo/ISTANTE <= TEMPO_MANCHE/4)
      colore=3;

    wattron(finestra, COLOR_PAIR(colore));
      wattron(finestra, A_REVERSE);
        mvwprintw(finestra, 3, 15 + i, " ");
      wattroff(finestra, A_REVERSE);
    wattroff(finestra, COLOR_PAIR(colore));
  }
  for (int i = num_caratteri; i < 115; i++)
    mvwprintw(finestra, 3, 15 + i, " ");
  mvwprintw(finestra, 3, 130, "]");

  //STAMPA SPRITE PER MOSTRARE VITE RIMANENTI
  if (playerInfo.vite != 0) {
    mvwprintw(finestra, 1, X_PLAYGROUND - ((LUNGHEZZA_VITA + 1) * playerInfo.vite) - 2, "|");
    for (int index = 0, x = X_PLAYGROUND - ((LUNGHEZZA_VITA + 1) * playerInfo.vite); index < playerInfo.vite; index++, x += LUNGHEZZA_VITA + 1) {
        wattron(finestra,COLOR_PAIR(3));
          mvwprintw(finestra, 1, x,  "%s", vita);
        wattroff(finestra,COLOR_PAIR(3));
    }
  }

  //STAMPA IL NUMERO DI TANE RIMANENTI
  if(playerInfo.taneRimaste-1!=1)
    mvwprintw(finestra, 1, 1, "[%d TANE RIMASTE]", playerInfo.taneRimaste - 1);
  else
    mvwprintw(finestra, 1, 1, "[%d TANA RIMASTA]", playerInfo.taneRimaste - 1);

  //STAMPA IL PUNTEGGIO
  mvwprintw(finestra, 1, X_PLAYGROUND / 2 - 5, "[SCORE: %d]", playerInfo.punteggio);

  //STAMPA IL TEMPO RESIDUO IN SECONDI
  mvwprintw(finestra, 3, 1, "[TIME: %ds]", playerInfo.tempoResiduo/ISTANTE);
}



/**
 * @brief STAMPA UNA SPRITE DI UNA ENTITA DI GIOCO SULLA FINESTRA DI GIOCO
 * 
 * @param finestra  PUNTATORE ALLA FINESTRA DI GIOCO
 * @param entita    STRUTTURA DATI CHE CONTIENE IL TIPO E LE COORDINATE DELL'OGGETTO DA STAMPARE
 */
void stampaSprite(WINDOW* finestra, struct posizione entita){

  //INIZIALIZZAZIONE COORDINATE PER LA STAMPA E VARIABILE PER IL COLORE DELL'OGGETTO
  int y = entita.y, x = entita.x, colore; 

  //STAMPA LA SPRITE CORRISPONDENTE ALL'ID DELL'OGGETTO
  switch (entita.idOggetto) {

    //STAMPA SPRITE RANA
    case ID_RANA:
      if(y>=35 || y<=10)
        colore=1;
      else 
        colore=4;
        wattron(finestra,COLOR_PAIR(colore));
      if(colore==1)
        wattron(finestra, A_REVERSE);
            
        mvwprintw(finestra, y, x,   "\\o o/");
        mvwprintw(finestra, y+1, x, "(###)");
        mvwprintw(finestra, y+2, x, "^   ^");

      if(colore==1)
        wattroff(finestra, A_REVERSE);
        wattroff(finestra,COLOR_PAIR(colore));
      break;

    //STAMPA SPRITE COCCODRILLO BUONO RIVOLTO A DESTRA
    case ID_BUONO_DX:
      wattron(finestra,COLOR_PAIR(4));
      mvwprintw(finestra, y, x,   " \\     \\       ");
      mvwprintw(finestra, y+1, x, "-(OOOOOO)=(0)::");
      mvwprintw(finestra, y+2, x, " /     /       ");
      wattroff(finestra,COLOR_PAIR(4));
      break;

    //STAMPA SPRITE COCCODRILLO BUONO RIVOLTO A SINISTRA
    case ID_BUONO_SX:
      wattron(finestra,COLOR_PAIR(4));
      mvwprintw(finestra, y, x,   "       /     / ");
      mvwprintw(finestra, y+1, x, "::(0)=(OOOOOO)-");
      mvwprintw(finestra, y+2, x, "       \\     \\ ");
      wattroff(finestra,COLOR_PAIR(4));
      break;

    //STAMPA SPRITE COCCODRILLO NEMICO RIVOLTO A DESTRA
    case ID_NEMICO_DX:
      wattron(finestra,COLOR_PAIR(5));
      mvwprintw(finestra, y, x,   " \\     \\       ");
      mvwprintw(finestra, y+1, x, "-{XXXXXX}=[+]::");
      mvwprintw(finestra, y+2, x, " /     /       ");
      wattroff(finestra,COLOR_PAIR(5));
      break;

    //STAMPA SPRITE COCCODRILLO NEMICO RIVOLTO A SINISTRA
    case ID_NEMICO_SX:
      wattron(finestra,COLOR_PAIR(5));
      mvwprintw(finestra, y, x,   "       /     / ");
      mvwprintw(finestra, y+1, x, "::[+]={XXXXXX}-");
      mvwprintw(finestra, y+2, x, "       \\     \\");
      wattroff(finestra,COLOR_PAIR(5));
      break;

    //STAMPA SPRITE PROIETTILE
    case ID_PROIETTILE_RANA:
    case ID_PROIETTILE_PIANTA_1 ... ID_PROIETTILE_PIANTA_3:
      if(y>=35 || y<=10)
        colore=1;
      else 
        colore=4;
        wattron(finestra,COLOR_PAIR(colore));
      if(colore==1)
        wattron(finestra, A_REVERSE);
        mvwprintw(finestra, y, x, "o");
      if(colore==1)
        wattroff(finestra, A_REVERSE);
        wattroff(finestra,COLOR_PAIR(colore));
      break;

    //STAMPA SPRITE PIANTA
    case ID_PIANTA_1 ... ID_PIANTA_3:
      wattron(finestra,COLOR_PAIR(1));
      wattron(finestra,A_REVERSE);
      mvwprintw(finestra, y, x, "  $  ");
      wattroff(finestra,COLOR_PAIR(1));
      wattroff(finestra,A_REVERSE);
      break;

    //STAMPA UNO SPAZIO VUOTO UTILE PER L'EFFETTO DI IMMERSIONE DEL COCCODRILLO
    case ID_SPAZIO_VUOTO:
      wattron(finestra, COLOR_PAIR(4));
      mvwprintw(finestra, y, x, "               ");
      mvwprintw(finestra, y+1, x, "               ");
      mvwprintw(finestra, y+2, x, "               ");
      wattroff(finestra, COLOR_PAIR(4));
      break;

    default:
      break;
  }
}



/**
 * @brief RIPORTA LE FINESTRE ALLA DIMENSIONE INIZIALE QUANDO IL TERMINALE TORNA A CONTENERLE
 *
 * @param infoWin     PUNTATORE FINESTRA PER STAMPA INFORMAZIONI DI GIOCO
 * @param gameBox     PUNTATORE FINESTRA PER STAMPA SPRITE E AREA DI GIOCO
 */
void ripristinaFinestre(WINDOW* infoWin, WINDOW* gameBox){

  if (LINES < MAXY || COLS < MAXX)
    return;
  if (getmaxy(infoWin) == MAXY && getmaxx(infoWin) == MAXX && getmaxy(gameBox) == MAXY-4 && getmaxx(gameBox) == MAXX)
    return;

  /* ncurses does not regrow gameBox after a shrink; clear() wipes what a larger window left behind. */
  if (wresize(infoWin, MAXY, MAXX) == OK && wresize(gameBox, MAXY-4, MAXX) == OK) {
    clear();
    refresh();
  }
}



/**
 * @brief PROCEDURA CHE RACCOGLIE TUTTE LE PROCEDURE CHE SI OCCUPANO DI DISEGNARE OGGETTI O INFORMAZIONI SU SCHERMO
 * 
 * @param infoWin           PUNTATORE FINESTRA PER STAMPA INFORMAZIONI DI GIOCO
 * @param gameBox           PUNTATORE FINESTRA PER STAMPA SPRITE E AREA DI GIOCO
 * @param posizioni_entita  STRUTTURA DATI CHE CONTIENE LE COORDINATE DEGLI OGGETTI CHE SI SPOSTANO SULLO SCHERMO
 * @param playerInfo        STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 */
void aggiornaGrafica(WINDOW* infoWin, WINDOW* gameBox, struct posizione posizioni_entita[NUMERO_ENTITA], struct gameInfo playerInfo){
  ripristinaFinestre(infoWin, gameBox);                       //RIPORTA LE FINESTRE ALLA DIMENSIONE INIZIALE DOPO UN RIDIMENSIONAMENTO
  
  stampaInfo(infoWin, playerInfo);                            //STAMPA INFORMAZIONI DI GIOCO SU FINESTRA ADEGUATA
  box(infoWin, 0, 0);                                         //STAMPA IL BORDO DELLA FINESTRA PER LE INFORMAZIONI DI GIOCO
  wrefresh(infoWin);                                          //AGGIORNA FINESTRA INFORMAZIONI
  stampaSfondo(gameBox, "playGround", playerInfo.schemaTane); //STAMPA SPRITE AREA DI GIOCO SU FINESTRA ADEGUATA
  
  for (int index = NUMERO_ENTITA-1; index >= 0; index--)      
    stampaSprite(gameBox, posizioni_entita[index]);           //STAMPA TUTTI GLI OGGETTI IN MOVIMENTO SULLA MAPPA

  box(gameBox, 0, 0);                                         //STAMPA BORDO DELL'AREA DI GIOCO
  wrefresh(gameBox);                                          //AGGIORNA LA FINESTRA PER L'AREA DI GIOCO
}
  


/**
 * @brief STAMPA UNA SCHERMATA CHE INDICA IL MOTIVO DELLA FINE DELLA MANCHE
 * 
 * @param infoWin     PUNTATORE FINESTRA PER STAMPA INFORMAZIONI DI GIOCO
 * @param gameBox     PUNTATORE FINESTRA PER STAMPA SPRITE E AREA DI GIOCO
 * @param playerInfo  STRUTTURA CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 */
void graficaFineManche(WINDOW* infoWin, WINDOW* gameBox, struct gameInfo playerInfo){
  
  clear();                                        //RIPULISCE LO LA FINESTRA
  refresh();                                      //REFRESH
  ripristinaFinestre(infoWin, gameBox);           //RIPORTA LE FINESTRE ALLA DIMENSIONE INIZIALE DOPO UN RIDIMENSIONAMENTO

  stampaInfo(infoWin, playerInfo);                //STAMPA INFORMAZIONI DI GIOCO
  if(playerInfo.segnaliManche.ranaMorta)
    stampaSfondo(gameBox, "ranaMorta", NULL);     //STAMPA SCHERMATA CHE INDICA LA PERDITA DI UNA VITA
  
  else if(playerInfo.segnaliManche.tempoScaduto)
    stampaSfondo(gameBox, "tempoScaduto", NULL);  //STAMPA SCHERMATA CHE INDICA LA FINE DEL TEMPO CONCESSO PER LA MANCHE
  
  else if(playerInfo.segnaliManche.tanaChiusa)
    stampaSfondo(gameBox, "tanaChiusa", NULL);    //STAMPA SCHERMATA CHE INDICA CHE E' STATA RAGGIUNTA UNA TANA
  
  napms(INTERVALLO_FINE_MANCHE);                  //TIMEOUT PRIMA DI INIZIARE NUOVA MANCHE
}


/**
 * @brief STAMPA SFONDO DI VITTORIA O SCONFITTA AL TERMINE DELLE VITE O AL RAGGIUNGIMENTO DI TUTTE LE TANE
 * 
 * @param finestra    FINESTRA PER STAMPA SCHERMATE
 * @param playerInfo  STRUTTURA CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 */
void graficaFinePartita(WINDOW* finestra, struct gameInfo playerInfo){

  clear();                                                                  //RIPULISCE LO LA FINESTRA
  refresh();                                                                //REFRESH

  if(playerInfo.vite==0)
    stampaSfondo(finestra, "sconfitta", NULL);                              //SCHERMATA DI SCONFITTA SE VITE TERMINATE
  else
    stampaSfondo(finestra, "vittoria", NULL);                               //SCHERMATA DI VITTORIA -> SIAMO A FINE PARTITA PERCHE' TANE ESAURITE

  mvwprintw(finestra,27, 56, "TOTAL SCORE: %d", playerInfo.punteggio);      //STAMPA PUNTEGGIO RAGGIUNTO
  wrefresh(finestra);                                                       //REFRESH FINESTRA
  napms(INTERVALLO_FINE_GIOCO);                                             //TIMEOUT PRIMA DI GENERARE NUOVA SCHERMATA DI BENVENUTO
}
    


/**
 * @brief INIZIALIZZA I COLORI UTILIZZATI DAL PROGRAMMA
 */
void gameColors(){
  start_color();                                    //INIZIALIZZA COLORI NCURSES

  init_color(COLOR_BLACK, 0, 0, 0);                 //DEFINISCE COLORE NERO
  init_color(MARRONE_CUSTOM_COLOR, 300, 150, 60);   //DEFINISCE COLORE MARRONE 

  init_pair(1, COLOR_GREEN, COLOR_BLACK);           //VERDE SU NERO
  init_pair(2, COLOR_YELLOW, COLOR_BLACK);          //GIALLO SU NERO
  init_pair(3, COLOR_RED, COLOR_BLACK);             //ROSSO SU NERO
  init_pair(4, COLOR_BLACK, COLOR_BLUE);            //NERO SU BLU
  init_pair(5, COLOR_RED, COLOR_BLUE);              //ROSSO SU BLU
  init_pair(6, COLOR_GREEN, COLOR_BLUE);            //VERDE SU BLU
  init_pair(7, COLOR_BLACK, MARRONE_CUSTOM_COLOR);  //NERO SU MARRONE
}


/*---------------INIZIALIZZAZIONE DELLE SPRITE---------------*/

//SPRITE VITE DELLA RANA
/* LUNGHEZZA_VITA is the on-screen width of the sprite. The array needs one
   extra byte for the string terminator: without it "%s" reads past the end. */
char vita[LUNGHEZZA_VITA + 1]= "<3";                                                 

//SCHERMATA DI BENVENUTO AD INIZIO GIOCO                                                                                                                   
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

//SCHERMATA DI VINCITA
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
       
//SCHERMATA DI SCONFITTA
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

//SCHERMATA TEMPO ESAURITO
char tempoScaduto[Y_PLAYGROUND][X_PLAYGROUND]={
                                                " _   _                                  _              _ _ ",
                                                "| |_(_)_ __ ___   ___    _____  ___ __ (_)_ __ ___  __| | |",
                                                "| __| | '_ ` _ \\ / _ \\  / _ \\ \\/ / '_ \\| | '__/ _ \\/ _` | |",
                                                "| |_| | | | | | |  __/ |  __/>  <| |_) | | | |  __/ (_| |_|",
                                                " \\__|_|_| |_| |_|\\___|  \\___/_/\\_\\ .__/|_|_|  \\___|\\__,_(_)",
                                                "                                 |_|                       ",
                                              };
                                            
//SCHERMATA RANA MORTA, ANNEGATA, O COLPITA
char ranaMorta[Y_PLAYGROUND][X_PLAYGROUND]={   
                                                "         _     _ _  __                    _       _   ",
                                                "        / |   | (_)/ _| ___   _ __   ___ (_)_ __ | |_ ",
                                                " _____  | |   | | | |_ / _ \\ | '_ \\ / _ \\| | '_ \\| __|",
                                                "|_____| | |   | | |  _|  __/ | |_) | (_) | | | | | |_ ",
                                                "        |_|   |_|_|_|  \\___| |  __/ \\___/|_|_| |_|\\__|",
                                                "                             |_|                     "
                                            };

//SCHERMATA TANA CHIUSA CON SUCCESSO
char tanaChiusa[Y_PLAYGROUND][X_PLAYGROUND]={   
                                                "              _ _       _                  _ ",
                                                "__      _____| | |   __| | ___  _ __   ___| |",
                                                "\\ \\ /\\ / / _ \\ | |  / _` |/ _ \\| '_ \\ / _ \\ |",
                                                " \\ V  V /  __/ | | | (_| | (_) | | | |  __/_|",
                                                "  \\_/\\_/ \\___|_|_|  \\__,_|\\___/|_| |_|\\___(_)",
                                              };