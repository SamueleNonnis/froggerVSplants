#include"frogger_lib.h"

int direzioneFlussiPari;                                            //VALORE CHE DETERMINA LA DIREZIONE DEI FLUSSI PARI
struct posizione buffer_coordinate[BUFFER_SIZE];                    //BUFFER COORDINATE CONDIVISO 
int count;                                                          //NUMERO DI ELEMENTI NEL BUFFER
int in;                                                             //INDICE PROSSIMO ELEMENTO DA INSERIRE
int out;                                                            //INDICE PROSSIMO ELEMENTO DA PRE
pthread_mutex_t mutex;                                              //SEMAFORO PER EVITARE RACE CONDITION SUL BUFFER
pthread_mutex_t mutex_rana;                                         //SEMAFORO PER EVITARE RACE CONDITION SUL BUFFER
pthread_mutex_t pause_mutex;                                        //SEMAFORO PER EVITARE RACE CONDITION SUL FLAG PAU
sem_t empty;                                                        //SEMAFORO PER TRACCIARE SPAZI VUOTI NEL BUFFER
sem_t full;                                                         //SEMAFORO PER TRACCIARE ELEMENTI NEL 
atomic_bool pause_flag;                                             //FLAG PER SEGNALARE LA PAUSA DI
WINDOW *infoWin;                                                    //FINESTRA PER STAMPA INFORMAZIONI DI GIOCO
WINDOW *gameBox;                                                    //FINESTRA PER STAMPA AREA DI
WINDOW *tastiera;                                                   //PAD DA CUI IL THREAD RANA LEGGE I TASTI
atomic_bool proiettileAttivo[NUMERO_PROIETTILI];                    //ARRAY PER MEMORIZZARE LO STATO DEI PROIETTILI
struct posizione posizioneSparo[NUMERO_PROIETTILI];                 //POSIZIONE DI PARTENZA DI OGNI PROIETTILE, SCRITTA DA CHI LO CREA
pthread_t threadProiettile[NUMERO_PROIETTILI];                      //HANDLE DEI THREAD PROIETTILE, PER ATTENDERLI A FINE MANCHE
bool proiettileCreato[NUMERO_PROIETTILI];                           //SLOT CON UN THREAD PROIETTILE ANCORA DA ATTENDERE
atomic_bool termineManche;                                          //VARIABILE PER SEGNALARE IL TERMINE DELLA MANCHE AI THREAD PROI
struct posizione pos_rana;                                          //STRUTTURA DATI CHE CONTIENE TUTTE LE INFORMAZIONI DELLA                                              //NECESSARIO CONDIVIDERE POS_RANA TRA IL THREAD RANA E I THREAD COCCODR                                             //PER AGGIORNARE LA POSIZIONE DELLA RANA IN BASE AL MOVIMENTO DEI COCCO
struct gameInfo playerInfo;                                         //INFORMAZIONI SUL PROGRESSO DEL GIOCATORE
struct segnali segnaliCollisioni;                                   //STRUTTURA DATI CHE CONTIENE INFORMAZIONI SULLE COLLISIONI

int main(){

    /* ERR is the ncurses "no key read" value. The loop below tests this
       variable before getch() ever assigns it, so it must start at something
       that is not QUIT, or the game can exit before drawing anything. */
    int tastoPremuto = ERR;                                         //CONTIENE IL VALORE DEL TASTO PREMUTO DALL'UTENTE
    installaGestoreSegnali();                                       //ARMA LA CHIUSURA SU SIGINT E SIGTERM, PRIMA CHE NCURSES PRENDA IL TERMINALE
    initscr();                                                      //INIZIALIZZA SCHERMO NCURSES
    gameColors();                                                   //INIZIALIZZA COLORI
    noecho();                                                       //DISABILITA STAMPA CARATTERI INSERITI DA TASTIERA
    curs_set(0);                                                    //NASCONDE CURSORE
    refresh();                                                      //AGGIORNA SCHERMO

    infoWin=newwin(MAXY, MAXX, 0, 0);                               //CREA FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
    gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);                    //CREA FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO
    tastiera=newpad(1, 1);                                          //CREA IL PAD DA CUI LA RANA LEGGE I TASTI
    if (infoWin == NULL || gameBox == NULL || tastiera == NULL) {   //SENZA FINESTRE IL GIOCO NON SI VEDE
        endwin();
        perror("ERRORE CREAZIONE FINESTRE");
        exit(1);
    }

    while (tastoPremuto != QUIT)                                    //CICLO FINO A QUANDO L'UTENTE PREME TASTO PER TERMINARE IL PROGRAMMA
    {
        initPlayerInfo();                                           //INIZIALIZZA STRUTTURA DATI CHE CONTIENE LE INFORMAZIONI SUL GIOCATORE
        
        ripristinaFinestre();                                       //RIPORTA LE FINESTRE ALLA DIMENSIONE INIZIALE DOPO UN RIDIMENSIONAMENTO
        stampaSfondo("benvenuto", NULL);                            //STAMPA SPRITE PER LA SCHERMATA DI BENVENUTO
        
        /* Drop keys pressed during the end of game screen. Cannot fail after initscr. */
        (void)flushinp();
        tastoPremuto = getch();                                     //REGISTRA TASTO PREMUTO DALLÌ'UTENTE

        if(tastoPremuto == SPAZIO){                                 //SE L'UTENTE AVVIA UNA MANCHE

            //MASSIMO 5 CICLI (5 VITE, 5 TANE)
            while (!checkFinePartita()){                            //CICLO CON CHECK DELLE CONDIZIONI DI FINE PARTITA AD OGNI ITERAZIONE

                initSegnaliManche();                                //INIZIALIZZA I SEGNALI UTILIZZATI PER GESTIRE LO STATO DELLA MANCHE
                
                /* Drop keys pressed while no frog was reading. Cannot fail after initscr. */
                (void)flushinp();
                gestoreThread();                                    //PROCEDURA CHE AVVIA I THREAD ATTIVI DURANTE LA MANCHE (RANA, PIANTE, MANCHE CONTROL, TIMER)

                calcolaViteETane();                                  //CALCOLA IL PUNTEGGIO DOPO LA FINE DI OGNI MANCHE

                graficaFineManche();                                //STAMPA LA SCHERMATA CHE MOSTRA L'ESITO DELLA MANCHE
            }   

            //QUANDO VITE TERMINATE, O TUTTE LE TANE CHIUSE, SI STAMPA IL PUNTEGGIO DI FINE PARTITA E IL GIOCO RIPARTE
            graficaFinePartita();
        }                              
    }
                                                                    //UTENTE HA TERMINATO IL PROGRAMMA, TASTO Q PREMUTO
    endwin();                                                       //CHIUSURA FINESTRA                                      
    exit(0);                                                        //TERMINO IL PROGRAMMA
}

