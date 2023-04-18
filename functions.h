#include <stdio.h>
#include <curses.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

/*--- TASTI ---*/
#define SU 65 /* Freccia su */
#define GIU 66 /* Freccia giu */
#define SINISTRA 68 /* Freccia sinistra */
#define DESTRA 67 /* Freccia destra */
#define SPAZIO 25 /* Barra spaziatrice */
#define QUIT 113 /* Tato 'Q' -> "quit" */


#define PASSO 4 /* Entita spostamento del ladro */

/*--- SCHERMO ---*/
#define MAXY 30 /* Numero di righe dello schermo */
#define MAXX 55 /* Numero di colonne dello schermo */

/*--- STRUTTURE DATI ---*/
struct posizione {
    char c;	/* IDENTIFICATIVO DEL SOGGETTO che invia il dato*/
    int x;	/* coordinata x */
    int y;	/* coordinata y */
};


char playGround[MAXY-4][MAXX-2];

/* --- FUNZIONI ---*/
void muoviSopra(struct posizione *posizioneOggetto);
void muoviSotto(struct posizione *posizioneOggetto);
void muoviDestra(struct posizione *posizioneOggetto);
void muoviSinistra(struct posizione *posizioneOggetto);
void spostaOggetto(struct posizione *posizioneOggetto);

bool isSovrapposto(struct posizione *posizionePrimoOggetto, struct posizione *posizioneSecondoOggetto);

void stampaAreaGioco(WINDOW* finestra);
void stampaInfo(WINDOW* finestra, int vite);


/**
 *  rileva la pressione dei tasti cursore,
 *  calcola le nuove coordinate del contadino e le comunica al processo padre
 *  per la visualizzazione.
 * 
 * @param filedes file descriptor della pipe
 */
void rana(int *filedes);



/**
 *  si occupa di generare e mostrare le 3 trappole, nonché di visualizzare le altre entità
 *  di gioco (vespa e contadino), rilevando, identificando e gestendo
 *  opportunamente le eventuali collisioni tra i diversi oggetti;
 * 
 * @param filedes file descriptor della pipe
 */
void graphics(int *filedes);




