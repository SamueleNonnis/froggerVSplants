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
#define PASSOX 5        /* VALORE SPOSTAMENTO ORIZZONTALE */

/*--- SCHERMO ---*/
#define MAXY 43                 /* RIGHE SCHERMO INIZIALE - STDSCR*/
#define MAXX 132                 /* RIGHE SCHERMO INIZIALE - STDSCR*/
#define Y_PLAYGROUND 38         /* DIMENSIONE VERTICALE AREA DI GIOCO*/
#define X_PLAYGROUND 131         /* DIMENSIONE ORIZZONTALE AREA DI GIOCO*/
#define ALTEZZA_OGGETTO 3       /* ALTEZZA DEGLI OGGETTI SPRITE*/
#define LUNGHEZZA_RANA 5        /* LUNGHEZZA IN CARATTERI SPRITE RANA*/
#define LUNGHEZZA_COCCODRILLO 15       /* LUNGHEZZA IN CARATTERI SPRITE COCCODRILLO*/
#define LUNGHEZZA_VITA 2        /* LUNGHEZZA IN CARATTERI SPRITE VITA*/
#define ID_OGGETTO 20           /* DIMENSIONE IDENTIFICATIVO SPRITE*/

/*--- LOGICA ---*/
#define NUMERO_ENTITA 16         /*NUMERO DELLE ENTITA ATTIVE DURANTE IL GIOCO*/   
#define PRIMO_FLUSSO 1
#define SECONDO_FLUSSO 2
#define TERZO_FLUSSO 3
#define QUARTO_FLUSSO 4
#define QUINTO_FLUSSO 5
#define SESTO_FLUSSO 6
#define SETTIMO_FLUSSO 7
#define OTTAVO_FLUSSO 8 
#define POS_MAX_DESTRA 48
#define POS_MAX_SINISTRA 2


/*--- POSIZIONE ENTITA' ---*/
#define COORDINATA_TANE_Y 2     /*COORDINATA VERTICALE DI TUTTE LE TANE*/
#define PRIMA_TANA_X1 11          /*COORDINATE PRIMA TANA*/
#define PRIMA_TANA_X2 16          /*COORDINATE PRIMA TANA*/
#define SECONDA_TANA_X1 36       /*COORDINATE SECONDA TANA*/
#define SECONDA_TANA_X2 41       /*COORDINATE SECONDA TANA*/
#define TERZA_TANA_X1 61         /*COORDINATE TERZA TANA*/
#define TERZA_TANA_X2 66         /*COORDINATE TERZA TANA*/
#define QUARTA_TANA_X1 86        /*COORDINATE QUARTA TANA*/
#define QUARTA_TANA_X2 91        /*COORDINATE QUARTA TANA*/
#define QUINTA_TANA_X1 111        /*COORDINATE QUINTA TANA*/
#define QUINTA_TANA_X2 116        /*COORDINATE QUINTA TANA*/

#define START_X_RANA 61         /*COORDINATE ORIZZONTALI POSIZIONE PARTENZA RANA*/
#define START_Y_RANA 35         /*COORDINATE VERTICALI POSIZIONE PARTENZA RANA*/

#define START_X_FLUSSI 0        /*COORDINATE ORIZZONTALI POSIZIONE PARTENZA COCCODRILLO*/
#define START_Y_PRIMOFLUSSO 32 
#define START_Y_SECONDOFLUSSO 29
#define START_Y_TERZOFLUSSO 26
#define START_Y_QUARTOFLUSSO 23
#define START_Y_QUINTOFLUSSO 20
#define START_Y_SESTOFLUSSO 17
#define START_Y_SETTIMOFLUSSO 14
#define START_Y_OTTAVOFLUSSO 11

#include <fcntl.h>

/*--- STRUTTURE DATI ---*/
/*UTILIZZATA PER RAPPRESENTARE ENTITA' NELL'AREA DI GIOCO*/ 
struct posizione {
    char idOggetto[ID_OGGETTO];	    /* IDENTIFICATIVO DELL'ENTITA'*/
    int x;	                /* COORDINATA X */
    int y;	                /* COORDINATA Y */
    int direzione;          /* 1=DESTRA - 2=SINISTRA */
    int tipo;               /* 1=BUONO - 2=CATTIVO */
    int x_immersione;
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


/*UTILIZZATA PER RAPPRESENTARE I SENGALI SCAMBIATI TRA I PROCESSI*/ 
struct segnali {
    bool trasportoRana;	    /* IDENTIFICATIVO DELL'ENTITA'*/
    int coccodrilloTrasporto;
    int direzioneTrasporto;
    int y_ranaSalita;
    int x_ranaSalita;
};


/*--- SPRITE ---*/
char benvenuto[Y_PLAYGROUND][X_PLAYGROUND];
char partitaPersa[Y_PLAYGROUND][X_PLAYGROUND];
char partitaVinta[Y_PLAYGROUND][X_PLAYGROUND];
char playGround[Y_PLAYGROUND][X_PLAYGROUND];
char vita[LUNGHEZZA_VITA];


/* ----------------- PROCEDURE -----------------*/
/* --- ENTITA' ---*/
void rana(int *fd_coordinate, int *fd_segnali,int *fd_trasporto, WINDOW *infoWin);
void coccodrillo(int *fd_coordinate, int *fd_segnali,int *fd_trasporto, int flusso);
void proiettile(int *fd_coordinate, int *fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile);
void frogger(int *fd_coordinate, int *fd_segnali, WINDOW *infoWin, WINDOW *gameBox);
void pianta(int *fd_coordinate, int *fd_segnali, int id);

/* --- MOVIMENTI ---*/
void muoviSopra(struct posizione *posizioneOggetto);
void muoviSotto(struct posizione *posizioneOggetto);
void muoviDestra(struct posizione *posizioneOggetto);
void muoviSinistra(struct posizione *posizioneOggetto);
void spostaOggetto(struct posizione *posizioneOggetto, int tastoPremuto);
void muoviCoccodrillo(struct posizione *coccodrillo);
bool trasportoAlbero(struct posizione posizioni_entita[NUMERO_ENTITA], int temp_x_alberi[3]);
void movimentoRana(struct posizione posizioni_entita[NUMERO_ENTITA], struct ranaInfo *ranaInfo, WINDOW* finestra);


/* --- GRAFICA ---*/
void stampaEntita(WINDOW* finestra, struct posizione posizioni_entita[NUMERO_ENTITA]);
void stampaSprite(WINDOW* finestra, struct posizione entita);
void stampaSfondo(WINDOW* finestra, char *sfondo);
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo);
void animazioneRana(struct posizione *rana);


/* --- LOGICA --- */
void initSegnali(struct segnali *segnaliGioco);

void initPianta(struct posizione *pianta, int id);

void initProiettile(struct posizione *proiettile, struct posizione pos_oggettoPartenza);

void initRana(struct posizione *rana);
void initRanaInfo(struct ranaInfo *ranaInfo);

void initPlayerInfo(struct gameInfo *playerInfo);
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]);

void initCoccodrillo(struct posizione *coccodrillo, int flusso);
void setTipoCoccodrillo(struct posizione *coccodrillo);
bool animazioneCoccodrilloBuono(int i, struct posizione *pos_coccodrillo, char idCoccodrillo[9]);
bool animazioneCoccodrilloCattivo(int i, struct posizione *pos_coccodrillo, char idCoccodrillo[9]);

void gestoreCollisioni(struct posizione posizioni_entita[NUMERO_ENTITA], int *fd_segnali, struct segnali *segnaliGioco);

bool isSovrapposto(struct posizione posizionePrimoOggetto, struct posizione posizioneSecondoOggetto);
bool isSopraCoccodrillo(struct posizione coccodrillo, struct posizione rana);
int rilevaIngressoTana(struct posizione rana);
void aggiornaPosizioni(struct posizione valore_letto, struct posizione posizioni_entita[NUMERO_ENTITA]);
int setTimeout();
void debug(WINDOW* finestra, struct ranaInfo ranaInfo);