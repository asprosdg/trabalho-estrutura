#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Necessario para o rand()

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Funcao de ataque usando ponteiros para modificar os dados reais 
void atacar(Territorio* atacante, Territorio* defensor) {
    int dado_atacante = (rand() % 6) + 1; // 
    int dado_defensor = (rand() % 6) + 1;

    printf("\nAtaque: %s (%s) vs %s (%s)\n", atacante->nome, atacante->cor, defensor->nome, defensor->cor);
    printf("Dados - Atacante: %d | Defensor: %d\n", dado_atacante, dado_defensor);

    if (dado_atacante > dado_defensor) {
        printf("Resultado: Atacante venceu!\n");
        strcpy(defensor->cor, atacante->cor); // Muda de dono 
        defensor->tropas = atacante->tropas / 2; // Transfere metade das tropas 
        atacante->tropas -= defensor->tropas;
    } else {
        printf("Resultado: Defensor defendeu com sucesso!\n");
        atacante->tropas -= 1; // Atacante perde uma tropa 
    }
}

// Funcao para liberar memoria [cite: 684]
void liberarMemoria(Territorio* mapa) {
    free(mapa);
}

int main() {
    srand(time(NULL)); // Garante aleatoriedade 
    int qtd;

    printf("Quantos territorios deseja criar? ");
    scanf("%d", &qtd);

    // Alocacao dinamica 
    Territorio* mapa = (Territorio*) calloc(qtd, sizeof(Territorio));

    for(int i = 0; i < qtd; i++) {
        printf("\nTerritorio %d Nome: ", i + 1);
        scanf(" %29[^\n]", mapa[i].nome);
        printf("Cor: ");
        scanf(" %9s", mapa[i].cor);
        printf("Tropas: ");
        scanf("%d", &mapa[i].tropas);
    }

    // Simulacao de ataque se houver mais de 1 territorio
    if(qtd >= 2) {
        atacar(&mapa[0], &mapa[1]);
        printf("\n--- POS-ATAQUE ---\n");
        printf("%s: %s, %d tropas\n", mapa[0].nome, mapa[0].cor, mapa[0].tropas);
        printf("%s: %s, %d tropas\n", mapa[1].nome, mapa[1].cor, mapa[1].tropas);
    }

    liberarMemoria(mapa); // Libera memoria alocada dinamicamente 
    return 0;
}