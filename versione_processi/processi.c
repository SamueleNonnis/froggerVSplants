 #include "frogger_lib.h"

/* Pids of the manche children, or 0 for an empty slot. gestoreProcessi writes
   this array and the signal handler only reads it: sig_atomic_t is the type the
   standard guarantees can be read without catching a half written value. */
static volatile sig_atomic_t figliManche[NUMERO_PROCESSI];

/* The terminal as the shell handed it over, taken before initscr(). */
static struct termios modoShell;
static volatile sig_atomic_t modoShellSalvato;

/* Cursor back on, attributes cleared, alternate screen left: the visible part
   of what endwin() emits. They are written by hand because a handler may only
   call async-signal-safe functions, and terminfo goes through stdio. A terminal
   that does not know these sequences ignores them, and the part that decides
   whether the shell is usable again is tcsetattr, which is on the safe list. */
static const char SEQUENZE_USCITA[] = "\033[?1049l\033[0m\033[?25h";


/**
 * @brief GESTORE DI SIGINT E SIGTERM
 *
 * @param segnale  NUMERO DEL SEGNALE RICEVUTO
 */
static void terminaSuSegnale(int segnale) {

  int i;

  /* No result is checked: the handler exits right after, whatever happens. */

  /* Children first. Ctrl+C reaches all of them because they share the
     foreground process group, but a SIGTERM sent to the game alone reaches only
     this process, and without this loop fourteen orphans keep drawing on the
     terminal of whoever just closed the game. */
  for (i = 0; i < NUMERO_PROCESSI; i++)
    if (figliManche[i] > 0)
      (void)kill((pid_t)figliManche[i], SIGKILL);

  if (modoShellSalvato)
    (void)tcsetattr(STDIN_FILENO, TCSANOW, &modoShell);
  (void)write(STDOUT_FILENO, SEQUENZE_USCITA, sizeof(SEQUENZE_USCITA) - 1);

  /* 128 + segnale is the shell convention for "died because of this signal",
     and it says the exit was deliberate: the ncurses handler this one replaces
     exits with 1, which is what a failed run looks like. */
  _exit(128 + segnale);
}



/**
 * @brief RIPORTA SIGINT E SIGTERM AL COMPORTAMENTO DI DEFAULT, USATA NEI FIGLI
 */
static void segnaliDefaultFiglio() {

  struct sigaction azione;

  /* Constant, valid arguments: these calls cannot fail. */
  azione.sa_handler = SIG_DFL;
  (void)sigemptyset(&azione.sa_mask);
  azione.sa_flags = 0;

  (void)sigaction(SIGINT, &azione, NULL);
  (void)sigaction(SIGTERM, &azione, NULL);
}



/**
 * @brief SIGWINCH IGNORATO, USATA NEL FIGLIO RANA: LA SUA COPIA DELLO SCHERMO E' QUELLA DELLA FORK
 */
static void ignoraRidimensionamento() {

  struct sigaction azione;

  /* Constant, valid arguments: these calls cannot fail. */
  azione.sa_handler = SIG_IGN;
  (void)sigemptyset(&azione.sa_mask);
  azione.sa_flags = 0;

  (void)sigaction(SIGWINCH, &azione, NULL);
}



/**
 * @brief INSTALLA IL GESTORE DI SIGINT E SIGTERM. VA CHIAMATA PRIMA DI initscr()
 */
void installaGestoreSegnali() {

  struct sigaction azione;

  /* Before initscr() for two reasons. The terminal has to be photographed while
     it still has the settings the shell will want back. And ncurses installs
     handlers for SIGINT and SIGTERM of its own, but only where it finds the
     default disposition, so whoever gets there first stays: those handlers do
     restore the terminal, but they know nothing about the child processes. */
  modoShellSalvato = (tcgetattr(STDIN_FILENO, &modoShell) == 0);

  /* Constant, valid arguments: these calls cannot fail. */
  azione.sa_handler = terminaSuSegnale;
  azione.sa_flags = 0;
  /* Every signal blocked while the handler runs: it never returns, so a second
     signal arriving in the middle would only interrupt the cleanup. */
  (void)sigfillset(&azione.sa_mask);

  (void)sigaction(SIGINT, &azione, NULL);
  (void)sigaction(SIGTERM, &azione, NULL);
}



/**
 * @brief ATTENDE LA TERMINAZIONE DI UN FIGLIO, ANCHE SE UN SEGNALE INTERROMPE L'ATTESA
 *
 * @param pid    PID DEL FIGLIO DA ATTENDERE
 * @param stato  DOVE SCRIVERE L'EXIT STATUS, OPPURE NULL
 */
static void attendiFiglio(pid_t pid, int *stato) {

  /* initscr() installs a SIGWINCH handler without SA_RESTART, so resizing the
     terminal makes a blocking waitpid return -1 with errno set to EINTR. The
     wait for the manche control process lasts the whole manche, and taking
     that return as the end of the manche started a new one on top of the one
     still running. Any other error means there is no such child to wait for. */
  while (waitpid(pid, stato, 0) < 0 && errno == EINTR)
    ;
}



/**
 * @brief LEGGE DA UNA PIPE, E RIPRENDE LA LETTURA SE UN SEGNALE LA INTERROMPE
 *
 * @param fd      LATO DI LETTURA DELLA PIPE
 * @param buffer  DOVE SCRIVERE I DATI LETTI
 * @param byte    NUMERO DI BYTE DA LEGGERE
 * @return        true SOLO SE HA LETTO ESATTAMENTE byte BYTE
 */
bool leggiDaPipe(int fd, void *buffer, size_t byte) {

  ssize_t letti;

  /* Interrupted by a signal, e.g. a terminal resize: read again. */
  while ((letti = read(fd, buffer, byte)) < 0 && errno == EINTR)
    ;
  return letti == (ssize_t)byte;
}



/**
 * @brief SCRIVE SU UNA PIPE, E RIPRENDE LA SCRITTURA SE UN SEGNALE LA INTERROMPE.
 *        SE LA SCRITTURA FALLISCE IL PROCESSO TERMINA
 *
 * @param fd      LATO DI SCRITTURA DELLA PIPE
 * @param buffer  DATI DA SCRIVERE
 * @param byte    NUMERO DI BYTE DA SCRIVERE
 */
void scriviSuPipe(int fd, const void *buffer, size_t byte) {

  ssize_t scritti;

  /* Interrupted by a signal: write again. */
  while ((scritti = write(fd, buffer, byte)) < 0 && errno == EINTR)
    ;
  if (scritti != (ssize_t)byte)
    exit(1);
}



/**
 * @brief CHIUDE UN LATO DI UNA PIPE, E SEGNALA SE LA CHIUSURA FALLISCE
 *
 * @param fd  DESCRITTORE DA CHIUDERE
 */
static void chiudiPipe(int fd) {

  /* A failed close is a bug, such as a descriptor closed twice. */
  if (close(fd) < 0)
    perror("ERRORE close");
}



 /**
 * @brief CREA E GESTISCE I PROCESSI ATTIVI DURANTE UNA MANCHE 
 * 
 * @param playerInfo  PUNTATORE ALLA STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI DEL GIOCATORE
 * @param infoWin     PUNTATORE FINESTRA PER STAMPARE INFORMAZIONI DI GIOCO
 * @param gameBox     PUNTATORE FINESTRA PER STAMPARE AREA DI GIOCO
 * @param tastiera    PAD DA CUI LA RANA LEGGE I TASTI
 */
void gestoreProcessi(struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox, WINDOW *tastiera) {

  srand(time(NULL));                      //COME SEED UTILIZZO IL TEMPO 
  int direzioneFlussiPari=(rand()%2)+1;   //SCELGO CASUALMENTE PRIMA DELL'INIZIO DELLA MANCHE LA DIREZIONE DE FLUSSI PARI
                                          //VIENE SOMMATO 1 POICHE' LE MACRO CHE IDENTIFICANO LE DIREZIONI DESTRA E SINISTRA VALGONO 1 E 2.

  int fd_coordinate[2];                   //PIPE PER LA COMUNICAZIONE DELLE COORDINATE DA TUTTI I PROCESSI AL PROCESSO MANCHE CONTROL
  int fd_segnali[2];                      //PIPE PER LA COMUNICAZIONE DEI SEGNALI DI COLLISIONE DA PROCESSO MANCHE CONTROL A TUTTI I PROCESSI
  int fd_trasporto[2];                    //PIPE PER LA COMUNICAZIONE DELLE COORDINATE AGGIORNATE DELLA RANA TRASPORTATA DAI PROCESSI COCCODRILLO AL PROCESSO RANA
  int fd_timerManche[2];                  //PIPE PER LA COMUNICAZIONE DEL TEMPO RESIDUO DI MANCHE DAL PROCESSO TIMER AL PROCESSO MANCHE CONTROL

  pid_t processiManche[NUMERO_PROCESSI];  //ARRAY DI PID DEI PROCESSI DA CREARE
  int i;                                  //INDICE PER SCANSIONE ARRAY DI PID

  sigset_t segnaliChiusura, mascheraPrecedente;   //SEGNALI DI CHIUSURA BLOCCATI DURANTE LA CREAZIONE DEI PROCESSI

  //CREAZIONE PIPE
  if (pipe(fd_coordinate) < 0 || pipe(fd_segnali) < 0 || pipe(fd_trasporto) < 0 || pipe(fd_timerManche) < 0) {
    perror("ERRORE CREAZIONE PIPE");
    exit(1);
  }

  //RENDO NON BLOCCANTE LA LETTURA DI PIPE TIMER E LA LETTURA DI PIPE TRASPORTO
  if (fcntl(fd_timerManche[0], F_SETFL, O_NONBLOCK) < 0 || fcntl(fd_trasporto[0], F_SETFL, O_NONBLOCK) < 0) {
    perror("ERRORE fcntl");
    exit(1);
  }

  //CICLO FINO A QUANDO VIENE ESEGUITA UNA EXIT ALLA TERMINAZIONE DEL PROCESSO MANCHE CONTROL
  while (1) {

    /* SIGINT and SIGTERM stay blocked for the whole creation loop. The handler
       kills the children by reading figliManche[], so a signal landing between
       a fork and the assignment right after it would leave that child behind.
       Blocked does not mean lost: the signal stays pending and is delivered as
       soon as the mask comes off. */
    /* Constant, valid arguments: these calls cannot fail. */
    (void)sigemptyset(&segnaliChiusura);
    (void)sigaddset(&segnaliChiusura, SIGINT);
    (void)sigaddset(&segnaliChiusura, SIGTERM);
    (void)sigprocmask(SIG_BLOCK, &segnaliChiusura, &mascheraPrecedente);

    for (i = 0; i < NUMERO_PROCESSI; i++)
      figliManche[i] = 0;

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

        /* The child goes back to the default disposition and to the mask it
           would have had: the terminal is the parent's job, and a child running
           the handler would kill its brothers reading a copy of figliManche[]
           frozen at its own fork. The mask has to come off too, or the child
           would ignore the Ctrl+C that reaches the whole process group. */
        segnaliDefaultFiglio();
        (void)sigprocmask(SIG_SETMASK, &mascheraPrecedente, NULL);  /* cannot fail */

        switch (i) {
          //ASSEGNAZIONE PROCESSO RANA
		      case 0: 
            ignoraRidimensionamento();     //DOPO UN RIDIMENSIONAMENTO RIDISEGNA SOLO MANCHE CONTROL
            chiudiPipe(fd_coordinate[0]);  //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
            chiudiPipe(fd_segnali[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
            chiudiPipe(fd_trasporto[1]);   //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA
            chiudiPipe(fd_timerManche[0]); //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER
            chiudiPipe(fd_timerManche[1]); //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER

            rana(fd_coordinate[1], fd_segnali[0], fd_trasporto[0], tastiera);
			      break;

          //ASSEGNAZIONE PROCESSO COCCODRILLO 
		      case 1 ... 8:
            chiudiPipe(fd_coordinate[0]);  //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
            chiudiPipe(fd_trasporto[0]);   //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
            chiudiPipe(fd_segnali[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
            chiudiPipe(fd_timerManche[0]); //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER
            chiudiPipe(fd_timerManche[1]); //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER

            coccodrillo(fd_coordinate[1], fd_trasporto[1], fd_segnali[0], i, direzioneFlussiPari);
			      break;  

          //ASSEGNAZIONE PROCESSO PIANTA
		      case 9 ... 11:
            chiudiPipe(fd_coordinate[0]);  //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
            chiudiPipe(fd_segnali[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
            chiudiPipe(fd_trasporto[0]);   //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
            chiudiPipe(fd_trasporto[1]);   //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA
            chiudiPipe(fd_timerManche[0]); //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER
            chiudiPipe(fd_timerManche[1]); //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER

            pianta(fd_coordinate[1], fd_segnali[0], i+2);
			      break;  

          //ASSEGNAZIONE PROCESSO TIMER
		      case 12:
            chiudiPipe(fd_coordinate[0]);  //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
            chiudiPipe(fd_coordinate[1]);  //CHIUDO IL LATO DI SCRITTURA DELLA PIPE COORDINATE
            chiudiPipe(fd_segnali[0]);     //CHIUDO IL LATO DI LETTURA DELLA PIPE SEGNALI COLLISIONI
            chiudiPipe(fd_segnali[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
            chiudiPipe(fd_trasporto[0]);   //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
            chiudiPipe(fd_trasporto[1]);   //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA
            chiudiPipe(fd_timerManche[0]); //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER

            timerManche(fd_timerManche[1]);
			      break;  

          //ASSEGNAZIONE PROCESSO CONTROLLORE MANCHE
          case 13:
            chiudiPipe(fd_segnali[0]);     //CHIUDO IL LATO DI LETTURA DELLA PIPE SEGNALI COLLISIONI
            chiudiPipe(fd_coordinate[1]);  //CHIUDO IL LATO DI SCRITTURA DELLA PIPE COORDINATE
            chiudiPipe(fd_timerManche[1]); //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER
            chiudiPipe(fd_trasporto[0]);   //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
            chiudiPipe(fd_trasporto[1]);   //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA

            mancheControl(fd_segnali[1], fd_coordinate[0], fd_timerManche[0], playerInfo, infoWin, gameBox);
			      break; 
    
		      default: 
			      break; 
		    } 

      }
      //PROCESSO PADRE DOPO LA FORK
      else {
        processiManche[i] = pid;  //SALVA IL PID DEL PROCESSO FIGLIO
        figliManche[i] = pid;     //STESSO PID DOVE PUO' LEGGERLO IL GESTORE DI SEGNALE
      }
    }

    //DA QUI IN POI I FIGLI SONO TUTTI REGISTRATI, I SEGNALI DI CHIUSURA POSSONO ARRIVARE
    (void)sigprocmask(SIG_SETMASK, &mascheraPrecedente, NULL);  /* cannot fail */

    chiudiPipe(fd_coordinate[0]);    //CHIUDO IL LATO DI LETTURA DELLA PIPE COORDINATE
    chiudiPipe(fd_coordinate[1]);    //CHIUDO IL LATO DI SCRITTURA DELLA PIPE COORDINATE
    chiudiPipe(fd_segnali[0]);       //CHIUDO IL LATO DI LETTURA DELLA PIPE SEGNALI COLLISIONI
    chiudiPipe(fd_segnali[1]);       //CHIUDO IL LATO DI SCRITTURA DELLA PIPE SEGNALI COLLISIONI
    chiudiPipe(fd_trasporto[0]);     //CHIUDO IL LATO DI LETTURA DELLA PIPE TRASPORTO RANA
    chiudiPipe(fd_trasporto[1]);     //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TRASPORTO RANA
    chiudiPipe(fd_timerManche[0]);   //CHIUDO IL LATO DI LETTURA DELLA PIPE TIMER
    chiudiPipe(fd_timerManche[1]);   //CHIUDO IL LATO DI SCRITTURA DELLA PIPE TIMER

    //INIZIALIZZO LA VARIABILE CHE CONTERRA' L'EXIT STATUS DEL PROCESSO MANCHE CONTROL
    int datiFineManche=INIT_VAL;   

    //ATTENDE CHE TERMINI IL PROCESSO MANCHE CONTROL E PRELEVA EXIT STATUS
    attendiFiglio(processiManche[13], &datiFineManche);

    /* A reaped pid is free, and the kernel can give it to any new process. The
       signal handler sends SIGKILL to every slot that is not 0, so a reaped pid
       left here would be a SIGKILL aimed at whoever gets that pid next. This
       slot cannot be cleared before the wait: during the manche the handler
       has to be able to kill this child. */
    figliManche[13] = 0;

    //FORZA LA TERMINAZIONE DI TUTTI I PROCESSI FIGLIO
    /* The other children stop on their own once the manche control process is
       gone, but a child nobody waits for stays in the process table as a
       zombie: 13 per manche, until the game exits. So each one is killed and
       then waited for, and the wait does not depend on how long a child takes
       to stop by itself. Its slot is cleared in between: a handler running
       there skips a child that is already dying, and once this process is gone
       the orphan is reaped by init. */
    for (i = 0; i < NUMERO_PROCESSI-1; i++)
      (void)kill(processiManche[i], SIGKILL);  /* not reaped yet: cannot fail */
    for (i = 0; i < NUMERO_PROCESSI-1; i++) {
      figliManche[i] = 0;
      attendiFiglio(processiManche[i], NULL);
    }

    //CARICA PUNTEGGIO E SEGNALE DI FINE MANCHE SALVATI SU UN FILE TEMPORANEO DAL PROCESSO MANCHE CONTROL
    caricaDatiFineManche(playerInfo);

    //TERMINA LA PROCEDURA 
    break;
  }
}