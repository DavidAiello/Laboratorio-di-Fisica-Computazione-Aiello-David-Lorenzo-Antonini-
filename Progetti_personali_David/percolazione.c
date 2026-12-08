#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

typedef struct sito {
    int i, j;
    int occupato;
    int cluster_id;
    struct sito *next; // puntatore al sito successivo nel cluster, o NULL
} Sito;

void aggiungi_in_coda(Sito **coda, Sito *nuovo);

int esplora_cluster(Sito *reticolo, Sito *testa, int L, int id);

int main(int argc, char *argv[]){
  //Primo step, generazione del campo
  //Definizioni delle variabili utili
  srand48(time(NULL));
  int L = atoi(argv[1]);
  double p = atof(argv[2]); // Dopo mi servirà fare un ciclo sulle p?
  
  //definizione del sito
  Sito *reticolo = malloc(L * L * sizeof(Sito)); // Con questo io sto creando una array di strutture 
  for (int j = 0; j < L; j++){
    for(int i = 0; i < L; i++){
      int idx = i + j * L;
      reticolo[idx].i = i;
      reticolo[idx].j = j;
      reticolo[idx].occupato = (drand48() < p);
      reticolo[idx].cluster_id = -1; // Questo serve a dire che in ogni indice del reticolo non è controllato
      reticolo[idx].next = NULL;
    }
  }
  //Inizializzazione del reticolo terminata
  
  //Parto con l'implementazione dell'algoritmo flood fill
  int id = 0; // Mi serve per fare i conteggi
  for(int idx = 0; idx < L * L; idx++){
    if(reticolo[idx].occupato == 1 && reticolo[idx].cluster_id == -1){
      id++;
      int taglia = esplora_cluster(reticolo, &reticolo[idx], L ,id);
      fprintf(stderr, "La taglia del cluster %d\n",taglia);
    }
  }

  //Stampa della tabella
  for(int j = 0; j < L; j++){
    for(int i = 0; i < L ; i++){
      int idx = i + j * L;
      fprintf(stdout,"%i\t",reticolo[idx].cluster_id);
    }
    fprintf(stdout,"\n");
  }

  //Libera  memoria
  free(reticolo);
}

///////


void aggiungi_in_coda(Sito **coda, Sito *nuovo) {
    nuovo->next = NULL;
    (*coda)->next = nuovo;
    *coda = nuovo;
}

int esplora_cluster(Sito *reticolo, Sito *testa, int L, int id) {
    Sito *coda = testa;
    int taglia = 0;

    testa->cluster_id = id;
    testa->next = NULL;

    for(Sito *corrente = testa; corrente != NULL; corrente = corrente->next) {
        taglia++;

	//        int idx = corrente - reticolo; // posizione del sito corrente nell'array

        // i quattro primi vicini: sinistra, destra, sopra, sotto
        int di[4] = {-1, +1,  0,  0};
        int dj[4] = { 0,  0, -1, +1};

        for(int k = 0; k < 4; k++) {
            int vi = corrente->i + di[k];
            int vj = corrente->j + dj[k];

            // scartiamo i vicini fuori dal reticolo
            if(vi < 0 || vi >= L || vj < 0 || vj >= L) {
                continue;
            }

            Sito *vicino = &reticolo[vi + vj * L];

            if(vicino->occupato && vicino->cluster_id == -1) {
                vicino->cluster_id = id;
                aggiungi_in_coda(&coda, vicino);
            }
        }
    }

    return taglia;
}
