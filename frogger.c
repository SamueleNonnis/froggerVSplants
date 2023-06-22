#include "frogger_lib.h"

int main(){

    int filedes[2];                 /*DESCRITTORE PIPE*/
    int pid_rana;                   /*PID PROCESSO RANA*/ 
    int pid_primaCorsia;            /*PID PROCESSO PER PRIMA CORSIA*/ 
    int pid_secondaCorsia;          /*PID PROCESSO PER SECONDA CORSIA*/ 
    int pid_terzaCorsia;            /*PID PROCESSO PER TERZA CORSIA*/
    int pid_primoFlusso;            /*PID PROCESSO PER PRIMO FLUSSO*/
    int pid_secondoFlusso;          /*PID PROCESSO PER SECONDO FLUSSO*/
    int pid_terzoFlusso;            /*PID PROCESSO PER TERZO FLUSSO*/    
    int pid_frogger;                /*PID PROCESSO PER TERZO FLUSSO*/    

    int tastoPremuto;               /*VALORE DEL TASTO PREMUTO DALL'UTENTE PER EFFETTUARE SCELTE*/
    int status;                     /*STATO DEL PROCESSO ALLA SUA TERMINAZIONE*/

    initscr();                      /*INIZIALIZZAZIONE SCHERMO*/
    noecho();                       /*INIBISCE VISUALIZZAZIONE SU SCHERMO DEI TASTI PREMUTI*/
    srand((int)time(0));            /*INIZIALIZZA GENERATORE NUMERI RANDOM*/
    curs_set(0);                    /*INIBISCE VISUALIZZAZIONE DEL CURSORE*/
    refresh();                      /*AGGIORNA LA FINESTRA*/

    while (1){
        WINDOW *infoWin=newwin(MAXY, MAXX, 0, 0);                       /*FINESTRA UTILIZZATA PER VISUALIZZARE INFORMAZIONI DI GIOCO*/
        WINDOW *gameBox=subwin(infoWin, MAXY-4, MAXX, 4, 0);            /*FINESTRA UTILIZZATA PER VISUALIZZARE L'AREA DI GIOCO*/
        
        stampaSfondo(gameBox, "benvenuto");                             /* STAMPA SCHERMATA DI BENVENUTO AL GIOCO*/

        tastoPremuto = getch();                                         /* ATTENDE UNA SCELTA DELL'UTENTE*/
    
        if(tastoPremuto == QUIT){                                       /* UTENTE DECIDE DI TERMINARE IL GIOCO*/
            endwin();                                                   /* ELIMINA FINESTRE CREATE */
            return 0;                                                   /* TERMINA IL PROGRAMMA */
        }

        else if(tastoPremuto == SPAZIO){                                /* UTENTE DECIDE DI INIZIARE UNA NUOVA PARTITA*/
    
            //ERRORE PIPE
            if(pipe(filedes) == -1){
                perror("Errore nella creazione della pipe!");
                _exit(1);
            }

            pid_rana=fork();
            //PADRE
            if(pid_rana > 0){
                pid_primaCorsia=fork();
                //PADRE
                if(pid_primaCorsia > 0){
                    pid_secondaCorsia=fork();
                    //PADRE
                    if(pid_secondaCorsia > 0){
                        pid_terzaCorsia=fork();
                        //PADRE
                        if(pid_terzaCorsia > 0){
                            pid_primoFlusso=fork();
                            //PADRE
                            if(pid_primoFlusso > 0){
                                pid_secondoFlusso=fork();
                                //PADRE
                                if(pid_secondoFlusso > 0){
                                    pid_terzoFlusso=fork();
                                    //PADRE
                                    if(pid_terzoFlusso > 0){
                                        pid_frogger=fork();
                                        //PADRE
                                        if(pid_frogger > 0){

                                            waitpid(pid_frogger, &status, 0);   /*PADRE ATTENDE LA TERMINAZIONE DEL FIGLIO CHE UTILIZZA LA PROCEDURA FROGGER*/

                                            if(WIFEXITED(status)){              /* VERIFICA CHE IL FIGLIO SIA TERMINATO CORRETTAMENTE*/
                                                kill(pid_rana,1);               /* TERMINATO IL PROCESSO RANA*/
                                                kill(pid_primaCorsia,1);        /* TERMINATO IL PROCESSO PRIMACORSIA*/
                                                kill(pid_secondaCorsia, 1);     /* TERMINATO IL PROCESSO SECONDA CORSIA*/
                                                kill(pid_terzaCorsia, 1);       /* TERMINATO IL PROCESSO TERZA CORSIA*/
                                                kill(pid_primoFlusso, 1);       /* TERMINATO IL PROCESSO PRIMO FLUSSO*/
                                                kill(pid_secondoFlusso, 1);     /* TERMINATO IL PROCESSO SECONDO FLUSSO*/
                                                kill(pid_terzoFlusso, 1);       /* TERMINATO IL PROCESSO TERZO FLUSSO*/
                                                endwin();                       /* ELIMINA FINESTRE CREATE */
                                            }
                                        }

                                        //FIGLIO FROGGER
                                        else if(pid_frogger == 0)
                                            frogger(filedes, infoWin, gameBox);

                                        //ERRORE FORK FROGGER
                                        else if(pid_frogger < 0 ){
                                            perror("Errore nell'esecuzione della fork.");
                                            _exit(1);
                                        }
                                    }

                                    //FIGLIO TERZO FLUSSO
                                    else if(pid_terzoFlusso == 0)
                                        fiume(filedes, TERZO_FLUSSO);

                                    //ERRORE FORK FIGLIO TERZO FLUSSO
                                    else if(pid_terzoFlusso < 0 ){
                                        perror("Errore nell'esecuzione della fork.");
                                        _exit(1);
                                    }
                                }

                                //FIGLIO SECONDO FLUSSO
                                else if(pid_secondoFlusso == 0)
                                    fiume(filedes, SECONDO_FLUSSO);

                                //ERRORE FORK FIGLIO SECONDO FLUSSO
                                else if(pid_secondoFlusso < 0 ){
                                    perror("Errore nell'esecuzione della fork.");
                                    _exit(1);
                                }
                            }

                            //FIGLIO PRIMO FLUSSO
                            else if(pid_primoFlusso == 0)
                                fiume(filedes, PRIMO_FLUSSO);

                            //ERRORE FORK FIGLIO PRIMO FLUSSO
                            else if(pid_primoFlusso < 0 ){
                                perror("Errore nell'esecuzione della fork.");
                                _exit(1);
                            }
                        }

                        //FIGLIO SECONDA CORSIA
                        else if(pid_terzaCorsia == 0)
                            autoStrada(filedes, TERZA_CORSIA);

                        //ERRORE FORK FIGLIO SECONDA CORSIA
                        else if(pid_terzaCorsia < 0 ){
                            perror("Errore nell'esecuzione della fork.");
                            _exit(1);
                        }
                    }

                    //FIGLIO SECONDA CORSIA
                    else if(pid_secondaCorsia == 0)
                        autoStrada(filedes, SECONDA_CORSIA);

                    //ERRORE FORK FIGLIO SECONDA CORSIA
                    else if(pid_secondaCorsia < 0 ){
                        perror("Errore nell'esecuzione della fork.");
                        _exit(1);
                    }   
                }  

                //FIGLIO PRIMA CORSIA
                else if(pid_primaCorsia == 0)
                    autoStrada(filedes, PRIMA_CORSIA);

                //ERRORE FORK FIGLIO PRIMA CORSIA
                else if(pid_primaCorsia < 0 ){
                    perror("Errore nell'esecuzione della fork.");
                    _exit(1);
                }
            }

            //FIGLIO RANA
            else if(pid_rana == 0)
                rana(filedes);

            //ERRORE FORK FIGLIO RANA
            else if(pid_rana < 0 ){
                perror("Errore nell'esecuzione della fork.");
                _exit(1);
            }
        }
    }
}
