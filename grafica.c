#include "frogger_lib.h"


/* INIZIALIZZAZIONE VARIABILI TEMPORANEE UTILIZZATE NELLA FUNZIONE "animazioneRana()"*/
int tempX=START_X_RANA, tempY=START_Y_RANA;


/**
 * @brief UTILIZZA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA
 *        PER STAMPARE LE DIVERSE SPRITE CORRISPONDENTI SULLA FINESTRA
 * 
 * @param finesta FINESTRA SULLA QUALE STAMPARE LA SPRITE
 * @param posizioni_entita VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA
 */
void stampaEntita(WINDOW* finestra, struct posizione posizioni_entita[NUMERO_ENTITA]){
  
  animazioneRana(&posizioni_entita[0]);                       /*CAMBIA "posizioni_entita[0].idOggetto" SE CORRISPONDE A RANA CHE EFFETTUA MOVIMENTI ORIZZONTALI*/

  for (int index = NUMERO_ENTITA-1; index >= 0; index--)
    stampaSprite(finestra, posizioni_entita[index]);          /*STAMPA SPRITE SELEZIONATA ("posizioni_entita[index].idOggetto") SULL'AREA DI GIOCO*/
}


/**
 * @brief MODIFICA L'ID DELL'OGGETTO NEL CASO CORRISPONDA ALL'ENTITA RANA, PRIMA CHE ESSO
 *        VENGA PRESO COME PARAMETRO DALLA FUNZIONE "stampaSprite()".
 *        LA MODIFICA DI TALE ID SI VERIFICA NEL CASO SI RILEVINO SPOSTAMENTI LATERALI AFFINCHE'
 *        SI UTILIZZINO DUE SPRITE DIFFERENTI PER IL MOVIMENTO A DESRRA/SINISTRA DELLA RANA
 *        (DISCERNIMENTO DELLA SPRITE DA UTILIZZARE EFFETTUATO DA "stampaSprite()" ATTRAVERSO IL PARAMENTRO "idOggetto")
 * 
 * @param rana STRUTTURA DATI CHE RAPPRESENTA L'ENTITA RANA
 */
void animazioneRana(struct posizione *rana){

  /* SI VERIFICA CHE LA STRUTTURA DATI RAPPRESENTI EFFETTIVAMENTE L'ENTITA RANA*/
  if(strcmp(rana->idOggetto, "ranaFerma")==0){
    if(rana->x > tempX)
      strcpy(rana->idOggetto, "ranaSaltoDx");/*SPOSTAMENTO A DESTRA, SI PONE UN ID CHE CORRISPONDE ALLA SPRITE CON RANA RIVOLTA A DESTRA*/
     

    else if(rana->x < tempX)
      strcpy(rana->idOggetto, "ranaSaltoSx");      /*SPOSTAMENTO A SINISTRA, SI PONE UN ID CHE CORRISPONDE ALLA SPRITE CON RANA RIVOLTA A SINISTRA*/
  }

  tempX=rana->x;                          /*AGGIORNAMENTO DELLE VARIABILI TEMPORANE PER CONFRONTARE SPOSTAMENTI FUTURI*/
  tempY=rana->y;    
}


/**
 * @brief STAMPA LA SPRITE CORRISPONDENTE  FINESTRA RICEVUTA COME PARAMETRO
 * 
 * @param finestra FINESTRA SULLA QUALE STAMPARE LA SPRITE
 * @param sfondo FINESTRA SULLA QUALE STAMPARE LA SPRITE
 */
void stampaSfondo(WINDOW* finestra, char *sfondo){        
  int y=1, x=1;                                       /*COORDINATE PER STAMPA SU FINESTA*/    
  
  if(strcmp(sfondo, "areaGioco")==0){

    for (int y= 1; y <= Y_PLAYGROUND; y++)
    {
      for (int x = 1; x <= X_PLAYGROUND; x++)
      {
        if(y==35 || y== 10)
          mvwprintw(finestra,y, x, "_");
        else
          mvwprintw(finestra,y, x, " ");
      }

      if(y==1){
        for (int x = 1; x <= X_PLAYGROUND; x++)
        {
          if((x>=10 && x<22) || (x>=35 && x<47) || (x>=60 && x<72) || (x>=85 && x<97) || (x>=110 && x< 122))
            mvwprintw(finestra,y, x, "_");
        }
      }
      if(y>1 && y<5){
        for (int x = 1; x <= X_PLAYGROUND; x++)
        {
          if(x==10 || x==21 || x==35 || x==46 || x==60 || x==71 || x==85 || x==96 || x==110 || x==121)
            mvwprintw(finestra,y, x, "|");
          else
            mvwprintw(finestra,y, x, " ");
        }        
      }

      if(y==4){
        for (int x = 1; x <= X_PLAYGROUND; x++)
        {
          if((x<10) || (x>=22 && x<35) || (x>=47 && x<60) || (x>=72 && x<85) || (x>=97 && x<110) || (x>=122 && x<=130))
            mvwprintw(finestra,y, x, "_");
          if((x>=11 && x<21) || (x>=36 && x<46) || (x>=61 && x<71) || (x>=86 && x<96) || (x>=111 && x< 121))
            mvwprintw(finestra,y, x, " ");
        }
      }

      if(y==24){
        for (int x = 1; x <= X_PLAYGROUND; x+=5)
        {
          mvwprintw(finestra,y, x, "....1");
        }
      }
      
      mvwprintw(finestra,y, X_PLAYGROUND+1, "\n");
    }
    


                     /*ITERAZIONE FINO AD ESAURIMENTO COORDINATE DELLA FINESTRA*/
  }
  else if(strcmp(sfondo, "benvenuto")==0){
    do{
      mvwprintw(finestra,y, x, benvenuto[y-1]);       /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++;                                            /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
    } while (y<=Y_PLAYGROUND); 
    box(finestra, 0, 0);
    wrefresh(finestra);
  }
  else if(strcmp(sfondo, "vittoria")==0){
    do{
      mvwprintw(finestra,y, x, partitaVinta[y-1]);    /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++;                                            /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
    } while (y<=Y_PLAYGROUND);
    box(finestra, 0, 0);
    wrefresh(finestra);
  }
  else if(strcmp(sfondo, "sconfitta")==0){
    do{
      mvwprintw(finestra,y, x, partitaPersa[y-1]);    /*STAMPA LA RIGA Y-1 DELLA SPRITE ALLE COORDINATE SPECIFICATE*/
      mvwprintw(finestra,y, x+X_PLAYGROUND,"\n");     /*STAMPA CARATTERE NEW LINE*/
      y++;                                            /*INCREMENTO ALLA RIGA SUCCESSIVA DELLO SCHERMO E QUINDI SPRITE*/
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


    /*STAMPA PROGRESS BAR RELATIVA AL TEMPO RESIDUO*/
    mvwprintw(finestra, 1, 1, "[");
    for (int index = 0, x=2; index < playerInfo.tempoResiduo/2; index++, x++)
      mvwprintw(finestra, 1, x, "#");
    mvwprintw(finestra, 1, 32, "]------");

    /*STAMPA UNA COLONNA DI CARATTERI SEPARATORI*/
    for (int y = 1; y < 4; y++)
      mvwprintw(finestra, y, X_PLAYGROUND-13,"|");

    /*STAMPA SPRITE VITE PER UN NUMERO PARI ALLE VITE RIMASTE*/
    for (int index = 0, x=X_PLAYGROUND-11; index < playerInfo.vite; index++, x+=LUNGHEZZA_VITA+1)
      mvwprintw(finestra, 1, x, vita);
    
    /*STAMPA VALORE EFFETTIVO DEL TEMPO RESIDUO, MANCHE, E PUNTI*/
    mvwprintw(finestra, 2, 1,"[TIME: %2.1fs]-------------------------", playerInfo.tempoResiduo);          
    mvwprintw(finestra, 3, 1,"-------------[%d^ MANCHE]---[POINTS: ]-", playerInfo.manche);
    mvwprintw(finestra, 3, X_PLAYGROUND-11,"+%d", playerInfo.bonusPoints);
    mvwprintw(finestra, 3, X_PLAYGROUND-5,"%d", playerInfo.punteggio);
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

  //VIENE COMMENTATO SOLO IL PRIMO CASO, SONO PRESENTI 9 SPRITE CIASCUNA IDENTIFICATA DA UNA STRINGA DIFFERENTE

  if(strcmp(entita.idOggetto, "ranaFerma") == 0){     /*SI IDENTIFICA L'ID DELL'ENTITA' DA STAMPARE*/
    char *riga1="\\o o/",                              /*LE VARIE PARTI DELLA SPRITER VENGONO ALLOCATE E DEFINITE SU STRINGHE DIVERSE*/
         *riga2="(###)", 
         *riga3="^   ^";

    mvwprintw(finestra, y, x, riga1);                 /*VIENE STAMPATA OGNI STRINGA IN CORRISPONDENZA DELLA RIGA DELLA FINESTRA*/
    mvwprintw(finestra, y+1, x, riga2);               /*LA STAMPA AVVIENE IN FUNZIONE DELLE COORDINATE DELL'ENTITA*/
    mvwprintw(finestra, y+2, x, riga3);
  }
  else if (strcmp(entita.idOggetto, "ranaSaltoDx") == 0){
    char *riga1="  /0)", 
         *riga2="(  )\\", 
         *riga3="/ /  ";

    mvwprintw(finestra, y, x, riga1);
    mvwprintw(finestra, y+1, x, riga2);
    mvwprintw(finestra, y+2, x, riga3);
  }
  else if(strcmp(entita.idOggetto, "ranaSaltoSx") == 0){
    char *riga1="(0\\  ", 
         *riga2="/(  )", 
         *riga3="  \\ \\";

    mvwprintw(finestra, y, x, riga1);
    mvwprintw(finestra, y+1, x, riga2);
    mvwprintw(finestra, y+2, x, riga3);
  }
  else if (strcmp(entita.idOggetto, "pianta-1") == 0 || strcmp(entita.idOggetto, "pianta-2") == 0 || strcmp(entita.idOggetto, "pianta-3") == 0){
    mvwprintw(finestra, y, x, "  $  ");
  }
  else if (strcmp(entita.idOggetto, "proiettile-rana") == 0 || strcmp(entita.idOggetto, "proiettile-pianta-1") == 0 || strcmp(entita.idOggetto, "proiettile-pianta-2") == 0 || strcmp(entita.idOggetto, "proiettile-pianta-3") == 0){  
    mvwprintw(finestra, y, x, "o");
  }
  else if (strcmp(entita.idOggetto, "buonoDx") == 0){

    char *riga1=" \\     \\       ", 
         *riga2="-(OOOOOO)=(0)::", 
         *riga3=" /     /       ";

    mvwprintw(finestra, y, x, riga1);
    mvwprintw(finestra, y+1, x, riga2);
    mvwprintw(finestra, y+2, x, riga3);
  }
  else if (strcmp(entita.idOggetto, "buonoSx") == 0){
    char *riga1="       /     / ", 
         *riga2="::(0)=(OOOOOO)-", 
         *riga3="       \\     \\ ";

    mvwprintw(finestra, y, x, riga1);
    mvwprintw(finestra, y+1, x, riga2);
    mvwprintw(finestra, y+2, x, riga3);
  }
  else if (strcmp(entita.idOggetto, "cattivoDx") == 0){

    char *riga1=" \\     \\       ", 
         *riga2="-{XXXXXX}=[+]::", 
         *riga3=" /     /       ";

    mvwprintw(finestra, y, x, riga1);
    mvwprintw(finestra, y+1, x, riga2);
    mvwprintw(finestra, y+2, x, riga3);
  }
  else if (strcmp(entita.idOggetto, "cattivoSx") == 0){
    char *riga1="       /     / ", 
         *riga2="::[+]={XXXXXX}-", 
         *riga3="       \\     \\";

    mvwprintw(finestra, y, x, riga1);
    mvwprintw(finestra, y+1, x, riga2);
    mvwprintw(finestra, y+2, x, riga3);
  }
  else if (strcmp(entita.idOggetto, "vuoto-coccodrillo") == 0){
    char *riga1="            ", 
         *riga2="            ", 
         *riga3="            ";

    mvwprintw(finestra, y, x, riga1);
    mvwprintw(finestra, y+1, x, riga2);
    mvwprintw(finestra, y+2, x, riga3);
  }
}
    

/*---------------INIZIALIZZAZIONE DELLE SPRITE---------------*/

char vita[LUNGHEZZA_VITA]= "<3";                                                 

char playGround[Y_PLAYGROUND][X_PLAYGROUND]={   "     ______      ______      ______      ______      ______                                                                     ",//0
                                                "    |      |    |      |    |      |    |      |    |      |                                                                    ",//1
                                                "    |      |    |      |    |      |    |      |    |      |                                                                    ",//2
                                                "____|      |____|      |____|      |____|      |____|      |____                                                                ",//3
                                                "                                                                                                                                ",//4
                                                "                                                                                                                                ",//5
                                                "                                                                                                                                ",//6
                                                "                                                                                                                                ",//7
                                                "                                                                                                                                ",//8
                                                "________________________________________________________________________________________________________________________________",//9
                                                "                                                                                                                                ",//10
                                                "                                                                                                                                ",//11
                                                "                                                                                                                                ",//12
                                                "                                                                                                                                ",//13
                                                "                                                                                                                                ",//14                                                  
                                                "                                                                                                                                ",//15
                                                "                                                                                                                                ",//16
                                                "                                                                                                                                ",//17
                                                "                                                                                                                                ",//18
                                                "                                                                                                                                ",//19
                                                "                                                                                                                                ",//20
                                                "                                                                                                                                ",//21
                                                "                                                                                                                                ",//22
                                                "...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1...1",//23
                                                "                                                                                                                                ",//24
                                                "                                                                                                                                ",//25
                                                "                                                                                                                                ",//26
                                                "                                                                                                                                ",//27
                                                "                                                                                                                                ",//28
                                                "                                                                                                                                ",//29
                                                "                                                                                                                                ",//30
                                                "                                                                                                                                ",//31
                                                "                                                                                                                                ",//32
                                                "                                                                                                                                ",//33
                                                "________________________________________________________________________________________________________________________________",//34
                                                "                                                                                                                                ",//35
                                                "                                                                                                                                " //36
                                                
                                            };



char benvenuto[Y_PLAYGROUND][X_PLAYGROUND]={    "                                                                ",//0             
                                                "                                                                ",//1
                                                "                                                                ",//2
                                                "              _____                                             ",//3
                                                "             |  ___| __ ___   __ _  __ _  ___ _ __              ",//4
                                                "             | |_ | '__/ _ \\ / _` |/ _` |/ _ \\ '__|             ",//5
                                                "             |  _|| | | (_) | (_| | (_| |  __/ |                ",//6
                                                "             |_|  |_|  \\___/ \\__, |\\__, |\\___|_|                ",//7
                                                "                             |___/ |___/                        ",//8
                                                "                                                                ",//9
                                                "                             _   _                             ",//10
                                                "                            (.)_(.)                             ",//11                                                  
                                                "                         _ (   _   ) _                          ",//12
                                                "                        / \\/`-----'\\/ \\                         ",//13
                                                "                      __\\ ( (     ) ) /__                       ",//14
                                                "                      )   /\\ \\._./ /\\   (                       ",//15
                                                "                       )_/ /|\\   /|\\ \\_(                        ",//16
                                                "                                                                ",//17
                                                "                                                                ",//18
                                                "                                                                ",//19
                                                "                PRESS <SPACE> TO START A NEW GAME               ",//20
                                                "                                                                ",//21
                                                "                        PRESS <Q> TO QUIT                       ",//22
                                                "                                                                ",//23
                                                "                                                                ",//24
                                                "                                                                ",//25
                                                "                                                                ",//26
                                                "                                                                ",//27
                                                "                                                                ",//28
                                                "                                                                ",//29
                                                "                                                                ",//30
                                                "                                                                ",//31
                                                "                                                                ",//32
                                                "                                                                ",//33
                                                "                                                                ",//34
                                                "                                                                ",//35
                                                "                                                                " //36
                                            };



char partitaVinta[Y_PLAYGROUND][X_PLAYGROUND]={ "                                                    ",//0
                                                "                                                    ",//1
                                                "                                                    ",//2
                                                "     __   __           __        ___         _      ",//3
                                                "     \\ \\ / /__  _   _  \\ \\      / (_)_ __   | |     ",//4
                                                "      \\ V / _ \\| | | |  \\ \\ /\\ / /| | '_ \\  | |     ",//5
                                                "       | | (_) | |_| |   \\ V  V / | | | | | |_|     ",//6
                                                "       |_|\\___/ \\__,_|    \\_/\\_/  |_|_| |_| (_)     ",//7
                                                "                                                    ",//8
                                                "                                                    ",//9
                                                "                       _   _                        ",//10
                                                "                      (.)_(.)                       ",//11                                                  
                                                "                   _ (   _   ) _                    ",//12
                                                "                  / \\/`-----'\\/ \\                   ",//13
                                                "                __\\ ( (     ) ) /__                 ",//14
                                                "                )   /\\ \\._./ /\\   (                 ",//15
                                                "                 )_/ /|\\   /|\\ \\_(                  ",//16
                                                "                                                    ",//17
                                                "                                                    ",//18
                                                "                                                    ",//19
                                                "                                                    ",//20
                                                "                                                    ",//21
                                                "                                                    ",//22
                                                "                                                    ",//23
                                                "                                                    ",//24
                                                "                                                    ",//25
                                                "                                                    ",//26
                                                "                                                    ",//27
                                                "                                                    ",//28
                                                "                                                    ",//29
                                                "                                                    ",//30
                                                "                                                    ",//31
                                                "                                                    ",//32
                                                "                                                    ",//33
                                                "                                                                ",//34
                                                "                                                                ",//35
                                                "                                                                " //36
                                            };



char partitaPersa[Y_PLAYGROUND][X_PLAYGROUND]={ "                                                    ",//0
                                                "                                                    ",//1
                                                "                                                    ",//2
                                                "              ____                                  ",//3
                                                "             / ___| __ _ _ __ ___   ___             ",//4
                                                "            | |  _ / _` | '_ ` _ \\ / _ \\            ",//5
                                                "            | |_| | (_| | | | | | |  __/            ",//6
                                                "             \\____|\\__,_|_| |_| |_|\\___|            ",//7
                                                "                                                    ",//8
                                                "                  ___                               ",//9
                                                "                 / _ \\__   _____ _ __               ",//10                                                  
                                                "                | | | \\ \\ / / _ \\ '__|              ",//11
                                                "                | |_| |\\ V /  __/ |                 ",//12
                                                "                 \\___/  \\_/ \\___|_|                 ",//13
                                                "                                                    ",//14
                                                "                                                    ",//15
                                                "                                                    ",//16
                                                "                                                    ",//17
                                                "                                                    ",//18
                                                "                                                    ",//19
                                                "                                                    ",//20
                                                "                                                    ",//21
                                                "                                                    ",//22
                                                "                                                    ",//23
                                                "                                                    ",//24
                                                "                                                    ",//25
                                                "                                                    ",//26
                                                "                                                    ",//27
                                                "                                                    ",//28
                                                "                                                    ",//29
                                                "                                                    ",//30
                                                "                                                    ",//31
                                                "                                                    ",//32
                                                "                                                    ",//33
                                                "                                                                ",//34
                                                "                                                                ",//35
                                                "                                                                " //36
                                            };         



char gameOver[Y_PLAYGROUND][X_PLAYGROUND]= {"  ____                          ___                 ",
                                            " / ___| __ _ _ __ ___   ___    / _ \\__   _____ _ __ ",
                                            "| |  _ / _` | '_ ` _ \\ / _ \\ | | | \\ \\ / / _ \\ '__|",
                                            "| |_| | (_| | | | | | |  __/ | |_| |\\ V /  __/ |   ",
                                            " \\____|\\__,_|_| |_| |_|\\___|  \\___/  \\_/ \\___|_|   "
                                            };
