#include <stdio.h>
#include <curses.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>


/*--- TASTI ---*/
#define SU 65           /* FRECCIA SU*/
#define GIU 66          /* FRECCIA GIU*/
#define SINISTRA 68     /* FRECCIA SINISTRA*/
#define DESTRA 67       /* FRECCIA DESTRA*/
#define SPAZIO 32       /* BARRA SPAZIATRICE*/
#define QUIT 113        /* TASTO 'Q' - QUIT*/


/*--- MOVIMENTO ---*/
#define PASSOY 3        /* VALORE SPOSTAMENTO VERTICALE*/
#define PASSOX 2        /* VALORE SPOSTAMENTO ORIZZONTALE */


/*--- SCHERMO ---*/
#define MAXY 34                 /* RIGHE SCHERMO INIZIALE - STDSCR*/
#define MAXX 54                 /* COLONNE SCHERMO INIZIALE - STDSCR */
#define ALTEZZA_OGGETTO 3       /* ALTEZZA DEGLI OGGETTI SPRITE*/
#define LUNGHEZZA_RANA 4        /* LUNGHEZZA IN CARATTERI SPRITE RANA*/
#define LUNGHEZZA_AUTO 6        /* LUNGHEZZA IN CARATTERI SPRITE AUTO*/
#define LUNGHEZZA_CAMION 10     /* LUNGHEZZA IN CARATTERI SPRITE CAMION*/
#define LUNGHEZZA_ALBERO_L 12   /* LUNGHEZZA IN CARATTERI SPRITE ALBERO SECONDO*/
#define LUNGHEZZA_ALBERO_C 10   /* LUNGHEZZA IN CARATTERI SPRITE ALBERO PRIMO*/
#define LUNGHEZZA_VITA 2        /* LUNGHEZZA IN CARATTERI SPRITE VITA*/
#define Y_PLAYGROUND 28         /* DIMENSIONE VERTICALE AREA DI GIOCO*/
#define X_PLAYGROUND 52         /* DIMENSIONE ORIZZONTALE AREA DI GIOCO*/
#define ID_OGGETTO 13           /* DIMENSIONE IDENTIFICATIVO SPRITE*/

/*--- LOGICA ---*/
#define NUMERO_ENTITA 7         /*NUMERO DELLE ENTITA ATTIVE DURANTE IL GIOCO*/   
#define AUTOSTRADA 1
#define FIUME 0
#define PRIMA_CORSIA 1
#define PRIMO_FLUSSO 1
#define SECONDA_CORSIA 2
#define SECONDO_FLUSSO 2
#define TERZA_CORSIA 3
#define TERZO_FLUSSO 3
#define POS_MAX_DESTRA 48
#define POS_MAX_SINISTRA 2


/*--- POSIZIONE ENTITA' ---*/
#define COORDINATA_TANE_Y 2     /*COORDINATA VERTICALE DI TUTTE LE TANE*/
#define PRIMA_TANA_X 6          /*COORDINATE PRIMA TANA*/
#define SECONDA_TANA_X 16       /*COORDINATE SECONDA TANA*/
#define TERZA_TANA_X 26         /*COORDINATE TERZA TANA*/
#define QUARTA_TANA_X 36        /*COORDINATE QUARTA TANA*/
#define QUINTA_TANA_X 46        /*COORDINATE QUINTA TANA*/

#define START_X_RANA 26         /*COORDINATE ORIZZONTALI POSIZIONE PARTENZA RANA*/
#define START_Y_RANA 26         /*COORDINATE VERTICALI POSIZIONE PARTENZA RANA*/

#define START_X_CORSIE 0        /*COORDINATE ORIZZONTALI POSIZIONE PARTENZA AUTOMOBILE*/
#define START_Y_PRIMACORSIA 23 
#define START_Y_SECONDACORSIA 20
#define START_Y_TERZACORSIA 17

#define START_X_FLUSSI 1        /*COORDINATE ORIZZONTALI POSIZIONE PARTENZA SECONDO ALBERO*/
#define START_Y_PRIMOFLUSSO 11
#define START_Y_SECONDOFLUSSO 8
#define START_Y_TERZOFLUSSO 5


/*--- STRUTTURE DATI ---*/
/*UTILIZZATA PER RAPPRESENTARE ENTITA' NELL'AREA DI GIOCO*/ 
struct posizione {
    char idOggetto[16];	    /* IDENTIFICATIVO DELL'ENTITA'*/
    int x;	                /* COORDINATA X */
    int y;	                /* COORDINATA Y */
};


/*UTILIZZATA PER RACCHIUDERE INFORMAZIONI DI GIOCO ASSIEME*/ 
struct gameInfo {
    int vite;               /* VALORE VITE RIMASTE*/
    float tempoResiduo;     /* VALORE TEMPO RESIDUO*/
    int punteggio;          /* VALORE DEL PUNTEGGIO ACCUMULATO*/
    int manche;             /* VALORE DELLA MANCHE ATTUALE*/
    int bonusPoints;        /* VALORE DEI PUNTI GUADAGNATI*/
    int puntiPenalita;      /* VALORE DEI PUNTI SOTTRATTI PER PENALITA'*/
};


/*UTILIZZATA PER RACCHIUDERE INFORMAZIONI SUL MOVIMENTO ED IL TRASPORTO DELLA RANA*/
struct ranaInfo {
    int x_rana_trasportata;
    int differenza_trasporto;
    int temp_x_alberi[4];
    int temp_x;

    bool trasportata;
    bool passo_destra;
    bool passo_sinistra;
};


/*--- SPRITE ---*/
char benvenuto[Y_PLAYGROUND][X_PLAYGROUND];
char partitaPersa[Y_PLAYGROUND][X_PLAYGROUND];
char partitaVinta[Y_PLAYGROUND][X_PLAYGROUND];
char playGround[Y_PLAYGROUND][X_PLAYGROUND];
char vita[LUNGHEZZA_VITA];


/* ----------------- PROCEDURE -----------------*/
/* --- ENTITA' ---*/
void rana(int *filedes);
void autoStrada(int *filedes, int corsia);
void fiume(int *filedes, int flusso);
void frogger(int *filedes, WINDOW *infoWin, WINDOW *gameBox);


/* --- MOVIMENTI ---*/
void muoviSopra(struct posizione *posizioneOggetto);
void muoviSotto(struct posizione *posizioneOggetto);
void muoviDestra(struct posizione *posizioneOggetto);
void muoviSinistra(struct posizione *posizioneOggetto);
void spostaOggetto(struct posizione *posizioneOggetto);
void veicoliCorsia(struct posizione *veicolo, int sensoMarcia);
int alberiFlusso(struct posizione *valbero, int sensoMarcia);
bool trasportoAlbero(struct posizione posizioni_entita[NUMERO_ENTITA], int temp_x_alberi[3]);
void movimentoRana(struct posizione posizioni_entita[NUMERO_ENTITA], struct ranaInfo *ranaInfo, WINDOW* finestra);


/* --- GRAFICA ---*/
void stampaEntita(WINDOW* finestra, struct posizione posizioni_entita[NUMERO_ENTITA]);
void stampaSprite(WINDOW* finestra, struct posizione entita);
void stampaSfondo(WINDOW* finestra, char *sfondo);
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo);
void animazioneRana(struct posizione *rana);


/* --- LOGICA --- */
void initRana(struct posizione *rana);
void initRanaInfo(struct ranaInfo *ranaInfo);
void initPlayerInfo(struct gameInfo *playerInfo);
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]);
int initVeicolo(struct posizione *veicolo, int corsia);
int initFlusso(struct posizione *albero, int flusso);
bool isSovrapposto(struct posizione posizionePrimoOggetto, struct posizione posizioneSecondoOggetto);
bool isSopraAlbero(struct posizione albero, struct posizione rana);
int rilevaIngressoTana(struct posizione rana);
void aggiornaPosizioni(struct posizione valore_letto, struct posizione posizioni_entita[NUMERO_ENTITA], WINDOW* finestra);
int setTimeout(int corsia_flusso, int strada_fiume);
void debug(WINDOW* finestra, struct ranaInfo ranaInfo);