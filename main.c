#include "atrepa_atrepa.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
  srand(time(NULL));

  char inicio_de_jogo[10];
  do {
    printf("Voce quer começar a jogar?\n Digite 'SIM' ou 'NAO': ");
    scanf("%s", inicio_de_jogo);
  } while (strcmp(inicio_de_jogo, "SIM") != 0 &&
           strcmp(inicio_de_jogo, "sim") != 0);

  int numero_jogadores;
  do {
    printf("Digite a quantidade de jogadores(2 / 3 / 4): ");
    scanf("%d", &numero_jogadores);
  } while (numero_jogadores != 2 && numero_jogadores != 3 &&
           numero_jogadores != 4);

  int dimensao;
  do {
    printf("Escolha a dimensao do tabuleiro(5 / 6 / 7 / 8 / 9 / 10): ");
    scanf("%d", &dimensao);
  } while (dimensao != 5 && dimensao != 6 && dimensao != 7 && dimensao != 8 &&
           dimensao != 9 && dimensao != 10);

  Pilha ***tabuleiro = criar_tabuleiro(numero_jogadores, dimensao);
  if (tabuleiro == NULL) {
    printf("Erro ao criar tabuleiro\n");
    return 0;
  }

  int jogador = 1;
  while (!acabou_jogo(tabuleiro, dimensao, numero_jogadores)) {
    if (!pode_jogar(tabuleiro, dimensao, jogador)) {
      printf("\nJogador %d [J%d] sem jogadas validas! Passando a vez...\n",
             jogador, jogador);
      jogador = (jogador % numero_jogadores) + 1;
      continue;
    }
    printf("\n -- Turno do jogador %d [J%d] -- \n", jogador, jogador);

    char linha;
    int coluna, comida;

    printf("Digite a linha (ex: a): ");
    scanf(" %c", &linha);

    printf("Digite a coluna (1 a %d): ", dimensao);
    scanf("%d", &coluna);

    printf("Digite, de acordo com o NUMPAD, a direcao da peca a ser comida: ");
    scanf("%d", &comida);

    if (comer_pilha(tabuleiro, linha, coluna, comida, jogador, dimensao) == 1) {
      printf("\n");
      layout_tabuleiro(dimensao);
      cor_tabuleiro(tabuleiro, dimensao);
      jogador = (jogador % numero_jogadores) + 1;
    } else
      printf("\n Tente novamente, Jogador %d", jogador);
  }

  liberar_tabuleiro(tabuleiro, dimensao);
  printf("\n -- FIM DE JOGO -- \n");

  return 0;
}
