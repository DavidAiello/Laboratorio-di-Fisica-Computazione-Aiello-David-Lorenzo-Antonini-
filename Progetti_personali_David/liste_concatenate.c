#include <stdio.h>
#include <stdlib.h>

typedef struct nodo {
    int valore;
    struct nodo *next;
} Nodo;

int main(void) {
    Nodo *testa = NULL;

    /* costruiamo la lista inserendo ogni nuovo valore in testa */
    for(int v = 0; v < 5; v++) {
        Nodo *nuovo = malloc(sizeof(Nodo));
        if(nuovo == NULL) {
            fprintf(stderr, "Errore: memoria esaurita\n");
            exit(1);
        }
        nuovo->valore = v;
        nuovo->next = testa; // il nuovo nodo punta a quella che era la vecchia testa
        testa = nuovo;       // e diventa lui stesso la nuova testa
    }

    // percorriamo la lista, stampando i valori
    for(Nodo *corrente = testa; corrente != NULL; corrente = corrente->next) {
        printf("%d\n", corrente->valore);
    }

    // liberiamo la memoria, un nodo alla volta
    Nodo *corrente = testa;
    while(corrente != NULL) {
        Nodo *prossimo = corrente->next; // salviamo il puntatore prima di liberare il nodo corrente
        free(corrente);
        corrente = prossimo;
    }

    return 0;
}
