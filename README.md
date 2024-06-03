#
#   UNIVERSITA' DEGLI STUDI DI CAGLIARI
#   PROGETTO PER L'ESAME DEL CORSO DI SISTEMI OPERATIVI 
#   A.A 2023/2024
#
#   FROGGER VS PLANTS
#
#   SAMUELE NONNIS
#
#
#   STRUTTURA DEL PROGETTO:
#
#   Entrambe le versioni contengono:
#   - make file
#   - "frogger_lib.h"   -> file header con le dichiarazioni di macro, strutture dati, sprite, funzioni o procedure utilizzate.
#   - "main.c"          -> file sorgente contenente il main 
#   - "entita.c"        -> file sorgente che contiene le definizioni delle procedure associate ad ogni thread/processo 
#   - "grafica.c"       -> file sorgente che contiene le definizioni delle funzioni o procedure utilizzate per gestire la grafica di gioco
#   - "movimenti.c"     -> file sorgente che contiene le definizioni delle funzioni o procedure utilizzate per gestire i movimenti degli oggetti
#   - "logica.c"        -> file sorgente che contiene le definizioni delle funzioni o procedure utilizzate per gestire la logica di gioco 
#                           (inizializzazioni, rilevamento di collisioni, aggiornamento di strutture dati per coordinate o punteggio, etc)
#
#   La versione PROCESSI contiene il seguente file:
#   - "processi.c"      -> file sorgente che contiene la definizione della procedura "gestoreProcessi"
#
#   La versione THREAD contiene il seguente file:
#   - "thread.c"        -> file sorgente che contiene la definizione della procedura "gestoreThread" e altre procedure specifiche della versione thread
#                           (inizializzazioni dati di semafori o buffer coordinate, procedure per il pull/push di dati nel buffer condiviso fra thread)   




