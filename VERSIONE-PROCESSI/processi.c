 #include "frogger_lib.h"



 /**
 * @brief 
 * 
 * @param infoWin 
 * @param gameBox 
 */
void gestoreProcessi(struct gameInfo *playerInfo, WINDOW *infoWin, WINDOW *gameBox) {

    int fd_coordinate[2];         // Pipe per la comunicazione dal primo figlio al padre
    int fd_mancheAttiva[2];        // Pipe per la comunicazione dal padre al primo figlio
    int fd_segnali[2];            // Pipe per la comunicazione dal padre al primo figlio
    int fd_trasporto[2];            // Pipe per la comunicazione TRA FIGLIO COCCODRILLO SCRIVE A RANA CHE LEGGE
    int fd_timerManche[2];            

    pid_t children[NUMERO_PROCESSI]; // Array di PID dei processi figli
    int i;

    // Creo le pipe
    if (pipe(fd_coordinate) < 0 || pipe(fd_mancheAttiva) < 0 || pipe(fd_segnali) < 0 || pipe(fd_trasporto) < 0 || pipe(fd_timerManche) < 0) {
        perror("Pipe error");
        exit(1);
    }

    //PIPE TIMER NON BLOCCANTE
    fcntl(fd_timerManche[0], F_SETFL, O_NONBLOCK);
    fcntl(fd_trasporto[0], F_SETFL, O_NONBLOCK);

    while (1) {

      for (i = 0; i < NUMERO_PROCESSI; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Fork error");
            exit(1);
        } 
        else if (pid == 0) { // Processo figlio

          switch (i) { 	
		        case 0: 
              close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe3
              close(fd_mancheAttiva[1]); // Chiudo il lato di scrittura della pipe1
              close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_timerManche[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
              close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre

              rana(fd_coordinate[1], fd_mancheAttiva[0], fd_segnali[0], fd_trasporto[0]);
			        break;//causa l'uscita immediata dallo switch  

		        case 1 ... 8: 
              close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe3
              close(fd_trasporto[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_mancheAttiva[1]); // Chiudo il lato di scrittura della pipe1
              close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_timerManche[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
              close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre

              coccodrillo(fd_coordinate[1], fd_trasporto[1], fd_mancheAttiva[0], fd_segnali[0], i);
			        break;//causa l'uscita immediata dallo switch  

		        case 9 ... 11: 
              close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe3
              close(fd_mancheAttiva[1]); // Chiudo il lato di scrittura della pipe1
              close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_timerManche[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
              close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre

              pianta(fd_coordinate[1], fd_mancheAttiva[0], fd_segnali[0], i+2);
			        break;//causa l'uscita immediata dallo switch  

		        case 12: 
              close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe3
              close(fd_coordinate[1]); // Chiudo il lato di lettura della pipe3
              close(fd_mancheAttiva[0]); // Chiudo il lato di scrittura della pipe1
              close(fd_mancheAttiva[1]); // Chiudo il lato di scrittura della pipe1
              close(fd_segnali[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2
              close(fd_timerManche[0]); // Chiudo il lato di scrittura della pipe2 nel processo padre

              timerManche(fd_timerManche[1]);
			        break;//causa l'uscita immediata dallo switch   

            case 13: 
              close(fd_mancheAttiva[0]); // Chiudo il lato di lettura della pipe1
              close(fd_segnali[0]); // Chiudo il lato di lettura della pipe3
              close(fd_coordinate[1]); // Chiudo il lato di scrittura della pipe3
              close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre
              close(fd_trasporto[0]); // Chiudo il lato di scrittura della pipe2
              close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2

              int datiFineManche=mancheControl(fd_mancheAttiva[1], fd_segnali[1], fd_coordinate[0], fd_timerManche[0], playerInfo, infoWin, gameBox);

              exit(datiFineManche);
			        break; 
    
		        default: 
			        break; 
		       } 

        }
        else // Processo padre
          children[i] = pid; // Salvo il PID del processo figlio
      }

      close(fd_coordinate[0]); // Chiudo il lato di lettura della pipe1 nel processo padre
      close(fd_coordinate[1]); // Chiudo il lato di scrittura della pipe1 nel processo padre
      close(fd_mancheAttiva[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
      close(fd_mancheAttiva[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre
      close(fd_segnali[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
      close(fd_segnali[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre
      close(fd_trasporto[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
      close(fd_trasporto[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre
      close(fd_timerManche[0]); // Chiudo il lato di lettura della pipe2 nel processo padre
      close(fd_timerManche[1]); // Chiudo il lato di scrittura della pipe2 nel processo padre

      int datiFineManche=-1;

      // Aspetto che tutti i processi figli terminino
      for (i = 0; i < NUMERO_PROCESSI-1; i++)
        waitpid(children[i], NULL, 0);
      // Aspetto che il processo mancheControl termini e prelevo exit status
      waitpid(children[13], &datiFineManche, 0);

      elaboraDatiFineManche(datiFineManche, playerInfo);

      break;
    }
}