#include "frogger_lib.h"

int main(){

    int fd_coordinate[2];           /*DESCRITTORE PIPE PER COMUNICAZIONE COORDINATE*/
    int fd_segnali[2];           /*DESCRITTORE PIPE PER COMUNICAZIONE COORDINATE PROIETTILI*/
    int fd_trasporto[2];

    int pid_rana;                   /*PID PROCESSO RANA*/
    int pid_frogger;                /*PID PROCESSO FROGGER*/    
    int pid_coccodrilli[8];         /*PID PROCESSI COCCODRILLO*/
    int pid_pianta[3];


    int tastoPremuto;               /*VALORE DEL TASTO PREMUTO DALL'UTENTE PER EFFETTUARE SCELTE*/
    int status;                     /*STATO DEL PROCESSO ALLA SUA TERMINAZIONE*/

    initscr();                      /*INIZIALIZZAZIONE SCHERMO*/
    noecho();                       /*INIBISCE VISUALIZZAZIONE SU SCHERMO DEI TASTI PREMUTI*/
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
            if(pipe(fd_coordinate) == -1 && fcntl(fd_coordinate[0], F_SETFL, O_NONBLOCK)<0){
                perror("Errore nella creazione della pipe!");
                _exit(1);
            }
            if(pipe(fd_segnali) == -1 && fcntl(fd_segnali[0], F_SETFL, O_NONBLOCK)<0){
                perror("Errore nella creazione della pipe!");
                _exit(1);
            }
            if(pipe(fd_trasporto)<0 && fcntl(fd_trasporto[0], F_SETFL, O_NONBLOCK)<0){
                perror("Errore nella creazione della pipe!");
                _exit(1);
            }

            pid_rana=fork();
            //PADRE
            if(pid_rana > 0){
                pid_coccodrilli[0]=fork();
                //PADRE
                if(pid_coccodrilli[0] > 0){
                    pid_coccodrilli[1]=fork();
                    //PADRE
                    if(pid_coccodrilli[1] > 0){
                        pid_coccodrilli[2]=fork();
                        //PADRE
                        if(pid_coccodrilli[2] > 0){
                            pid_coccodrilli[3]=fork();
                            //PADRE
                            if(pid_coccodrilli[3] > 0){
                                pid_coccodrilli[4]=fork();
                                //PADRE
                                if(pid_coccodrilli[4] > 0){
                                    pid_coccodrilli[5]=fork();
                                    //PADRE
                                    if(pid_coccodrilli[5] > 0){
                                        pid_coccodrilli[6]=fork();
                                        //PADRE
                                        if(pid_coccodrilli[6] > 0){
                                            pid_coccodrilli[7]=fork();
                                            //PADRE
                                            if(pid_coccodrilli[7] > 0){
                                                pid_pianta[0]=fork();
                                                //PADRE
                                                if(pid_pianta[0]>0){
                                                    pid_pianta[1]=fork();
                                                    //PADRE
                                                    if(pid_pianta[1]>0){
                                                        pid_pianta[2]=fork();
                                                        //PADRE
                                                        if(pid_pianta[2]>0){
                                                            pid_frogger=fork();
                                                            //PADRE
                                                            if(pid_frogger > 0){

                                                                waitpid(pid_frogger, &status, 0);   /*PADRE ATTENDE LA TERMINAZIONE DEL FIGLIO CHE UTILIZZA LA PROCEDURA FROGGER*/

                                                                if(WIFEXITED(status)){              /* VERIFICA CHE IL FIGLIO SIA TERMINATO CORRETTAMENTE*/
                                                                    kill(pid_rana,1);               /* TERMINATO IL PROCESSO RANA*/
                                                                    kill(pid_coccodrilli[0],1);     /* TERMINATO IL PROCESSO PER COCCODRILLO PRIMO FLUSSO*/
                                                                    kill(pid_coccodrilli[1], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO SECONDO FLUSSO*/
                                                                    kill(pid_coccodrilli[2], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO TERZO FLUSSO*/
                                                                    kill(pid_coccodrilli[3], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO QUARTO FLUSSO*/
                                                                    kill(pid_coccodrilli[4], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO QUINTO FLUSSO*/
                                                                    kill(pid_coccodrilli[5], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO SESTO FLUSSO*/
                                                                    kill(pid_coccodrilli[6], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO SETTIMO FLUSSO*/
                                                                    kill(pid_coccodrilli[7], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO OTTAVO FLUSSO*/
                                                                    kill(pid_pianta[0], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO OTTAVO FLUSSO*/
                                                                    kill(pid_pianta[1], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO OTTAVO FLUSSO*/
                                                                    kill(pid_pianta[2], 1);    /* TERMINATO IL PROCESSO PER COCCODRILLO OTTAVO FLUSSO*/
                                                                    endwin();                       /* ELIMINA FINESTRE CREATE */
                                                                }
                                                            }

                                                            //FIGLIO FROGGER
                                                            else if(pid_frogger == 0)
                                                                frogger(fd_coordinate, fd_segnali, infoWin, gameBox);

                                                            //ERRORE FORK FROGGER
                                                            else if(pid_frogger < 0 ){
                                                                perror("Errore nell'esecuzione della fork.");
                                                                _exit(1);
                                                            }
                                                        }
                                                        //FIGLIO PROIETTILE 3
                                                        else if(pid_pianta[2] == 0)
                                                            pianta(fd_coordinate, fd_segnali, 3);

                                                        //ERRORE FORK PROIETTILE 3
                                                        else if(pid_pianta[2] < 0 ){
                                                            perror("Errore nell'esecuzione della fork.");
                                                            _exit(1);
                                                        }
                                                    }
                                                    //FIGLIO PROIETTILE 2
                                                    else if(pid_pianta[1] == 0)
                                                        pianta(fd_coordinate, fd_segnali, 2);

                                                    //ERRORE FORK PROIETTILE 2
                                                    else if(pid_pianta[1] < 0 ){
                                                        perror("Errore nell'esecuzione della fork.");
                                                        _exit(1);
                                                    }
                                                }
                                                //FIGLIO PROIETTILE
                                                else if(pid_pianta[0] == 0)
                                                    pianta(fd_coordinate, fd_segnali, 1);

                                                //ERRORE FORK PROIETTILE
                                                else if(pid_pianta[0] < 0 ){
                                                    perror("Errore nell'esecuzione della fork.");
                                                    _exit(1);
                                                }
                                            }
                                            //FIGLIO OTTAVO FLUSSO
                                            else if(pid_coccodrilli[7] == 0)
                                                coccodrillo(fd_coordinate, fd_segnali, fd_trasporto, OTTAVO_FLUSSO);

                                            //ERRORE FORK FIGLIO OTTAVO FLUSSO
                                            else if(pid_coccodrilli[7] < 0 ){
                                                perror("Errore nell'esecuzione della fork.");
                                                _exit(1);
                                            }
                                        }
                                        //FIGLIO SETTIMO FLUSSO
                                        else if(pid_coccodrilli[6] == 0)
                                            coccodrillo(fd_coordinate, fd_segnali,fd_trasporto, SETTIMO_FLUSSO);

                                        //ERRORE FORK FIGLIO SETTIMO FLUSSO
                                        else if(pid_coccodrilli[6] < 0 ){
                                            perror("Errore nell'esecuzione della fork.");
                                            _exit(1);
                                        }
                                    }
                                    //FIGLIO SESTO FLUSSO
                                    else if(pid_coccodrilli[5] == 0)
                                        coccodrillo(fd_coordinate, fd_segnali,fd_trasporto, SESTO_FLUSSO);

                                    //ERRORE FORK FIGLIO SESTO FLUSSO
                                    else if(pid_coccodrilli[5] < 0 ){
                                        perror("Errore nell'esecuzione della fork.");
                                        _exit(1);
                                    }
                                }

                                //FIGLIO QUINTO FLUSSO
                                else if(pid_coccodrilli[4] == 0)
                                    coccodrillo(fd_coordinate, fd_segnali, fd_trasporto, QUINTO_FLUSSO);

                                //ERRORE FORK FIGLIO QUINTO FLUSSO
                                else if(pid_coccodrilli[4] < 0 ){
                                    perror("Errore nell'esecuzione della fork.");
                                    _exit(1);
                                }
                            }

                            //FIGLIO QUARTO FLUSSO
                            else if(pid_coccodrilli[3] == 0)
                                coccodrillo(fd_coordinate, fd_segnali, fd_trasporto, QUARTO_FLUSSO);

                            //ERRORE FORK FIGLIO QUARTO FLUSSO
                            else if(pid_coccodrilli[3] < 0 ){
                                perror("Errore nell'esecuzione della fork.");
                                _exit(1);
                            }
                        }

                        //FIGLIO TERZO FLUSSO
                        else if(pid_coccodrilli[2] == 0)
                            coccodrillo(fd_coordinate, fd_segnali, fd_trasporto, TERZO_FLUSSO);

                        //ERRORE FORK FIGLIO TERZO FLUSSO
                        else if(pid_coccodrilli[2] < 0 ){
                            perror("Errore nell'esecuzione della fork.");
                            _exit(1);
                        }
                    }

                    //FIGLIO SECONDO FLUSSO
                    else if(pid_coccodrilli[1] == 0)
                        coccodrillo(fd_coordinate, fd_segnali, fd_trasporto, SECONDO_FLUSSO);

                    //ERRORE FORK FIGLIO SECONDO FLUSSO
                    else if(pid_coccodrilli[1] < 0 ){
                        perror("Errore nell'esecuzione della fork.");
                        _exit(1);
                    }   
                }  

                //FIGLIO PRIMO FLUSSO
                else if(pid_coccodrilli[0] == 0)
                    coccodrillo(fd_coordinate, fd_segnali,fd_trasporto,  PRIMO_FLUSSO);

                //ERRORE FORK FIGLIO PRIMO FLUSSO
                else if(pid_coccodrilli[0] < 0 ){
                    perror("Errore nell'esecuzione della fork.");
                    _exit(1);
                }
            }

            //FIGLIO RANA
            else if(pid_rana == 0)
                rana(fd_coordinate, fd_segnali,fd_trasporto, infoWin);

            //ERRORE FORK FIGLIO RANA
            else if(pid_rana < 0 ){
                perror("Errore nell'esecuzione della fork.");
                _exit(1);
            }
        }
    }
}
