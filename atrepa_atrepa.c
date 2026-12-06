#include "atrepa_atrepa.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ANSI_RESET "\x1b[0m"
#define ANSI_VERMELHO "\x1b[31m"
#define ANSI_VERDE "\x1b[32m"
#define ANSI_AMARELO "\x1b[33m"
#define ANSI_AZUL "\x1b[34m"
#define ANSI_MAGENTA "\x1b[35m"
#define ANSI_CIANO "\x1b[36m"
#define ANSI_BRANCO "\x1b[37m"

void anular_posiçao(Pilha ***tabuleiro, int linha, int coluna) {
  if (tabuleiro != NULL) {
    free(tabuleiro[linha][coluna]);
    tabuleiro[linha][coluna] = NULL;
  }
  return;
}

void organizaçao_p(Pilha ***tabuleiro, int tamanho) {
  anular_posiçao(tabuleiro, 0, 0);
  anular_posiçao(tabuleiro, 0, tamanho - 1);
  anular_posiçao(tabuleiro, tamanho - 1, 0);
  anular_posiçao(tabuleiro, tamanho - 1, tamanho - 1);
  return;
}

void organizaçao_pem(Pilha ***tabuleiro, int tamanho) {
  anular_posiçao(tabuleiro, 0, 0);
  anular_posiçao(tabuleiro, 0, tamanho - 1);
  anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
  anular_posiçao(tabuleiro, tamanho - 1, 0);
  anular_posiçao(tabuleiro, tamanho - 1, tamanho - 1);
  return;
}

void organizaçao_pmp(Pilha ***tabuleiro, int tamanho) {
  anular_posiçao(tabuleiro, 0, 0);
  anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
  anular_posiçao(tabuleiro, tamanho - 1, tamanho - 1);
  return;
}

void layout_tabuleiro(int tamanho) {
  for (int i = 1; i <= tamanho; i++) {
    printf("   %d  ", i);
  }
  printf("\n");
}

void contabilizar_pontos(Pilha ***tabuleiro, int dimensao,
                         int numero_jogadores) {
  int pontos[5] = {0};

  for (int i = 0; i < dimensao; i++) {
    for (int j = 0; j < dimensao; j++) {
      if (tabuleiro[i][j] == NULL)
        continue;

      int peça_ponto = acessar(tabuleiro[i][j]);
      if (peça_ponto >= 1 && peça_ponto <= numero_jogadores) {
        pontos[peça_ponto] += tamanho(tabuleiro[i][j]);
      }
    }
  }

  int ganhador = 0, indice = 0;
  for (int i = 1; i <= numero_jogadores; i++) {
    if (pontos[i] > ganhador) {
      ganhador = pontos[i];
      indice = i;
    }
    printf("Jogador %d: %d\n", i, pontos[i]);
  }

  printf("Grande ganhador: JOGADOR %d\nCom incriveis %d pontos!", indice,
         ganhador);
  return;
}

int jogadores_tabuleiro(Pilha ***tabuleiro, int num_jogadores,
                        int quantidade_peças, int tamanho) {
  int nova_peça = rand() % num_jogadores;
  int quant_peças_jogador = quantidade_peças / num_jogadores;
  int freq[4] = {0};

  for (int i = 0; i < tamanho; i++) {
    for (int j = 0; j < tamanho; j++) {
      if (tabuleiro[i][j] == NULL)
        continue;

      while (1) {
        int nova_peça = rand() % num_jogadores;

        if (freq[nova_peça] < quant_peças_jogador) {
          freq[nova_peça]++;
          int temp = push(tabuleiro[i][j], nova_peça + 1);
          break;
        }
      }
    }
  }

  for (int i = 0; i < num_jogadores; i++) {
    if (freq[i] != quant_peças_jogador)
      return 0;
  }
  return 1;
}

int cor_tabuleiro(Pilha ***tabuleiro, int dimensao) {
  int letra = 97;
  for (int i = 0; i < dimensao; i++) {
    printf("%c", letra + i);
    for (int j = 0; j < dimensao; j++) {
      if (tabuleiro[i][j] == NULL)
        printf(" [  ]   ");
      else if (acessar(tabuleiro[i][j]) == 1) {
        printf(" " ANSI_VERMELHO "[J1]");
        sobrescrito(tamanho(tabuleiro[i][j]));
        printf(" " ANSI_RESET);
      } else if (acessar(tabuleiro[i][j]) == 2) {
        printf(" " ANSI_AMARELO "[J2]");
        sobrescrito(tamanho(tabuleiro[i][j]));
        printf(" " ANSI_RESET);
      } else if (acessar(tabuleiro[i][j]) == 3) {
        printf(" " ANSI_CIANO "[J3]");
        sobrescrito(tamanho(tabuleiro[i][j]));
        printf(" " ANSI_RESET);
      } else if (acessar(tabuleiro[i][j]) == 4) {
        printf(" " ANSI_MAGENTA "[J4]");
        sobrescrito(tamanho(tabuleiro[i][j]));
        printf(" " ANSI_RESET);
      }
    }
    printf("\n");
  }
  return 1;
}

Pilha ***criar_tabuleiro(int num_jogadores, int tamanho) {
  Pilha ***tabuleiro;
  tabuleiro = (Pilha ***)malloc(tamanho * sizeof(Pilha **));
  if (tabuleiro == NULL)
    return NULL;

  int quantidade_peças;

  for (int i = 0; i < tamanho; i++) {
    tabuleiro[i] = (Pilha **)malloc(tamanho * sizeof(Pilha *));
    if (tabuleiro[i] == NULL)
      return NULL;

    for (int j = 0; j < tamanho; j++) {
      tabuleiro[i][j] = criar();
    }
  }

  if (num_jogadores == 2) {
    switch (tamanho) {
    case 5:
      do {
        printf("Digite a quantidade de peças (20 / 24): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 20 && quantidade_peças != 24);
      if (quantidade_peças == 20)
        organizaçao_pem(tabuleiro, 5);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;

    case 6:

      do {
        printf("Digite a quantidade de peças (32 / 36): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 32 && quantidade_peças != 36);
      if (quantidade_peças == 32)
        organizaçao_p(tabuleiro, 6);
      break;

    case 7:
      do {
        printf("Digite a quantidade de peças (44 / 48): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 44 && quantidade_peças != 48);
      if (quantidade_peças == 44)
        organizaçao_pem(tabuleiro, 7);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;

    case 8:

      do {
        printf("Digite a quantidade de peças (60 / 64): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 60 && quantidade_peças != 64);
      if (quantidade_peças == 60)
        organizaçao_p(tabuleiro, 8);
      break;

    case 9:

      do {
        printf("Digite a quantidade de peças (76 / 80): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 76 && quantidade_peças != 80);
      if (quantidade_peças == 76)
        organizaçao_pem(tabuleiro, 9);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;

    case 10:

      do {
        printf("Digite a quantidade de peças (96 / 100): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 96 && quantidade_peças != 100);
      if (quantidade_peças == 96)
        organizaçao_p(tabuleiro, 10);
      break;
    }

  } else if (num_jogadores == 3) {
    switch (tamanho) {
    case 5:
      do {
        printf("Digite a quantidade de peças (21 / 24): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 21 && quantidade_peças != 24);
      if (quantidade_peças == 21)
        organizaçao_p(tabuleiro, 5);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;

    case 6:
      printf("Tabuleiro construido com 36 peças: \n");
      quantidade_peças = 36;
      break;

    case 7:
      do {
        printf("Digite a quantidade de peças (45 / 48): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 45 && quantidade_peças != 48);
      if (quantidade_peças == 45)
        organizaçao_pem(tabuleiro, 7);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;

    case 8:

      do {
        printf("Digite a quantidade de peças (60 / 63): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 60 && quantidade_peças != 63);
      if (quantidade_peças == 60)
        organizaçao_p(tabuleiro, 8);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;
    case 9:

      do {
        printf("Digite a quantidade de peças (78 / 81): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 78 && quantidade_peças != 81);
      if (quantidade_peças == 78)
        organizaçao_pmp(tabuleiro, 9);
      break;

    case 10:
      do {
        printf("Digite a quantidade de peças (96 / 99): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 96 && quantidade_peças != 99);
      if (quantidade_peças == 96)
        organizaçao_p(tabuleiro, 10);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;
    }
  } else if (num_jogadores == 4) {
    switch (tamanho) {
    case 5:
      do {
        printf("Digite a quantidade de peças (20 / 24): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 20 && quantidade_peças != 24);
      if (quantidade_peças == 20)
        organizaçao_pem(tabuleiro, 5);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;

    case 6:
      do {
        printf("Digite a quantidade de peças (32 / 36): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 32 && quantidade_peças != 36);
      if (quantidade_peças == 32)
        organizaçao_p(tabuleiro, 6);
      break;

    case 7:
      do {
        printf("Digite a quantidade de peças (44 / 48): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 44 && quantidade_peças != 48);
      if (quantidade_peças == 44)
        organizaçao_pem(tabuleiro, 7);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;

    case 8:
      do {
        printf("Digite a quantidade de peças (60 / 64): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 60 && quantidade_peças != 64);
      if (quantidade_peças == 60)
        organizaçao_p(tabuleiro, 8);
      break;

    case 9:
      do {
        printf("Digite a quantidade de peças (76 / 80): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 76 && quantidade_peças != 80);
      if (quantidade_peças == 76)
        organizaçao_pem(tabuleiro, 9);
      else
        anular_posiçao(tabuleiro, tamanho / 2, tamanho / 2);
      break;

    case 10:
      do {
        printf("Digite a quantidade de peças (96 / 100): ");
        scanf("%d", &quantidade_peças);
      } while (quantidade_peças != 96 && quantidade_peças != 100);
      if (quantidade_peças == 96)
        organizaçao_p(tabuleiro, 10);
      break;
    }
  }

  layout_tabuleiro(tamanho);
  int jogadores_postos =
      jogadores_tabuleiro(tabuleiro, num_jogadores, quantidade_peças, tamanho);
  // indico na criação do tabuleiro qual peça é de qual jogador
  cor_tabuleiro(tabuleiro, tamanho);
  return tabuleiro;
}

int comer_pilha(Pilha ***tabuleiro, char linha, int coluna, int comida,
                int jogador, int dimensao) {
  if (tabuleiro == NULL)
    return 0;
  int pos_peça_linha = linha - 97;
  int pos_peça_coluna = coluna - 1;

  if (pos_peça_linha < 0 || pos_peça_linha >= dimensao || pos_peça_coluna < 0 ||
      pos_peça_coluna >= dimensao) {
    printf("Jogada invalida\n");
    return -1;
  }

  if (tabuleiro[pos_peça_linha][pos_peça_coluna] == NULL) {
    printf("Escolha de peça incorreta\n");
    return -1;
  }

  if (jogador != acessar(tabuleiro[pos_peça_linha][pos_peça_coluna])) {
    printf("Jogada invalida\n");
    return -1;
  }

  int pos_comida_linha, pos_comida_coluna;
  switch (comida) {
  case 7:
    pos_comida_linha = pos_peça_linha - 1;
    pos_comida_coluna = pos_peça_coluna - 1;
    break;
  case 8:
    pos_comida_linha = pos_peça_linha - 1;
    pos_comida_coluna = pos_peça_coluna;
    break;
  case 9:
    pos_comida_linha = pos_peça_linha - 1;
    pos_comida_coluna = pos_peça_coluna + 1;
    break;
  case 4:
    pos_comida_linha = pos_peça_linha;
    pos_comida_coluna = pos_peça_coluna - 1;
    break;
  case 6:
    pos_comida_linha = pos_peça_linha;
    pos_comida_coluna = pos_peça_coluna + 1;
    break;
  case 1:
    pos_comida_linha = pos_peça_linha + 1;
    pos_comida_coluna = pos_peça_coluna - 1;
    break;
  case 2:
    pos_comida_linha = pos_peça_linha + 1;
    pos_comida_coluna = pos_peça_coluna;
    break;
  case 3:
    pos_comida_linha = pos_peça_linha + 1;
    pos_comida_coluna = pos_peça_coluna + 1;
    break;
  default:
    printf("Jogada invalida\n");
    return -1;
  }

  if (pos_comida_linha < 0 || pos_comida_linha >= dimensao ||
      pos_comida_coluna < 0 || pos_comida_coluna >= dimensao) {
    printf("Jogada invalida\n");
    return -1;
  }

  if (tabuleiro[pos_comida_linha][pos_comida_coluna] == NULL) {
    printf("Escolha de peça para comer incorreta\n");
    return -1;
  }

  if (tamanho(tabuleiro[linha - 97][coluna - 1]) <
      tamanho(tabuleiro[pos_comida_linha][pos_comida_coluna])) {
    printf("Jogada invalida\n");
    return -2;
  }

  Pilha *aux = criar();
  while (tamanho(tabuleiro[pos_peça_linha][pos_peça_coluna]) > 0) {
    push(aux, acessar(tabuleiro[pos_peça_linha][pos_peça_coluna]));
    pop(tabuleiro[pos_peça_linha][pos_peça_coluna]);
  }

  if (tamanho(tabuleiro[pos_peça_linha][pos_peça_coluna]) == 0) {
    free(tabuleiro[pos_peça_linha][pos_peça_coluna]);
    tabuleiro[pos_peça_linha][pos_peça_coluna] = NULL;
  } else
    return 0;

  while (tamanho(aux) > 0) {
    push(tabuleiro[pos_comida_linha][pos_comida_coluna], acessar(aux));
    pop(aux);
  }

  free(aux);
  return 1;
}

void sobrescrito(int tamanho_pilha) {
  const char *numerinhos[10] = {"⁰", "¹", "²", "³", "⁴",
                                "⁵", "⁶", "⁷", "⁸", "⁹"};

  if (tamanho_pilha >= 10)
    printf("%s%s ", numerinhos[tamanho_pilha / 10],
           numerinhos[tamanho_pilha % 10]);
  else
    printf("%s ", numerinhos[tamanho_pilha]);

  return;
}

int acabou_jogo(Pilha ***tabuleiro, int dimensao, int numero_jogadores) {
  int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
  int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};
  // assim eu percorro todos as peças adjacentes

  for (int i = 0; i < dimensao; i++) {
    for (int j = 0; j < dimensao; j++) {
      if (tabuleiro[i][j] == NULL)
        continue;

      for (int w = 0; w < 8; w++) {
        int nx = i + dx[w];
        int ny = j + dy[w];

        if (nx < 0 || ny < 0 || nx >= dimensao || ny >= dimensao)
          continue;
        else if (tabuleiro[nx][ny] == NULL)
          continue;

        // desnecessario...
        //  int cor_alvo = acessar(tabuleiro[nx][ny]);
        //  int cor_atual = acessar(tabuleiro[i][j]);

        if (tamanho(tabuleiro[i][j]) >= tamanho(tabuleiro[nx][ny]))
          return 0;
      }
    }
  }

  contabilizar_pontos(tabuleiro, dimensao, numero_jogadores);
  return 1;
}

int pode_jogar(Pilha ***tabuleiro, int dimensao, int jogador) {
  int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
  int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};
  // assim eu percorro todos as peças adjacentes

  for (int i = 0; i < dimensao; i++) {
    for (int j = 0; j < dimensao; j++) {
      if (tabuleiro[i][j] == NULL || acessar(tabuleiro[i][j]) != jogador)
        continue;

      for (int w = 0; w < 8; w++) {
        int nx = i + dx[w];
        int ny = j + dy[w];

        if (nx < 0 || ny < 0 || nx >= dimensao || ny >= dimensao)
          continue;
        else if (tabuleiro[nx][ny] == NULL)
          continue;

        // desnecessario...
        //  int cor_alvo = acessar(tabuleiro[nx][ny]);
        //  int cor_atual = acessar(tabuleiro[i][j]);

        if (tamanho(tabuleiro[i][j]) >= tamanho(tabuleiro[nx][ny]))
          return 1;
      }
    }
  }

  return 0;
}

void liberar_tabuleiro(Pilha ***tabuleiro, int dimensao) {
  for (int i = 0; i < dimensao; i++) {
    for (int j = 0; j < dimensao; j++) {
      if (tabuleiro[i][j] == NULL)
        continue;
      while (tamanho(tabuleiro[i][j]) > 0)
        pop(tabuleiro[i][j]);
      free(tabuleiro[i][j]);
    }
    free(tabuleiro[i]);
  }

  free(tabuleiro);
  return;
}
