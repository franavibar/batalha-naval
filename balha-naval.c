#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_TABULEIRO 5
#define AGUA ' '
#define NAVIO 'N'
#define ERRO 'O'
#define ACERTO 'X'

int main() {
    srand(time(NULL));

    char tabuleiro_navios[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    char tabuleiro_ataque[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];

    int navios_restantes = 3;
    int i, j;
    int tiro_linha, tiro_coluna;
    int jogando = 1;

    for (i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro_navios[i][j] = AGUA;
            tabuleiro_ataque[i][j] = AGUA;
        }
    }

    tabuleiro_navios[1][1] = NAVIO;
    tabuleiro_navios[3][0] = NAVIO;
    tabuleiro_navios[4][4] = NAVIO;

    printf("Batalha Naval Iniciada! Encontre os %d navios!\n", navios_restantes);

    while (jogando == 1) {

        printf("\n--- Tabuleiro de Ataque ---\n");
        printf("  0 1 2 3 4\n");

        for (i = 0; i < TAMANHO_TABULEIRO; i++) {
            printf("%d ", i);
            for (j = 0; j < TAMANHO_TABULEIRO; j++) {
                printf("%c ", tabuleiro_ataque[i][j]);
            }
            printf("\n");
        }

        printf("\nNavios restantes: %d\n", navios_restantes);
        
        printf("Digite a LINHA do tiro (0 a %d): ", TAMANHO_TABULEIRO - 1);
        if (scanf("%d", &tiro_linha) != 1) {
            printf("Entrada invalida! Tente novamente.\n");
            while (getchar() != '\n'); 
            continue;
        }
        
        printf("Digite a COLUNA do tiro (0 a %d): ", TAMANHO_TABULEIRO - 1);
        if (scanf("%d", &tiro_coluna) != 1) {
            printf("Entrada invalida! Tente novamente.\n");
            while (getchar() != '\n'); 
            continue;
        }
        
        if (tiro_linha < 0 || tiro_linha >= TAMANHO_TABULEIRO || 
            tiro_coluna < 0 || tiro_coluna >= TAMANHO_TABULEIRO) {
            printf("Coordenada fora do tabuleiro! Tente novamente.\n");
            continue;
        }
        
        if (tabuleiro_ataque[tiro_linha][tiro_coluna] != AGUA) {
            printf("Voce JA atirou nessas coordenadas (%d, %d)! Perdeu a vez.\n", 
                   tiro_linha, tiro_coluna);
        }
        else if (tabuleiro_navios[tiro_linha][tiro_coluna] == NAVIO) {
            printf("BOOM! Acertou um navio!\n");
            tabuleiro_ataque[tiro_linha][tiro_coluna] = ACERTO;
            tabuleiro_navios[tiro_linha][tiro_coluna] = ACERTO;
            navios_restantes--;
        }
        else {
            printf("Splash! Tiro na agua.\n");
            tabuleiro_ataque[tiro_linha][tiro_coluna] = ERRO;
        }

        if (navios_restantes <= 0) {
            printf("\nPARABENS CAPITAO! Voce afundou todos os navios inimigos!\n");
            jogando = 0;
        }
        
    }
    
    printf("\n--- FIM DE JOGO ---\n");
    printf("O jogo terminou. Obrigado por jogar!\n");

    return 0;
}