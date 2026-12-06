#include <stdio.h>
#include <stdlib.h>

typedef struct pilha Pilha;

typedef struct elemento Elemento;

Pilha *criar();
int push(Pilha *, int);
int pop(Pilha *);
int tamanho(Pilha *);
int acessar(Pilha *);
