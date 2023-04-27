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
#define SPAZIO 25       /* BARRA SPAZIATRICE*/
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
#define LUNGHEZZA_ALBERO_C 9    /* LUNGHEZZA IN CARATTERI SPRITE ALBERO PRIMO*/
#define LUNGHEZZA_VITA 2        /* LUNGHEZZA IN CARATTERI SPRITE VITA*/
#define Y_PLAYGROUND 28         /* DIMENSIONE VERTICALE AREA DI GIOCO*/
#define X_PLAYGROUND 52         /* DIMENSIONE ORIZZONTALE AREA DI GIOCO*/
#define ID_OGGETTO 13           /* DIMENSIONE IDENTIFICATIVO SPRITE*/

/*--- POSIZIONE ENTITA' ---*/
#define COORDINATA_TANE_Y 2     /*COORDINATA VERTICALE DI TUTTE LE TANE*/
#define PRIMA_TANA_X 5          /*COORDINATE PRIMA TANA*/
#define SECONDA_TANA_X 15       /*COORDINATE SECONDA TANA*/
#define TERZA_TANA_X 25         /*COORDINATE TERZA TANA*/
#define QUARTA_TANA_X 35        /*COORDINATE QUARTA TANA*/
#define QUINTA_TANA_X 45        /*COORDINATE QUINTA TANA*/

#define START_X_RANA MAXX/2     /*COORDINATE ORIZZONTALI POSIZIONE PARTENZA RANA*/
#define START_Y_RANA 26         /*COORDINATE VERTICALI POSIZIONE PARTENZA RANA*/



/*--- STRUTTURE DATI ---*/
/*UTILIZZATA PER RAPPRESENTARE ENTITA' NELL'AREA DI GIOCO*/ 
struct posizione {
    char *idOggetto;	    /* IDENTIFICATIVO DELL'ENTITA'*/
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


/*--- SPRITE ---*/
char playGround[Y_PLAYGROUND][X_PLAYGROUND];
char ranaSaltoSx[ALTEZZA_OGGETTO][LUNGHEZZA_RANA];
char ranaSaltoDx[ALTEZZA_OGGETTO][LUNGHEZZA_RANA];
char ranaFerma[ALTEZZA_OGGETTO][LUNGHEZZA_RANA];
char automobileDx[ALTEZZA_OGGETTO][LUNGHEZZA_AUTO];
char automobileSx[ALTEZZA_OGGETTO][LUNGHEZZA_AUTO];
char camionDx[ALTEZZA_OGGETTO][LUNGHEZZA_CAMION];
char camionSx[ALTEZZA_OGGETTO][LUNGHEZZA_CAMION];
char primoAlbero[ALTEZZA_OGGETTO][LUNGHEZZA_ALBERO_C];
char secondoAlbero[ALTEZZA_OGGETTO][LUNGHEZZA_ALBERO_L];
char vita[LUNGHEZZA_VITA];


/* ----------------- PROCEDURE -----------------*/
/* --- ENTITA' ---*/
void rana(int *filedes);
void frogger(int *filedes);


/* --- MOVIMENTI ---*/
void muoviSopra(struct posizione *posizioneOggetto);
void muoviSotto(struct posizione *posizioneOggetto);
void muoviDestra(struct posizione *posizioneOggetto);
void muoviSinistra(struct posizione *posizioneOggetto);
void spostaOggetto(struct posizione *posizioneOggetto);


/* --- GRAFICA ---*/
void stampaSprite(WINDOW* finestra, struct posizione entita);
void stampaAreaGioco(WINDOW* finestra);
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo);
void animazioneRana(struct posizione *rana);


/* --- LOGICA --- */
void initPlayerInfo(struct gameInfo *playerInfo);
bool isSovrapposto(struct posizione *posizionePrimoOggetto, struct posizione *posizioneSecondoOggetto);
int rilevaIngressoTana(struct posizione rana);