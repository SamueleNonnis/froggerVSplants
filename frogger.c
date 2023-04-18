#include "functions.h"


char ranaFerma[3][4]= {     "\\oo/",
                            "()()",
                            "^  ^",
                      };

char ranaSalto[3][4]= {     "(O\\",
                            "/( )",
                            "  \\"
                      };

char playGround[MAXY-4][MAXX-2]={   "    -----     -----     -----     -----     -----    ",//0
                                    "___|     |___|     |___|     |___|     |___|     |___",//1
                                    "2",
                                    "",
                                    "\\oo/",
                                    "()()",
                                    "^  ^",
                                    "",
                                    "8",
                                    "",
                                    "10",
                                    "_____________________________________________________",//11
                                    "",                                                     //12
                                    "_____________________________________________________",//13
                                    "",
                                    "      .-'--`-._ ",
                                    "      '-O---O--'",
                                    "=====================================================",
                                    "                        _.-`--'-.",
                                    "                       '--O---O-'",
                                    "=====================================================",
                                    "     .-'--`-._ ",
                                    "     '-O---O--'",
                                    "_____________________________________________________",//23
                                    "24",//24
                                    "25",//25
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
