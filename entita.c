#include"frogger_lib.h"


/**
 * 
 */
void coccodrillo(int *fd_giocoAttivo, int *fd_coordinate, int *fd_segnali, int *fd_trasporto, int flusso){
    
    srand(getpid());                                                    /*INIZIALIZZA GENERATORE NUMERI RANDOM UTILIZZANDO IL PID COME SEED*/
    struct posizione pos_coccodrillo, tmp_rana;                                   /*STRUTTURA DATI CON LE COORDINATE DEL COCCODRILLO*/
    struct segnali segnaliCollisioni;
    int idCoccodrillo, i, j, timeout, timeoutEffetti;
    bool animazione, immersione;


    close(fd_segnali[1]);
    close(fd_giocoAttivo[1]);
    close(fd_trasporto[0]);                                            /*CHIUSURA DESCRITTORE DI LETTURA */
    close(fd_coordinate[0]);      

    initCoccodrillo(&pos_coccodrillo, flusso);        /*INIZIALIZZA LA STRUTTURA DATI E INIZIALIZZA LA DIREZIONE*/
    initSegnali(&segnaliCollisioni);
        
    timeout = (rand()%400)+200;
    timeoutEffetti=100;
    animazione=false;
    immersione = false;
    idCoccodrillo=pos_coccodrillo.idOggetto;
    bool giocoAttivo=true;
        
    write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));         /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
    
    while(giocoAttivo) {
        read(fd_giocoAttivo[0],&giocoAttivo,sizeof(giocoAttivo));
        read(fd_segnali[0],&segnaliCollisioni,sizeof(segnaliCollisioni));
            
        if(!animazione && !immersione){
            i=0;
            j=0;
            muoviCoccodrillo(&pos_coccodrillo);               /*MOVIMENTO DEL COCCODRILLO IN FUNZIONE DELLA DIREZIONE*/
            
            if(segnaliCollisioni.nemicoColpito==flusso && segnaliCollisioni.convertiNemico)
            {
                pos_coccodrillo.tipo=1;
                if(pos_coccodrillo.direzione==1)
                    pos_coccodrillo.idOggetto=ID_BUONO_DX;
                else
                    pos_coccodrillo.idOggetto=ID_BUONO_SX;
                    
                idCoccodrillo=pos_coccodrillo.idOggetto;
            }


            if(segnaliCollisioni.trasportoRana){
                if(segnaliCollisioni.coccodrilloTrasporto==flusso){
                    if(segnaliCollisioni.y_ranaSalita==pos_coccodrillo.y){
                        tmp_rana.y=segnaliCollisioni.y_ranaSalita;
                        
                        if(pos_coccodrillo.direzione==1)
                            tmp_rana.x=segnaliCollisioni.x_ranaSalita+PASSOX;
                        else
                            tmp_rana.x=segnaliCollisioni.x_ranaSalita-PASSOX;
                        
                        write(fd_trasporto[1],&tmp_rana,sizeof(tmp_rana));   
                    }
                } 
            }
        }
        
        if(pos_coccodrillo.tipo == 1)
            animazione = animazioneCoccodrilloBuono(i, &pos_coccodrillo, idCoccodrillo);
        else if(pos_coccodrillo.tipo == 2)
            immersione = animazioneCoccodrilloNemico(j, &pos_coccodrillo, idCoccodrillo);   
        if(!animazione && !immersione){
            napms(timeout);       
        }
        else{
            i++;
            j++;
            napms(timeoutEffetti);

            if(segnaliCollisioni.trasportoRana){
                if(segnaliCollisioni.coccodrilloTrasporto==flusso){
                    if(segnaliCollisioni.y_ranaSalita!=pos_coccodrillo.y){
                        tmp_rana.y=segnaliCollisioni.y_ranaSalita;
                        tmp_rana.x=segnaliCollisioni.x_ranaSalita;
                        
                        write(fd_trasporto[1],&tmp_rana,sizeof(tmp_rana));   
                    }
                } 
            }

        }    
        
        write(fd_coordinate[1],&pos_coccodrillo,sizeof(pos_coccodrillo));     /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/          
    
    }
    exit(0);
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA NUOVE COORDINATE DELLA RANAE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void rana(int *fd_giocoAttivo,  int *fd_coordinate, int *fd_segnali, int *fd_trasporto){

    struct posizione pos_rana, temp_rana;                                      /*STRUTTURA DATI CON LE COORDINATE DELLA RANA*/   
    struct segnali segnaliCollisioni;            
    
    int pid_proiettile, tastoPremuto, statusProiettile;

    close(fd_segnali[1]);
    close(fd_giocoAttivo[1]);
    close(fd_trasporto[1]);
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    
    initRana(&pos_rana);                                            /*INIZIALIZZA LA STRUTTURA DATI*/
    initRana(&temp_rana);
    initSegnali(&segnaliCollisioni);
    statusProiettile=0;
    bool giocoAttivo=true;
    write(fd_coordinate[1],&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

    while(giocoAttivo) {
        read(fd_giocoAttivo[0],&giocoAttivo,sizeof(giocoAttivo));
        read(fd_segnali[0],&segnaliCollisioni,sizeof(segnaliCollisioni));

        if(segnaliCollisioni.trasportoRana){
            if(segnaliCollisioni.y_ranaSalita==pos_rana.y && segnaliCollisioni.x_ranaSalita==pos_rana.x){
                if(read(fd_trasporto[0],&temp_rana,sizeof(temp_rana))>0)
                    pos_rana.x=temp_rana.x;
            }
        } 

        timeout(1);
        tastoPremuto = getch(); /* tasto scelto dall'utente*/
        muoviRana(&pos_rana, tastoPremuto);                                   /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        write(fd_coordinate[1],&pos_rana,sizeof(pos_rana));               /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

        waitpid(pid_proiettile, &statusProiettile, WNOHANG);
        if(tastoPremuto==SPAZIO && statusProiettile==0){
            pid_proiettile=fork();
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0)
                proiettile(fd_coordinate, fd_segnali, pos_rana, 0);

            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                    perror("Errore nell'esecuzione della fork.");
                    exit(0);
            }
        }                                           /*INIZIALIZZA LA STRUTTURA DATI*/
    }
    exit(0);   
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void proiettile(int *fd_coordinate, int *fd_segnali, struct posizione pos_oggettoPartenza, int intervalloProiettile){

    srand(getpid()); 
    struct posizione pos_proiettile;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliCollisioni;            
    
    int timeout = (rand()%51)+100;   
    initProiettile(&pos_proiettile, pos_oggettoPartenza);                                /*INIZIALIZZA LA STRUTTURA DATI*/
                
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    close(fd_segnali[1]);
    
    if(pos_proiettile.idOggetto!=ID_PROIETTILE_RANA)
        napms(intervalloProiettile);

    while(1) {
        read(fd_segnali[0],&segnaliCollisioni,sizeof(segnaliCollisioni));

        if((pos_proiettile.y==-1) || (segnaliCollisioni.disattivaProiettileRana && pos_proiettile.idOggetto==ID_PROIETTILE_RANA) || (segnaliCollisioni.idProiettilePianta == pos_proiettile.idOggetto)){
            pos_proiettile.y=-1;
            write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            exit(0);
        }

        if(pos_proiettile.idOggetto == ID_PROIETTILE_RANA)
	        muoviSopra(&pos_proiettile);                                /*FUNZIONE CHE RILEVA I TASTI E MODIFICA COORDINATE*/
        else 
            muoviSotto(&pos_proiettile); 
        
        write(fd_coordinate[1],&pos_proiettile,sizeof(pos_proiettile));   /*SCRITTURA SU PIPE DELLA STRUTTURA AGGIORNATA CON NUOVE COORDINATE*/

        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    }
}


/**
 * @brief RILEVA LA PRESSIONE DEI TASTI, CALCOLA COORDINATE DEL PROIETTILE LE COMUNICA AL PROCESSO PADRE (FROGGER())
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void pianta(int *fd_giocoAttivo, int *fd_coordinate, int *fd_segnali, int id){

    srand(getpid());  
    struct posizione pos_pianta;                                /*STRUTTURA DATI CON LE COORDINATE DEL PROIETTILE*/
    struct segnali segnaliCollisioni;
    int pid_proiettile, timeout, statusProiettile, intervalloProiettile;
    
    close(fd_coordinate[0]);                                              /*CHIUSURA DESCRITTORE DI LETTURA */
    close(fd_segnali[1]);  
    close(fd_giocoAttivo[1]);

    initPianta(&pos_pianta, id);                                /*INIZIALIZZA LA STRUTTURA DATI*/
    initSegnali(&segnaliCollisioni);
    
    timeout = 300;
    statusProiettile=0;
    intervalloProiettile=(rand()%3501)+500;
    bool giocoAttivo=true;
    write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
    
    while(giocoAttivo){
        read(fd_giocoAttivo[0],&giocoAttivo,sizeof(giocoAttivo));
        read(fd_segnali[0],&segnaliCollisioni,sizeof(segnaliCollisioni));
        
        if(segnaliCollisioni.idPiantaUccisa==id){
            pos_pianta.x=-1;
            write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/
            initPianta(&pos_pianta, id);
            napms((rand()%1001)+200); 
        }

        waitpid(pid_proiettile, &statusProiettile, WNOHANG);
        if(statusProiettile==0){
            pid_proiettile=fork();
            statusProiettile=1;
            //FIGLIO PROIETTILE
            if(pid_proiettile == 0)
                proiettile(fd_coordinate, fd_segnali, pos_pianta, intervalloProiettile);

            //ERRORE FORK PROIETTILE
            else if(pid_proiettile < 0 ){
                perror("Errore nell'esecuzione della fork.");
                exit(0);
            }
        }
        write(fd_coordinate[1],&pos_pianta,sizeof(pos_pianta));       /*SCRITTURA SU PIPE DELLA STRUTTURA INIZIALIZZATA*/

        napms(timeout);                                             /*SI PONE IL PROCESSO IN ATTESA*/
    } 
    exit(0);
}



/**
 * @brief GESTISCE LA VISUALIZZAZIONE DELLE ENTITA', RILEVA COLLISIONI, GESTISCE IL PUNTEGGIO,TEMPISTICHE E ALTRI ASPETTI GENERALI DEL GIOCO
 * 
 * @param fd_coordinate FILE DESCRIPTOR PIPE
 */
void frogger (int *fd_giocoAttivo, int *fd_coordinate, int *fd_segnali, WINDOW *infoWin, WINDOW *gameBox){

    struct posizione valore_letto, posizioni_entita[NUMERO_ENTITA]; /*STRUTTURA DATI PER LETTURA DATI PIPE E POSIZIONI DELLE ENTITA*/
    struct gameInfo playerInfo;                                     /*STRUTTURA DATI PER INFORMAZIONI SUL PROGRESSO DEL GIOCATORE*/
    struct segnali segnaliCollisioni;

    initPosizioniEntita(posizioni_entita);                          /*INIZIALIZZAZIONE STRUTTURA PER LE POSIZIONI DELLE ENTITA*/
    initPlayerInfo(&playerInfo);                                    /*INIZIALIZZAZIONE INFORMAZIONI DELLA PARTITA*/
    initSegnali(&segnaliCollisioni);

    int totale=0;
    bool giocoAttivo=true;

    close(fd_segnali[0]);
    close(fd_giocoAttivo[0]);
    close(fd_coordinate[1]); 

    while(giocoAttivo){

        aggiornaPosizioni(fd_coordinate, posizioni_entita);              /*AGGIORNA IL VETTORE CHE TIENE TRACCIA DELLE POSIZIONI DELLE ENTITA*/

        gestoreCollisioni(fd_segnali, posizioni_entita, &segnaliCollisioni);
        
        aggiornaGrafica(gameBox, infoWin, playerInfo, posizioni_entita);                  /*STAMPA LE DIVERSE ENTITA SU FINESTRA ADEGUATA*/
        
        /*if (rilevaTana(posizioni_entita[0]))
        {
            totale++;
            stampaSfondo(gameBox, "vittoria");
            giocoAttivo=false;  

        }*/
        if(segnaliCollisioni.ranaAnnegata){
            stampaSfondo(gameBox, "sconfitta");
            giocoAttivo=false;
            napms(300);
        }

        write(fd_segnali[1],&segnaliCollisioni,sizeof(segnaliCollisioni));  
        write(fd_giocoAttivo[1],&giocoAttivo,sizeof(giocoAttivo));  
    }

    return;
}   
