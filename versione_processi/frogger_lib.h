#include <stdio.h>
#include <curses.h>
#include <time.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/prctl.h>

/* Return values not checked on purpose: ncurses calls whose failure only changes
   the drawing, memset, sleep in the pause loops, and initscr, which exits on error. */


/*--- GRAFICA E GESTIONE SCHERMO ---*/
#define MAXY 43                     /*RIGHE SCHERMO INIZIALE - STDSCR*/
#define MAXX 132                    /*RIGHE SCHERMO INIZIALE - STDSCR*/
#define Y_PLAYGROUND 38             /*DIMENSIONE VERTICALE AREA DI GIOCO*/
#define X_PLAYGROUND 131            /*DIMENSIONE ORIZZONTALE AREA DI GIOCO*/
#define ALTEZZA_OGGETTO 3           /*ALTEZZA DEGLI OGGETTI SPRITE*/
#define LUNGHEZZA_RANA 5            /*LUNGHEZZA IN CARATTERI SPRITE RANA*/
#define LUNGHEZZA_COCCODRILLO 15    /*LUNGHEZZA IN CARATTERI SPRITE COCCODRILLO*/
#define LUNGHEZZA_VITA 2            /*LUNGHEZZA IN CARATTERI SPRITE VITA*/
#define MARRONE_CUSTOM_COLOR 10     /*COLORE MARRONE*/


/*--- MOVIMENTO ---*/
#define PASSOY 3                    /*VALORE SPOSTAMENTO VERTICALE DEGLI OGGETTI*/
#define PASSOX 5                    /*VALORE SPOSTAMENTO ORIZZONTALE DEGLI OGGETTI*/
#define PASSO_PROIETTILE_Y 1        /*VALORE SPOSTAMENTO VERTICALE DEL PROIETTILE*/
#define VERSO_DESTRA 1              /*DIREZIONE DI MOVIMENTO*/
#define VERSO_SINISTRA 2            /*DIREZIONE DI MOVIMENTO*/


/*--- POSIZIONE ENTITA' ---*/
#define COORDINATA_TANE_Y 2         /*COORDINATA VERTICALE DI TUTTE LE TANE*/
#define PRIMA_TANA_X1 11            /*COORDINATE PRIMA TANA*/
#define PRIMA_TANA_X2 16            /*COORDINATE PRIMA TANA*/
#define SECONDA_TANA_X1 36          /*COORDINATE SECONDA TANA*/
#define SECONDA_TANA_X2 41          /*COORDINATE SECONDA TANA*/
#define TERZA_TANA_X1 61            /*COORDINATE TERZA TANA*/
#define TERZA_TANA_X2 66            /*COORDINATE TERZA TANA*/
#define QUARTA_TANA_X1 86           /*COORDINATE QUARTA TANA*/
#define QUARTA_TANA_X2 91           /*COORDINATE QUARTA TANA*/
#define QUINTA_TANA_X1 111          /*COORDINATE QUINTA TANA*/
#define QUINTA_TANA_X2 116          /*COORDINATE QUINTA TANA*/
#define START_X_RANA 61             /*COORDINATE ORIZZONTALI POSIZIONE PARTENZA RANA*/
#define START_Y_RANA 35             /*COORDINATE VERTICALI POSIZIONE PARTENZA RANA*/
#define COCCODRILLO_START_SX 116    /*POSIZIONE PARTENZA COCCODRILLO DA SINISTRA*/
#define COCCODRILLO_START_DX 1      /*POSIZIONE PARTENZA COCCODRILLO DA DESTRA*/
#define Y_PRIMOFLUSSO 32            /*COORDINATA Y DEL PRIMO FLUSSO*/
#define Y_OTTAVOFLUSSO 11           /*COORDINATA Y DELL'OTTAVO FLUSSO*/
#define BORDO_SINISTRO 0            /*BORDO SINISTRO*/


/*--- TASTI ---*/
#define SU 65                       /*FRECCIA SU*/
#define GIU 66                      /*FRECCIA GIU*/
#define SINISTRA 68                 /*FRECCIA SINISTRA*/
#define DESTRA 67                   /*FRECCIA DESTRA*/
#define SPAZIO 32                   /*BARRA SPAZIATRICE*/
#define QUIT 113                    /*TASTO 'Q'- QUIT*/


/*--- LOGICA ---*/
#define NUMERO_ENTITA 16            /*NUMERO DELLE ENTITA ATTIVE DURANTE IL GIOCO*/   
#define NUMERO_PROCESSI 14          /*NUMERO DEI PROCESSI FIGLI AVVIATI DALLA PROCEDURA "GESTOREPROCESSI()"*/
#define PRIMO_FLUSSO 1              /*ID DEL PRIMO FLUSSO*/
#define OTTAVO_FLUSSO 8             /*ID DELL'OTTAVO FLUSSO*/
#define BUONO 1                     /*ID COCCODRILLO BUONO*/
#define NEMICO 2                    /*ID COCCODRILLO NEMICO*/
#define INIT_VAL -100               /*VALORE PER INIZIALIZZAZIONE SEGNALI DI COLLISIONE*/
#define HIDE -1                     /*VALORE UTILIZZATO PER NASCONDERE DALLO SCHERMO I PROIETTILI QUANDO COLLIDONO*/
#define PROBABILITA_NEMICI 20       /*PROBABILITA' SPAWN COCCODRILLI NEMICI*/


/*--- TIMEOUT E TEMPISTICHE---*/
#define TIMEOUT_IMMERSIONE 100      /*TIMEOUT PER ANIMAZIONE COCCODRILLO (LAMPEGGIA IN CASO DI IMMERSIONE/RAGGIUNGIMENTO BORDO)*/
#define MAX_VELOCITA_C 450          /*VELOCITA MASSIMA PER COCCODRILLI*/
#define MIN_VELOCITA_C 250          /*VELOCITA MINIMA PER COCCODRILLI*/

#define MAX_VELOCITA_1 600          /*VELOCITA MASSIMA PER COCCODRILLI NEI FLUSSI 1 E 8*/
#define MIN_VELOCITA_1 450          /*VELOCITA MINIMA PER COCCODRILLI NEI FLUSSI 1 E 8*/

#define MAX_VELOCITA_2 550          /*VELOCITA MASSIMA PER COCCODRILLI NEI FLUSSI 2 E 7*/
#define MIN_VELOCITA_2 350          /*VELOCITA MINIMA PER COCCODRILLI NEI FLUSSI 2 E 7*/

#define MAX_VELOCITA_3 450          /*VELOCITA MASSIMA PER COCCODRILLI NEI FLUSSI 3 E 6*/
#define MIN_VELOCITA_3 250          /*VELOCITA MINIMA PER COCCODRILLI NEI FLUSSI 3 E 6*/

#define MAX_VELOCITA_4 350          /*VELOCITA MASSIMA PER COCCODRILLI NEI FLUSSI 4 E 5*/
#define MIN_VELOCITA_4 150          /*VELOCITA MINIMA PER COCCODRILLI NEI FLUSSI 4 E 5*/

#define TIMEOUT_PROIETTILE 100      /*TIMEOUT PER VELOCITA' STAMPA PROIETTILE*/
#define MAX_INTERVALLO_P 3501       /*TEMPO DI ATTESA MASSIMO DI STAMPA NUOVO PROIETTILE PIANTA*/
#define MIN_INTERVALLO_P 500        /*TEMPO DI ATTESA MINIMO DI STAMPA NUOVO PROIETTILE PIANTA*/

#define PRINT_TIME_PIANTA 300       /*TIMEOUT PER VELOCITA' TRASMISSIONE COORDINATE PIANTA*/
#define MAX_INTERVALLO_PIANTA 1001  /*TEMPO DI ATTESA MASSIMO DI STAMPA NUOVA PIANTA DOPO ESSER STATA COLPITA*/
#define MIN_INTERVALLO_PIANTA 200   /*TEMPO DI ATTESA MINIMO DI STAMPA NUOVA PIANTA DOPO ESSER STATA COLPITA*/

#define INTERVALLO_FINE_MANCHE 700  /*TIMEOUT PER STAMPA SCHERMATA FINE MANCHE*/
#define INTERVALLO_FINE_GIOCO 3000  /*TIMEOUT PER STAMPA SCHERMATA FINE GIOCO*/


/*--- PLAYER INFO ---*/
#define ISTANTE 1000                /*VALORE APPROSSIMATIVO DI UN SECONDO*/
#define NUMERO_VITE 5               /*NUMERO VITE INIZIALI*/
#define NUMERO_TANE 5               /*NUMERO TANE INIZIALI*/
#define TEMPO_MANCHE 50             /*TEMPO MASSIMO MANCHE*/
#define PUNTEGGIO_INIZIALE 0        /*VALORE INIZIALE PUNTEGGIO*/


/*--- ID OGGETTI ---*/
#define ID_RANA -1
#define ID_BUONO_DX 1
#define ID_BUONO_SX 2
#define ID_NEMICO_DX 3
#define ID_NEMICO_SX 4
#define ID_PIANTA_1 11
#define ID_PIANTA_2 12
#define ID_PIANTA_3 13
#define ID_PROIETTILE_RANA -21
#define ID_PROIETTILE_PIANTA_1 21
#define ID_PROIETTILE_PIANTA_2 22
#define ID_PROIETTILE_PIANTA_3 23
#define ID_SPAZIO_VUOTO 100
#define ANNEGA_RANA 200             /*FLAG PER ANNEGARE LA RANA SE SI TROVA SOPRA UN COCCODRILLO CHE SI IMMERGE / ESCE DALLO SCHERMO*/


/*--- STRUTTURE DATI ---*/
/*UTILIZZATA PER RAPPRESENTARE ENTITA' NELL'AREA DI GIOCO*/ 
struct posizione {
    int idOggetto;	        /* IDENTIFICATIVO OGGETTO DINAMICO'*/
    int x;	                /* COORDINATA X */
    int y;	                /* COORDINATA Y */
    int direzione;          /* 1=DESTRA - 2=SINISTRA */
    int tipo;               /* 1=BUONO - 2=NEMICO */
    int x_immersione;       /* COORDINATA X DOVE IL COCCODRILLO NEMICO SI IMMERGERA' (SCELTA CASUALMENTE)*/
};
 

/*UTILIZZATA PER SEGNALARE IL MOTIVO DI FINE MANCHE*/ 
struct segnaliManche {
    bool tempoScaduto;  
    bool ranaMorta;
    bool tanaChiusa;
    int idTanaChiusa;
};


/*UTILIZZATA PER RACCOGLIERE INFORMAZIONI DEL GIOCATORE*/ 
struct gameInfo {
    int vite;               /* VITE RIMASTE*/
    int taneRimaste;        /* TANE RIMASTE*/
    int tempoResiduo;       /* TEMPO RESIDUO*/
    int punteggio;          /* PUNTEGGIO ACCUMULATO*/

    int schemaTane[5];      /* INDICA SE E QUALI TANE SONO CHIUSE O ANCORA APERTE*/

    struct segnaliManche segnaliManche; /* PER SEGNALARE LA FINE DELLA MANCHE*/
};


/*UTILIZZATA PER CONTENERE I SENGALI SCAMBIATI TRA I PROCESSI*/ 
struct segnali {
    int idCoccodrilloTrasportoRana;	    /* ID COCCODRILLO CHE TRASPORTA LA RANA*/
    int direzioneTrasporto;             /* DIREZIONE DI TRASPORTO DEL COCCODRILLO*/
    int y_ranaSalita;                   /* COORDINATA Y NEL MOMENTO IN CUI LA RANA SALE SUL COCCODRILLO*/
    int x_ranaSalita;                   /* COORDINATA X NEL MOMENTO IN CUI LA RANA SALE SUL COCCODRILLO*/
    bool disattivaProiettileRana;       /* FLAG PER DISATTIVARE IL PROIETTILE DELLA RANA*/
    bool ranaAnnegata;                  /* FLAG PER SEGNALARE IN GENERALE LA MORTE DELLA RANA NELLE COLLISIONI*/

    int nemicoColpito;                  /* ID COCCODRILLO COLPITO DA RANA*/
    int idPiantaUccisa;                 /* ID PIANTA COLPITA DA RANA*/

    bool disattivaProiettilePianta;     /* FLAG PER DISATTIVARE IL PROIETTILE DELLA PIANTA*/
    int idProiettilePiantaColliso;      /* ID DEL PROIETTILE DELLA PIANTA INTERESSATO*/

    int idTanaChiusa;                   /* NUMERO DELLA TANA CHIUSA*/
    bool flagPuntiProgresso[15];        /* FLAG PER ATTRIBUZIONE DEI PUNTI BASATI SUL PROGRESSO DELLA RANA NEL GIOCO*/
};


/*--- SPRITE ---*/
extern char benvenuto[Y_PLAYGROUND][X_PLAYGROUND];
extern char gameOver[Y_PLAYGROUND][X_PLAYGROUND];
extern char partitaVinta[Y_PLAYGROUND][X_PLAYGROUND];
extern char ranaMorta[Y_PLAYGROUND][X_PLAYGROUND];
extern char tempoScaduto[Y_PLAYGROUND][X_PLAYGROUND];
extern char tanaChiusa[Y_PLAYGROUND][X_PLAYGROUND];
extern char vita[LUNGHEZZA_VITA + 1];


/* ----------------- PROCEDURE E FUNZIONI -----------------*/

/* --- PROCESSI ENTITA' ---*/
void rana(int w_fd_coordinate, int r_fd_segnali, int r_fd_trasporto, WINDOW *tastiera);
void coccodrillo(int w_fd_coordinate, int w_fd_trasporto, int r_fd_segnali, int flusso, int direzioneFlussiPari);
void pianta(int w_fd_coordinate, int r_fd_segnali, int idPianta);
void proiettile(int w_fd_coordinate, int r_fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile);
void timerManche(int w_fd_timerManche);
void mancheControl(int w_fd_segnali, int r_fd_coordinate, int r_fd_timerManche, struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox);


/* --- GRAFICA ---*/
void graficaFinePartita(WINDOW* finestra, struct gameInfo playerInfo);
void graficaFineManche(WINDOW* infoWin, WINDOW* gameBox, struct gameInfo playerInfo);
void aggiornaGrafica(WINDOW* infoWin, WINDOW* gameBox, struct posizione posizioni_entita[NUMERO_ENTITA], struct gameInfo playerInfo);
void ripristinaFinestre(WINDOW* infoWin, WINDOW* gameBox);
void stampaSprite(WINDOW* finestra, struct posizione entita);
void stampaSfondo(WINDOW* finestra, char *sfondo, int schemaTane[5]);
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo);
void gameColors();


/* --- MOVIMENTI ---*/
void muoviSopra(struct posizione *posizioneOggetto);
void muoviSotto(struct posizione *posizioneOggetto);
void muoviDestra(struct posizione *posizioneOggetto);
void muoviSinistra(struct posizione *posizioneOggetto);
void muoviRana(struct posizione *posizioneOggetto, int tastoPremuto);
void muoviCoccodrillo(struct posizione *coccodrillo);


/* --- DATI DEGLI OGGETTI --- */
void initRana(struct posizione *rana);
void initProiettile(struct posizione *proiettile, struct posizione pos_oggettoPartenza);
void initPianta(struct posizione *pianta, int id);
void initCoccodrillo(struct posizione *coccodrillo, int flusso, int direzioneFlussiPari);
void initTimeoutCoccodrillo(int *timeout, int flusso);
void setTipoCoccodrillo(struct posizione *coccodrillo);
bool immersioneCoccodrillo(int timeout, int *i, struct posizione *pos_coccodrillo, int *idCoccodrillo);


/* --- RILEVAMENTO COLLISIONI --- */
bool isSopraCoccodrillo(struct posizione coccodrillo, struct posizione rana);
int rilevaTana(struct posizione rana);


/* --- GESTIONE DELLA MANCHE --- */
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]);
void initSegnaliCollisioni(struct segnali *segnaliCollisioni);
void aggiornaPosizioni(int r_fd_coordinate, struct posizione posizioni_entita[NUMERO_ENTITA]);
void gestoreCollisioni(int r_fd_timerManche, struct posizione posizioni_entita[NUMERO_ENTITA], struct segnali *segnaliCollisioni, struct gameInfo *playerInfo);
bool controlloFineManche( struct gameInfo playerInfo, struct segnali segnaliCollisioni, int *status);
void salvaDatiFineManche(struct gameInfo *playerInfo, int statusFineManche);


/* --- GESTIONE DELLA PARTITA --- */
void initPlayerInfo(struct gameInfo *playerInfo);
bool checkFinePartita(struct gameInfo playerInfo);
void initSegnaliManche(struct segnaliManche *segnaliManche);
void installaGestoreSegnali();
void gestoreProcessi(struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox, WINDOW *tastiera);
bool leggiDaPipe(int fd, void *buffer, size_t byte);
void scriviSuPipe(int fd, const void *buffer, size_t byte);
void calcolaViteETane(struct gameInfo *playerInfo);
void caricaDatiFineManche(struct gameInfo *playerInfo);


void debug(WINDOW* finestra, int x);