#include "functions.h"


char primoAlbero[3][9]= {       " ,___,__ ",
                                "()__>___)",
                                " ~^~  ~^~",
                        };

char secondoAlbero[3][12]= {     " ,____,____ ",
                                 "()__>___>__)",
                                 " ~^~ ~^~ ~^~",
                           };

char automobileSx[3][6]= {      "  __  ",
                                "_/_|\\_",
                                "o----o",
                         };

char automobileDx[3][6]= {      "  __  ",
                                "_/|_\\_",
                                "o----o",
                         };

char camionSx[3][10]=    {      " __   ___ ",
                                "/_||_[$$$]",
                                "'-O--O--O'",
                         };

char camionDx[3][10]=    {      " ___   __ ",
                                "[$$$]_||_\\",
                                "'O--O--O-'",
                         };                         

char ranaFerma[3][4]=    {      "\\oo/",
                                "()()",
                                "^  ^",
                         };

char ranaSaltoSx[3][4]= {       "(O\\",
                                "/( )",
                                "\\\\"
                        };
                    
char ranaSaltoDx[3][4]= {       " /O)",
                                "( )\\",
                                "//  "
                        };

char playGround[MAXY-4][MAXX-2]={   "    -----     -----     -----     -----     -----    ",//0
                                    "___|     |___|     |___|     |___|     |___|     |___",//1
                                    "",//2
                                    "",//3
                                    "",//4
                                    "",//5
                                    "",//6
                                    "",//7
                                    "",//8
                                    "",//9
                                    "",//10
                                    "_____________________________________________________",//11
                                    "",                                                     //12
                                    "_____________________________________________________",//13
                                    "",//14
                                    "",//15
                                    "",//16
                                    "    __   ___ ",//17
                                    "   /_||_[$$$]",//18
                                    "   '-O--O--O'",//19
                                    "",//20
                                    "",//21
                                    "",//22
                                    "_____________________________________________________",//23
                                    "",//24
                                    "",//25
                                };//y+7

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
