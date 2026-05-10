#include <stdio.h>
#include <string.h>

// Definicao da struct conforme requisitos
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

int main() {
    Territorio mapa[5]; // Vetor para 5 territorios 

    printf("--- CADASTRO DE TERRITORIOS (NIVEL NOVATO) ---\n");
    
    // Entrada de dados
    for(int i = 0; i < 5; i++) {
        printf("\nTerritorio %d:\n", i + 1);
        printf("Nome: ");
        scanf(" %29[^\n]", mapa[i].nome); // Le string com espacos
        printf("Cor do exercito: ");
        scanf(" %9s", mapa[i].cor);
        printf("Quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
    }

    // Exibicao dos dados cadastrados 
    printf("\n--- TERRITORIOS CADASTRADOS ---\n");
    for(int i = 0; i < 5; i++) {
        printf("Territorio: %s | Cor: %s | Tropas: %d\n", mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }

    return 0;
}