#include <stdio.h>
#include <curses.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>




/*--- TASTI ---*/
#define SU 65 /* Freccia su */
#define GIU 66 /* Freccia giu */
#define SINISTRA 68 /* Freccia sinistra */
#define DESTRA 67 /* Freccia destra */
#define SPAZIO 25 /* Barra spaziatrice */
#define QUIT 113 /* Tato 'Q' -> "quit" */




/*--- MOVIMENTO ---*/
#define PASSOY 3 /* Entita spostamento del ladro */
#define PASSOX 2/* Entita spostamento del ladro */




/*--- SCHERMO ---*/
#define MAXY 34 /* Numero di righe dello schermo */
#define MAXX 54 /* Numero di colonne dello schermo */
#define ALTEZZA_OGGETTO 3
#define LUNGHEZZA_RANA 4
#define LUNGHEZZA_AUTO 6
#define LUNGHEZZA_CAMION 10
#define LUNGHEZZA_ALBERO_L 12
#define LUNGHEZZA_ALBERO_C 9
#define LUNGHEZZA_VITA 2
#define Y_PLAYGROUND 28
#define X_PLAYGROUND 52
#define ID_OGGETTO 13


/*--- STRUTTURE DATI ---*/
struct posizione {
    char *idOggetto;	/* IDENTIFICATIVO DEL SOGGETTO che invia il dato*/
    int x;	/* coordinata x */
    int y;	/* coordinata y */
};

struct gameInfo {
    int vite;
    float tempoResiduo;
    int punteggio;
    int manche;
};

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



/* ----------------- FUNZIONI -----------------*/

/* --- ENTITA' ---*/
void rana(int *filedes);

/* --- MOVIMENTI ---*/
void muoviSopra(struct posizione *posizioneOggetto);
void muoviSotto(struct posizione *posizioneOggetto);
void muoviDestra(struct posizione *posizioneOggetto);
void muoviSinistra(struct posizione *posizioneOggetto);
void spostaOggetto(struct posizione *posizioneOggetto);

/* --- COLLISIONI ---*/
bool isSovrapposto(struct posizione *posizionePrimoOggetto, struct posizione *posizioneSecondoOggetto);


/* --- GRAFICA ---*/
void graphics(int *filedes);
void stampaSprite(WINDOW* finestra, char idSprite[], int y, int x);
void stampaAreaGioco(WINDOW* finestra);
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo);


/* --- LOGICA --- */
void initPlayerInfo(struct gameInfo *playerInfo);