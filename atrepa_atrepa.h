#include "pilhaDinamica.h"
#include <stdio.h>
#include <stdlib.h>

Pilha ***criar_tabuleiro(int, int);
Pilha **mostrar_pilha(Pilha ***, char, int);
int comer_pilha(Pilha ***, char, int, int, int, int);
int acabou_jogo(Pilha ***, int, int);
int cor_tabuleiro(Pilha ***, int);
void layout_tabuleiro(int);
int pode_jogar(Pilha ***, int, int);
void liberar_tabuleiro(Pilha ***, int);
void sobrescrito(int);
