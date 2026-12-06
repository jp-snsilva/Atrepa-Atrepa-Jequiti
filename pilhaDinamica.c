#include "pilhaDinamica.h"
#include <stdio.h>
#include <stdlib.h>

struct elemento {
  int jogador;
  struct elemento *prox;
};

struct pilha {
  int tamanho;
  struct elemento *topo;
};

Pilha *criar() {
  Pilha *lsquare = (Pilha *)malloc(sizeof(Pilha));
  if (lsquare == NULL)
    return 0;
  lsquare->topo = NULL;
  lsquare->tamanho = 0;
  return lsquare;
}

int push(Pilha *lsquare, int elem) {
  if (lsquare == NULL)
    return 0;
  else {
    Elemento *aux = (Elemento *)malloc(sizeof(Elemento));
    aux->jogador = elem;
    aux->prox = lsquare->topo;
    lsquare->topo = aux;
    lsquare->tamanho++;
  }
  return 1;
}

int pop(Pilha *lsquare) {
  if (lsquare == NULL)
    return 0;
  Elemento *aux = lsquare->topo;
  lsquare->topo = aux->prox;
  free(aux);
  lsquare->tamanho--;
  return 1;
}

int tamanho(Pilha *lsquare) { return lsquare->tamanho; }

int acessar(Pilha *lsquare) {
  if (lsquare == NULL)
    return 0;
  return (lsquare->topo)->jogador;
}
