#include <stdio.h>
#include <curses.h>
#include <stdlib.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <string.h>
#include <pthread.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <semaphore.h>
#include <termios.h>
#include <errno.h>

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
#define PAUSA 112                   /*TASTO 'P'- PAUSA*/


/*--- LOGICA ---*/
#define NUMERO_ENTITA 16            /*NUMERO DELLE ENTITA ATTIVE DURANTE IL GIOCO*/   
#define NUMERO_THREADS 14           /*NUMERO DEI PROCESSI FIGLI AVVIATI DALLA PROCEDURA "gestoreThread()"*/
#define NUMERO_PROIETTILI 4         /*PROIETTILI CONTEMPORANEI: 1 DELLA RANA E 1 PER OGNUNA DELLE 3 PIANTE*/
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
    int idOggetto;	            /* IDENTIFICATIVO OGGETTO (RANA,PIANTA,COCCODRILLO,PROIETTILE)'*/
    int x;	                    /* COORDINATA X */
    int y;	                    /* COORDINATA Y */
    int direzione;              /* 1=DESTRA - 2=SINISTRA */
    int tipo;                   /* 1=BUONO - 2=NEMICO */
    int x_immersione;           /* COORDINATA X DOVE IL COCCODRILLO NEMICO SI IMMERGERA' (SCELTA CASUALMENTE)*/
    int intervalloProiettile;   /* VALORE INTERVALLO PER PROIETTILE DI PIANTE (RANA INTERVALLO=0)*/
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
    /* Atomic: written by timerManche, read by mancheControl. */
    atomic_int tempoResiduo; /* TEMPO RESIDUO*/
    int punteggio;          /* PUNTEGGIO ACCUMULATO*/

    int schemaTane[5];      /* INDICA SE E QUALI TANE SONO CHIUSE O ANCORA APERTE*/

    struct segnaliManche segnaliManche; /* PER SEGNALARE LA FINE DELLA MANCHE*/
};


/*UTILIZZATA PER CONTENERE I SENGALI SCAMBIATI TRA I PROCESSI*/ 
struct segnali {
    /* The atomic fields are read by other threads during the manche, without a lock. */
    atomic_int idCoccodrilloTrasportoRana;	    /* ID COCCODRILLO CHE TRASPORTA LA RANA*/
    int direzioneTrasporto;             /* DIREZIONE DI TRASPORTO DEL COCCODRILLO*/
    atomic_bool disattivaProiettileRana; /* FLAG PER DISATTIVARE IL PROIETTILE DELLA RANA*/
    bool ranaAnnegata;                  /* FLAG PER SEGNALARE IN GENERALE LA MORTE DELLA RANA NELLE COLLISIONI*/

    atomic_int nemicoColpito;           /* ID COCCODRILLO COLPITO DA RANA*/
    atomic_int idPiantaUccisa;          /* ID PIANTA COLPITA DA RANA*/

    bool disattivaProiettilePianta;     /* FLAG PER DISATTIVARE IL PROIETTILE DELLA PIANTA*/
    atomic_int idProiettilePiantaColliso; /* ID DEL PROIETTILE DELLA PIANTA CHE HA COLLISO*/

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

/* ----------------- STRUTTURE DATI SPECIFICHE PER LA VERSIONE THREAD -----------------*/


#define BUFFER_SIZE 150                                     //DIMENSIONE BUFFER COORDINATE CONDIVISO                              

extern int direzioneFlussiPari;                             //VALORE CHE DETERMINA LA DIREZIONE DEI FLUSSI PARI

extern struct posizione buffer_coordinate[BUFFER_SIZE];     //BUFFER COORDINATE CONDIVISO 
extern int count;                                           //NUMERO DI ELEMENTI NEL BUFFER
extern int in;                                              //INDICE PROSSIMO ELEMENTO DA INSERIRE
extern int out;                                             //INDICE PROSSIMO ELEMENTO DA PRELEVARE

extern pthread_mutex_t mutex;                               //SEMAFORO PER EVITARE RACE CONDITION SUL BUFFER
extern pthread_mutex_t mutex_rana;                          //SEMAFORO PER EVITARE RACE CONDITION SUL BUFFER
extern pthread_mutex_t pause_mutex;                         //SEMAFORO PER EVITARE RACE CONDITION SUL FLAG PAUSA    

extern sem_t empty;                                         //SEMAFORO PER TRACCIARE SPAZI VUOTI NEL BUFFER
extern sem_t full;                                          //SEMAFORO PER TRACCIARE ELEMENTI NEL BUFFER

/* Atomic: read without a lock by every entity thread and by the drawing code. */
extern atomic_bool pause_flag;                              //FLAG PER SEGNALARE LA PAUSA DI GIOCO

extern WINDOW *infoWin;                                     //FINESTRA PER STAMPA INFORMAZIONI DI GIOCO
extern WINDOW *gameBox;                                     //FINESTRA PER STAMPA AREA DI GIOCO
extern WINDOW *tastiera;                                    //PAD DA CUI IL THREAD RANA LEGGE I TASTI

/* Atomic: set by the creator before pthread_create, cleared by the projectile, read by the creator. */
extern atomic_bool proiettileAttivo[NUMERO_PROIETTILI];     //ARRAY PER MEMORIZZARE LO STATO DEI PROIETTILI
extern struct posizione posizioneSparo[NUMERO_PROIETTILI];  //POSIZIONE DI PARTENZA DI OGNI PROIETTILE, SCRITTA DA CHI LO CREA
/* Atomic: written by mancheControl, read without a lock by the projectile threads. */
extern atomic_bool termineManche;                           //VARIABILE PER SEGNALARE IL TERMINE DELLA MANCHE AI THREAD PROIETTILE

/* I thread proiettile sono creati dai thread rana e pianta, non da
   gestoreThread, quindi non stanno in threads[] e prima non erano attesi da
   nessuno: erano detached. Qui si tiene il loro handle, per slot, cosi' che
   gestoreThread possa attenderli prima delle destroy. Lo slot e' lo stesso di
   proiettileAttivo: 0 la rana, 1-3 le piante. */
extern pthread_t threadProiettile[NUMERO_PROIETTILI];       //HANDLE DEI THREAD PROIETTILE, PER ATTENDERLI A FINE MANCHE
extern bool proiettileCreato[NUMERO_PROIETTILI];            //SLOT CON UN THREAD PROIETTILE ANCORA DA ATTENDERE

extern struct posizione pos_rana;                           //STRUTTURA DATI CHE CONTIENE TUTTE LE INFORMAZIONI DELLA RANA
                                                            //NECESSARIO CONDIVIDERE POS_RANA TRA IL THREAD RANA E I THREAD COCCODRILLI
                                                            //PER AGGIORNARE LA POSIZIONE DELLA RANA IN BASE AL MOVIMENTO DEI COCCODRILLI

extern struct gameInfo playerInfo;                          //INFORMAZIONI SUL PROGRESSO DEL GIOCATORE
extern struct segnali segnaliCollisioni;                    //STRUTTURA DATI CHE CONTIENE INFORMAZIONI SULLE COLLISIONI

void produciCoordinate(struct posizione oggetto);           //PROCEDURE SPECIFICHE DELLA VERSIONE THREAD (NON EREDITATE DALLA VERSIONE PROCESSI)
void consumaCoordinate(struct posizione *oggetto);
void initDatiThread();
void pausaManche(); 
void bloccaMutex(pthread_mutex_t *mutex);
void sbloccaMutex(pthread_mutex_t *mutex);

/* ----------------- PROCEDURE E FUNZIONI -----------------*/
/* --- THREAD ENTITA' ---*/
void* rana(void* arg);
void* coccodrillo(void* arg);
void* pianta(void* arg);
void* proiettile(void* arg);
void* timerManche(void* arg);
void* mancheControl(void* arg);


/* --- GRAFICA ---*/
void graficaFinePartita();
void graficaFineManche();
void aggiornaGrafica(struct posizione posizioni_entita[NUMERO_ENTITA]);
void ripristinaFinestre();
void stampaSprite(struct posizione entita);
void stampaSfondo(char *sfondo, int schemaTane[5]);
void stampaInfo();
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
void initCoccodrillo(struct posizione *coccodrillo, int flusso);
void initTimeoutCoccodrillo(int *timeout, int flusso);
void setTipoCoccodrillo(struct posizione *coccodrillo);
bool immersioneCoccodrillo(int timeout, int *i, struct posizione *pos_coccodrillo, int *idCoccodrillo);


/* --- RILEVAMENTO COLLISIONI --- */
bool isSopraCoccodrillo(struct posizione coccodrillo, struct posizione rana);
int rilevaTana(struct posizione rana);


/* --- GESTIONE DELLA MANCHE --- */
void initPosizioniEntita(struct posizione posizioni_entita[NUMERO_ENTITA]);
void initSegnaliCollisioni();
void aggiornaPosizioni(struct posizione posizioni_entita[NUMERO_ENTITA]);
void gestoreCollisioni(struct posizione posizioni_entita[NUMERO_ENTITA]);
bool controlloFineManche();


/* --- GESTIONE DELLA PARTITA --- */
void initPlayerInfo();
bool checkFinePartita();
void initSegnaliManche();
void installaGestoreSegnali();
void gestoreThread();
void calcolaViteETane();


void debug(int x);