#include <stdio.h>
#include <curses.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <fcntl.h>


/*--- TASTI ---*/
#define SU 65           /* FRECCIA SU*/
#define GIU 66          /* FRECCIA GIU*/
#define SINISTRA 68     /* FRECCIA SINISTRA*/
#define DESTRA 67       /* FRECCIA DESTRA*/
#define SPAZIO 32       /* BARRA SPAZIATRICE*/
#define QUIT 113        /* TASTO 'Q'- QUIT*/


/*--- MOVIMENTO ---*/
#define PASSOY 3        /* VALORE SPOSTAMENTO VERTICALE*/
#define PASSOX 5        /* VALORE SPOSTAMENTO ORIZZONTALE */

/*--- SCHERMO ---*/
#define MAXY 43                     /* RIGHE SCHERMO INIZIALE - STDSCR*/
#define MAXX 132                    /* RIGHE SCHERMO INIZIALE - STDSCR*/
#define Y_PLAYGROUND 38             /* DIMENSIONE VERTICALE AREA DI GIOCO*/
#define X_PLAYGROUND 131            /* DIMENSIONE ORIZZONTALE AREA DI GIOCO*/
#define ALTEZZA_OGGETTO 3           /* ALTEZZA DEGLI OGGETTI SPRITE*/
#define LUNGHEZZA_RANA 5            /* LUNGHEZZA IN CARATTERI SPRITE RANA*/
#define LUNGHEZZA_COCCODRILLO 15    /* LUNGHEZZA IN CARATTERI SPRITE COCCODRILLO*/
#define LUNGHEZZA_VITA 2            /* LUNGHEZZA IN CARATTERI SPRITE VITA*/
#define NUMERO_ENTITA 16            /*NUMERO DELLE ENTITA ATTIVE DURANTE IL GIOCO*/   
#define NUMERO_PROCESSI 14

/*--- LOGICA ---*/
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

/*--- TIMEOUT VARI---*/
#define TIMEOUT_EFFETTO_COCCODRILLO 100
#define MAX_PRINT_TIME_C 200
#define MIN_PRINT_TIME_C 100

#define MAX_PRINT_TIME_P 100
#define MIN_PRINT_TIME_P 51
#define HIDE -1

#define PRINT_TIME_PIANTA 300
#define MAX_INTERVALLO_PROIETTILE 3501
#define MIN_INTERVALLO_PROIETTILE 500

#define MAX_INTERVALLO_PIANTA 1001
#define MIN_INTERVALLO_PIANTA 200

#define INTERVALLO_FINE_MANCHE 700
#define INTERVALLO_FINE_GIOCO 3000

/*--- MACRO DIREZIONI E TIPO*/
#define VERSO_DESTRA 1
#define VERSO_SINISTRA 2
#define BUONO 1
#define NEMICO 2
#define INIT_VAL -100

/*--- PLAYER INFO ---*/
#define ISTANTE 1000
#define NUMERO_VITE 5
#define NUMERO_TANE 6
#define TEMPO_MANCHE 5
#define PUNTEGGIO_INIZIALE 0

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

#define COCCODRILLO_START_SX 116    /*COORDINATE VERTICALI POSIZIONE PARTENZA RANA*/
#define COCCODRILLO_START_DX 1

#define START_X_FLUSSI 0            /*COORDINATE ORIZZONTALI POSIZIONE PARTENZA COCCODRILLO*/
#define START_Y_PRIMOFLUSSO 32 
#define START_Y_OTTAVOFLUSSO 11

#define Y_SPONDA_INFERIORE 32
#define Y_SPONDA_SUPERIORE 11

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
#define ANNEGA_RANA 200

#define MARRONE_CUSTOM_COLOR 10

/*--- STRUTTURE DATI ---*/
/*UTILIZZATA PER RAPPRESENTARE ENTITA' NELL'AREA DI GIOCO*/ 
struct posizione {
    int idOggetto;	    /* IDENTIFICATIVO DELL'ENTITA'*/
    int x;	                /* COORDINATA X */
    int y;	                /* COORDINATA Y */
    int direzione;          /* 1=DESTRA - 2=SINISTRA */
    int tipo;               /* 1=BUONO - 2=NEMICO */
    int x_immersione;       /* COORDINATA X DOVE IL COCCODRILLO NEMICO SI IMMERGERA' (SCELTA CASUALMENTE)*/
};
 

/*UTILIZZATA PER CONTENERE I SENGALI DI FINE MANCHE*/ 
struct segnaliManche {
    bool tempoScaduto;
    bool ranaMorta;
    bool tanaChiusa;
    int idTanaChiusa;
};


/*UTILIZZATA PER RACCHIUDERE INFORMAZIONI DI GIOCO ASSIEME*/ 
struct gameInfo {
    int vite;               /* VALORE VITE RIMASTE*/
    int taneRimaste;             /* VALORE DELLA taneRimaste ATTUALE*/
    int tempoResiduo;     /* VALORE TEMPO RESIDUO*/
    int punteggio;          /* VALORE DEL PUNTEGGIO ACCUMULATO*/

    int schemaTane[5];     /*INDICA SE LE TANE SONO CHIUSE O ANCORA APERTE*/

    struct segnaliManche segnaliManche;
};


/*UTILIZZATA PER CONTENERE I SENGALI SCAMBIATI TRA I PROCESSI*/ 
struct segnali {
    int idCoccodrilloTrasportoRana;	    
    int direzioneTrasporto;
    int y_ranaSalita;
    int x_ranaSalita;

    bool disattivaProiettileRana;

    bool convertiNemico;
    int nemicoColpito;

    bool disattivaProiettilePianta;
    int idProiettilePianta;

    bool piantaUccisa;
    int idPiantaUccisa;

    bool ranaAnnegata;
    int idTanaChiusa;

    bool flagPuntiProgresso[8];
};




/*--- SPRITE ---*/
char benvenuto[Y_PLAYGROUND][X_PLAYGROUND];
char gameOver[Y_PLAYGROUND][X_PLAYGROUND];
char partitaVinta[Y_PLAYGROUND][X_PLAYGROUND];
char ranaMorta[Y_PLAYGROUND][X_PLAYGROUND];
char tempoScaduto[Y_PLAYGROUND][X_PLAYGROUND];
char tanaChiusa[Y_PLAYGROUND][X_PLAYGROUND];
char vita[LUNGHEZZA_VITA];


/* ----------------- PROCEDURE -----------------*/
/* --- ENTITA' ---*/
void rana(int w_fd_coordinate, int r_fd_giocoAttivo, int r_fd_segnali, int r_fd_trasporto);
void coccodrillo(int w_fd_coordinate, int w_fd_trasporto, int r_fd_giocoAttivo, int r_fd_segnali, int flusso);
void proiettile(int w_fd_coordinate, int r_fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile);
void pianta(int w_fd_coordinate, int r_fd_giocoAttivo, int r_fd_segnali, int id);
int mancheControl(int w_fd_giocoAttivo, int w_fd_segnali, int r_fd_coordinate, int r_fd_timerManche, struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox);
void timerManche(int w_fd_timerManche);


/* --- MOVIMENTI ---*/
void muoviSopra(struct posizione *posizioneOggetto);
void muoviSotto(struct posizione *posizioneOggetto);
void muoviDestra(struct posizione *posizioneOggetto);
void muoviSinistra(struct posizione *posizioneOggetto);
void muoviRana(struct posizione *posizioneOggetto, int tastoPremuto);
void muoviCoccodrillo(struct posizione *coccodrillo);


/* --- GRAFICA ---*/
void graficaFinePartita(WINDOW* finestra, struct gameInfo playerInfo);
void graficaFineManche(WINDOW* infoWin, WINDOW* gameBox, struct gameInfo playerInfo);
void aggiornaGrafica(WINDOW* infoWin, WINDOW* gameBox, struct posizione posizioni_entita[NUMERO_ENTITA], struct gameInfo playerInfo);
void stampaSprite(WINDOW* finestra, struct posizione entita);
void stampaSfondo(WINDOW* finestra, char *sfondo, int schemaTane[5]);
void stampaInfo(WINDOW* finestra, struct gameInfo playerInfo);
void gameColors();

/* --- LOGICA --- */
void initRana(struct posizione *rana);
void initProiettile(struct posizione *proiettile, struct posizione pos_oggettoPartenza);
void initCoccodrillo(struct posizione *coccodrillo, int flusso);
void initPianta(struct posizione *pianta, int id);
void initPlayerInfo(struct gameInfo *playerInfo);
void initSegnaliCollisioni(struct segnali *segnaliCollisioni);
void initSegnaliManche(struct segnaliManche *segnaliManche);
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]);

void setTipoCoccodrillo(struct posizione *coccodrillo);
bool animazioneCoccodrilloBuono(int i, struct posizione *pos_coccodrillo, int *idCoccodrillo);
bool animazioneCoccodrilloNemico(int i, struct posizione *pos_coccodrillo, int *idCoccodrillo);

void aggiornaPosizioni(int r_fd_coordinate, struct posizione posizioni_entita[NUMERO_ENTITA]);
void gestoreCollisioni(int r_fd_timerManche, struct posizione posizioni_entita[NUMERO_ENTITA], struct segnali *segnaliCollisioni, struct gameInfo *playerInfo);

bool isSopraCoccodrillo(struct posizione coccodrillo, struct posizione rana);
int rilevaTana(struct posizione rana);

bool checkPunteggio(struct gameInfo playerInfo);
void calcolaPunteggio(struct gameInfo *playerInfo);
bool controlloFineManche( struct gameInfo playerInfo, struct segnali segnaliCollisioni, int *status);
void elaboraDatiFineManche(int datiFineManche, struct gameInfo *playerInfo);
int combinaValori(struct gameInfo *playerInfo, int statusFineManche);

void debug(WINDOW* finestra, int x);






void gestoreProcessi(struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox);
