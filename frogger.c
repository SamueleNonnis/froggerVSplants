#include "functions.h"


char primoAlbero[ALTEZZA_OGGETTO][LUNGHEZZA_ALBERO_C]= {        " ,___,__ ",
                                                                "()__>___)",
                                                                " ~^~  ~^~",
                                                        };

char secondoAlbero[ALTEZZA_OGGETTO][LUNGHEZZA_ALBERO_L]= {     " ,____,____ ",
                                                                "()__>___>__)",
                                                                " ~^~ ~^~ ~^~",
                                                         };

char automobileSx[ALTEZZA_OGGETTO][LUNGHEZZA_AUTO]= {       "  __  ",
                                                            "_/_|\\_",
                                                            "o----o",
                                                    };

char automobileDx[ALTEZZA_OGGETTO][LUNGHEZZA_AUTO]= {       "  __  ",
                                                            "_/|_\\_",
                                                            "o----o",
                                                    };

char camionSx[ALTEZZA_OGGETTO][LUNGHEZZA_CAMION]=   {      " __   ___ ",
                                                            "/_||_[$$$]",
                                                            "'-O--O--O'",
                                                    };

char camionDx[ALTEZZA_OGGETTO][LUNGHEZZA_CAMION]=    {      " ___   __ ",
                                                            "[$$$]_||_\\",
                                                            "'O--O--O-'",
                                                    };                         

char ranaFerma[ALTEZZA_OGGETTO][LUNGHEZZA_RANA]=    {       "\\oo/",
                                                            "()()",
                                                            "^  ^",
                                                    };

char ranaSaltoSx[ALTEZZA_OGGETTO][LUNGHEZZA_RANA]= {        "(O\\",
                                                            "/( )",
                                                            "  \\\\"
                                                   };
                    
char ranaSaltoDx[ALTEZZA_OGGETTO][LUNGHEZZA_RANA]= {        " /O)",
                                                            "( )\\",
                                                            "//  "
                                                   };

char playGround[Y_PLAYGROUND][X_PLAYGROUND]={   "    -----     -----     -----     -----     -----   ",//0
                                                "   |     |   |     |   |     |   |     |   |     |  ",//1
                                                "   |     |   |     |   |     |   |     |   |     |  ",//2
                                                "___|     |___|     |___|     |___|     |___|     |__",//3
                                                "                                                    ",//4
                                                "                                                    ",//5
                                                "                                                    ",//6
                                                "                                                    ",//7
                                                "                                                    ",//8
                                                "                                                    ",//9
                                                "                                                    ",//10
                                                "                                                    ",//11
                                                "                                                    ",//12
                                                "____________________________________________________",//13
                                                "                                                    ",//14                                                  
                                                "____________________________________________________",//15
                                                "                                                    ",//16
                                                "                                                    ",//17
                                                "                                                    ",//18
                                                "                                                    ",//19
                                                "                                                    ",//20
                                                "                                                    ",//21
                                                "                                                    ",//22
                                                "                                                    ",//23
                                                "                                                    ",//24
                                                "____________________________________________________",//25
                                                "                                                    ",//26
                                                "                                                    ",//27
                                            };

int main(){

    int filedes[2];         /* descrittore pipe*/
    int pid_rana;           /* variabile pid per processo vespa*/   

    initscr();              /* inizializzazione dello schermo */
    noecho();               /* i caratteri corrispondenti ai tasti premuti non saranno visualizzati sullo schermo del terminale */
    //srand((int)time(0));    /* inizializziamo il generatore di numeri random */
    curs_set(0);            /* nasconde il cursore */
    refresh();

    //ERRORE PIPE
    if(pipe(filedes) == -1){
        perror("Errore nella creazione della pipe!");
        _exit(1);
    }

    pid_rana=fork();
    //PADRE
    if(pid_rana > 0)
        graphics(filedes);

    //FIGLIO VESPA
    else if(pid_rana == 0)
        rana(filedes);

    //ERRORE FORK FIGLIO VESPA
    else if(pid_rana < 0 ){
        perror("Errore nell'esecuzione della fork.");
        _exit(1);
    }

    kill(pid_rana,1);          /* viene terminato il processo vespa*/
    endwin();                   /* si ripristina lo schermo*/
    return 0;
}
