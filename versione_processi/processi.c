 #include "frogger_lib.h"

 /**
 * @brief CREA E GESTISCE I PROCESSI ATTIVI DURANTE UNA MANCHE 
 * 
 * @param playerInfo  PUNTATORE ALLA STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 * @param infoWin     PUNTATORE FINESTRA PER STAMPARE INFORMAZIONI DI GIOCO
 * @param gameBox     PUNTATORE FINESTRA PER STAMPARE AREA DI GIOCO
 */
void gestoreProcessi(struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox) {

  srand(time(NULL));                      //COME SEED UTILIZZO IL TEMPO 
  int direzioneFlussiPari=(rand()%2)+1;   //SCELGO CASUALMENTE PRIMA DELL'INIZIO DELLA MANCHE LA DIREZIONE DE FLUSSI PARI
                                          //VIENE SOMMATO 1 POICHE' LE MACRO CHE IDENTIFICANO LE DIREZIONI DESTRA E SINISTRA VALGONO 1 E 2.

  int fd_coordinate[2];                   //PIPE PER LA COMUNICAZIONE DELLE COORDINATE DA TUTTI I PROCESSI AL PROCESSO MANCHE CONTROL
  int fd_segnali[2];                      //PIPE PER LA COMUNICAZIONE DEI SEGNALI DI COLLISIONE DA PROCESSO MANCHE CONTROL A TUTTI I PROCESSI
  int fd_trasporto[2];                    //PIPE PER LA COMUNICAZIONE DELLE COORDINATE AGGIORNATE DELLA RANA TRASPORTATA DAI PROCESSI COCCODRILLO AL PROCESSO RANA
  int fd_timerManche[2];                  //PIPE PER LA COMUNICAZIONE DEL TEMPO RESIDUO DI MANCHE DAL PROCESSO TIMER AL PROCESSO MANCHE CONTROL

  pid_t processiManche[NUMERO_PROCESSI];  //ARRAY DI PID DEI PROCESSI DA CREARE
  int i;                                  //INDICE PER SCANSIONE ARRAY DI PID

  //CREAZIONE PIPE
  if (pipe(fd_coordinate) < 0 || pipe(fd_segnali) < 0 || pipe(fd_trasporto) < 0 || pipe(fd_timerManche) < 0) {
    perror("ERRORE CREAZIONE PIPE");
    exit(1);
  }

  //RENDO NON BLOCCANTE LA LETTURA DI PIPE TIMER E LA LETTURA DI PIPE TRASPORTO
  fcntl(fd_timerManche[0], F_SETFL, O_NONBLOCK);
  fcntl(fd_trasporto[0], F_SETFL, O_NONBLOCK);

  //CICLO FINO A QUANDO VIENE ESEGUITA UNA EXIT ALLA TERMINAZIONE DEL PROCESSO MANCHE CONTROL
  while (1) {

    //VENGONO CREATI 14 PROCESSI
    for (i = 0; i < NUMERO_PROCESSI; i++) {
      pid_t pid = fork();

      //ERRORE FORK
      if (pid < 0) {
        perror("ERRORE FORK PROCESSI MANCHE");
        exit(1);
      } 
      //PROCESSO FIGLIO DOPO LA FORK
      else if (pid == 0) {

        switch (i) {
          //ASSEGNAZIONE PROCESSO RANA
		      case 0: 
            close(fd_coordinate[0]);      //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
            close(fd_segnali[1]);         //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
            close(fd_trasporto[1]);       //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA
            close(fd_timerManche[0]);     //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER
            close(fd_timerManche[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER

            rana(fd_coordinate[1], fd_segnali[0], fd_trasporto[0]);
			      break;

          //ASSEGNAZIONE PROCESSO COCCODRILLO 
		      case 1 ... 8:
            close(fd_coordinate[0]);      //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
            close(fd_trasporto[0]);       //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
            close(fd_segnali[1]);         //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
            close(fd_timerManche[0]);     //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER
            close(fd_timerManche[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER

            coccodrillo(fd_coordinate[1], fd_trasporto[1], fd_segnali[0], i, direzioneFlussiPari);
			      break;  

          //ASSEGNAZIONE PROCESSO PIANTA
		      case 9 ... 11:
            close(fd_coordinate[0]);      //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
            close(fd_segnali[1]);         //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
            close(fd_trasporto[0]);       //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
            close(fd_trasporto[1]);       //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA
            close(fd_timerManche[0]);     //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER
            close(fd_timerManche[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER

            pianta(fd_coordinate[1], fd_segnali[0], i+2);
			      break;  

          //ASSEGNAZIONE PROCESSO TIMER
		      case 12:
            close(fd_coordinate[0]);      //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
            close(fd_coordinate[1]);      //CHIUDO IL LATO DI SCRITTURA DELLA PIPE COORDINATE
            close(fd_segnali[0]);         //CHIUDO IL LATO DI LETTURA DELLA PIPE SEGNALI COLLISIONI
            close(fd_segnali[1]);         //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
            close(fd_trasporto[0]);       //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
            close(fd_trasporto[1]);       //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA
            close(fd_timerManche[0]);     //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER

            timerManche(fd_timerManche[1]);
			      break;  

          //ASSEGNAZIONE PROCESSO CONTROLLORE MANCHE
          case 13:
            close(fd_segnali[0]);         //CHIUDO IL LATO DI LETTURA DELLA PIPE SEGNALI COLLISIONI
            close(fd_coordinate[1]);      //CHIUDO IL LATO DI SCRITTURA DELLA PIPE COORDINATE
            close(fd_timerManche[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER
            close(fd_trasporto[0]);       //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
            close(fd_trasporto[1]);       //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA

            mancheControl(fd_segnali[1], fd_coordinate[0], fd_timerManche[0], playerInfo, infoWin, gameBox);
			      break; 
    
		      default: 
			      break; 
		    } 

      }
      //PROCESSO PADRE DOPO LA FORK
      else 
        processiManche[i] = pid;  //SALVA IL PID DEL PROCESSO FIGLIO
    }

    close(fd_coordinate[0]);              //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
    close(fd_coordinate[1]);              //CHIUDO IL LATO DI SCRITTURA DELLA PIPE COORDINATE
    close(fd_segnali[0]);                 //CHIUDO IL LATO DI LETTURA DELLA PIPE SEGNALI COLLISIONI
    close(fd_segnali[1]);                 //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
    close(fd_trasporto[0]);               //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
    close(fd_trasporto[1]);               //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA
    close(fd_timerManche[0]);             //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER
    close(fd_timerManche[1]);             //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER

    //INIZIALIZZO LA VARIABILE CHE CONTERRA' L'EXIT STATUS DEL PROCESSO MANCHE CONTROL
    int datiFineManche=INIT_VAL;   

    //ATTENDE CHE TERMINI IL PROCESSO MANCHE CONTROL E PRELEVA EXIT STATUS
    waitpid(processiManche[13], &datiFineManche, 0);
    //FORZA LA TERMINAZIONE DI TUTTI I PROCESSI FIGLIO
    for (i = 0; i < NUMERO_PROCESSI-1; i++)
      kill(processiManche[i], 0);

    //CARICA PUNTEGGIO E SEGNALE DI FINE MANCHE SALVATI SU UN FILE TEMPORANEO DAL PROCESSO MANCHE CONTROL
    caricaDatiFineManche(playerInfo);

    //TERMINA LA PROCEDURA 
    break;
  }
}