#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int main(int argc, char *argv[]){
  //Generazione del campo di prova
  int *occupato = malloc(L * L * sizeof(int));
  srand48(time(NULL));
  for(int j = 0; j < L; j++) {
    for(int i = 0; i < L; i++) {
      occupato[i + j * L] = (drand48() < p);
    }
  }
}
