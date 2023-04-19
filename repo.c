/**
 *  produce un movimento casuale della
 *  vespa sullo schermo, comunicando le coordinate al processo padre per la
 *  visualizzazione e il controllo di collisione;
 * 
 * @param filedes  file descriptor della pipe
 */
void vespa(int *filedes){

    struct posizione pos_vespa;                                               
    int maxx, maxy, newx, newy, x, y, dx, dy, indexChX, indexChY, indexGenx, indexGeny, rx, ry;
    
    //!!!!! ATTENZIONE AI BORDI
    getmaxyx(stdscr, maxy, maxx);       
    dx=1;
    dy=1;                                     
    x=rand()%(maxx-1);
    y=rand()%(maxy-4);                       
    indexChX=0; 
    indexChY=0; 
    indexGenx=0; 
    indexGeny=0;
    rx=rand()%15; 
    ry=rand()%15;

    pos_vespa.c='^';                                            /* inizializzo la struttura dati guardia e le sue coordinate*/
    pos_vespa.y=y;
    pos_vespa.x=x; 
    
    close(filedes[0]);                                          /* chiusura del descrittore di lettura */
    write(filedes[1],&pos_vespa,sizeof(pos_vespa));             /* scrivo sulla pipe le coordinate iniziali*/

    while(1) {
            //!!!!! ATTENZIONE AI BORDI
      getmaxyx(stdscr, maxy, maxx);
	      
      newx = x + dx;  
		  newy = y + dy;	

		  //Inverte la   direzione del movimento orizzontale toccando il bordo 
      //oppure al raggiungimento del valore rx da parte di indexChX*/ 
		  if(newx >= maxx-1 || newx <= 0 || indexChX == rx){
			  dx*=-1;           //inverte direzione x
        indexChY = 0;     //azzera contatore spostamento in direzione x
        indexGeny =0;
      }
      
      //Sposta l'oggetto in base alla direzione orizzontale
		  else{
        if(dx==-1)
          muoviSinistra(&pos_vespa, maxx, maxy);

        else if(dx==1)
          muoviDestra(&pos_vespa, maxx, maxy);

        x+=dx;
        indexChY++;
        indexGeny++;
      } 

		  //Inverte la   direzione del movimento vertivale toccando il bordo 
      //oppure al raggiungimento del valore ry da parte di indexChY*/ 
		  if(newy == maxy-3 || newy == 0 || indexChY == ry){
			  dy*=-1;           //inverte direzione y  
        indexChX = 0;     //azzera contatore spostamento in direzione y
      }
      
      //Sposta l'oggetto in base alla direzione orizzontale
		  else{
        if(dy==-1)
          muoviSopra(&pos_vespa, maxx, maxy);

        else if(dy==1)
          muoviSotto(&pos_vespa, maxx, maxy);

			  y+=dy;
        indexChX++;
        indexGenx++;
      }

      if(indexGenx==rand()%15){
        rx=rand()%15;
        indexGenx=0;
      }
      if(indexGeny==rand()%15){
        ry=rand()%15;
        indexGeny=0;
      }

      close(filedes[0]);                                      /* chiusura del descrittore di lettura */
      write(filedes[1],&pos_vespa, sizeof(pos_vespa));         /* scrivo sulla pipe le coordinate aggiornate*/
      usleep(400000);                                         /* fermo il processo*/
    }
}
//void vespa(int *filedes);



/**
 * @brief PROCEDURA CHE GENERA LE COORDINATE DELLE TRAPPOLE
 * 
 * @param trappola1 PUNTATORE ALLA STRUTTURA DATI TRAPPOLA
 * @param trappola2 PUNTATORE ALLA STRUTTURA DATI TRAPPOLA
 * @param trappola3 PUNTATORE ALLA STRUTTURA DATI TRAPPOLA
 */
void generaTrappole(struct posizione *trappola1, struct posizione *trappola2, struct posizione *trappola3){
  int maxx,maxy;
      //!!!!! ATTENZIONE AI BORDI
  getmaxyx(stdscr, maxy, maxx);

  trappola1->c='X';
  trappola1->x=rand()%(maxx-1);
  trappola1->y=rand()%(maxy-3);

  trappola2->c='X';
  trappola2->x=rand()%(maxx-1);
  trappola2->y=rand()%(maxy-3);

  trappola3->c='X';
  trappola3->x=rand()%(maxx-1);
  trappola3->y=rand()%(maxy-3);
}
void generaTrappole(struct posizione *trappola1, struct posizione *trappola2, struct posizione *trappola3);









//       CODICE DENTRO FUNZIONE GRAPHICS

if(valore_letto.c=='^')                                
          temp_vesp=valore_letto;   
        if(valore_letto.c=='#')                                
          temp_cont=valore_letto;  

        if(isSovrapposto(&temp_vesp, &temp_cont)){
          vite--;
          flash();
        }
        else if(isSovrapposto(&temp_vesp, &trap1) || isSovrapposto(&temp_vesp, &trap2) || isSovrapposto(&temp_vesp, &trap3)){
          vite++;
          flash();
        }
        else{
          if(valore_letto.c=='^'){
            mvwaddch(gameBox, vespa.y, vespa.x,' ');                  /* cancella il vecchio carattere nelle "vecchie" coordinate dell'oggetto vespa*/
            vespa=valore_letto;                                       /* aggiorna la variabile contenente i dati dell'oggetto vespa*/
            mvwaddch(gameBox, vespa.y,vespa.x,vespa.c);               /* stampa su schermo l'oggetto nelle rispettive coordinate ricevute da pipe*/
            wrefresh(gameBox);
          }
          if(valore_letto.c=='#'){                                
            mvwaddch(gameBox, contadino.y,contadino.x,' ');           /* cancella il vecchio carattere nelle "vecchie" coordinate dell'oggetto contadino*/
            contadino=valore_letto;                                   /* aggiorna la variabile contenente i dati dell'oggetto contadino*/
            mvwaddch(gameBox, contadino.y,contadino.x,contadino.c);   /* stampa su schermo l'oggetto nelle rispettive coordinate ricevute da pipe*/
            wrefresh(gameBox);
          }
          /*
          if(indexTraps == 30){
            mvwaddch(gameBox, trap1.y,trap1.x,' ');
            mvwaddch(gameBox, trap2.y,trap2.x,' ');
            mvwaddch(gameBox, trap3.y,trap3.x,' ');
            generaTrappole(&trap1, &trap2, &trap3);
            mvwaddch(gameBox, trap1.y,trap1.x,'X');
            mvwaddch(gameBox, trap2.y,trap2.x,'X');
            mvwaddch(gameBox, trap3.y,trap3.x,'X');
            wrefresh(gameBox);

            indexTraps=0;
          }
          else {
            indexTraps++;
          }*/
        }

                
        /*if(vite == 0){
          clear();
          mvwprintw(gameBox, MAXY/2, MAXX/2,"GAME OVER");  
          box(gameBox, 0, 0);
          wrefresh(infoWin);   
          wrefresh(gameBox);
          wrefresh(stdscr); 
          sleep(4);
          break;
        }
        else if(vite == 6){
          clear();
          mvwprintw(gameBox, MAXY/2, MAXX/2,"VICTORY");  
          box(gameBox, 0, 0);
          wrefresh(infoWin);  
          wrefresh(gameBox);
          wrefresh(stdscr);       
          sleep(4);
          break;
        }*/