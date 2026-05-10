#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
    char* missao; // Missao alocada dinamicamente 
} Territorio;

// Sorteia e atribui missao 
void atribuirMissao(char** destino, char* missoes[], int totalMissoes) {
    int sorteio = rand() % totalMissoes;
    *destino = (char*) malloc((strlen(missoes[sorteio]) + 1) * sizeof(char));
    strcpy(*destino, missoes[sorteio]);
}

// Verifica missao (logica simples de exemplo) 
int verificarMissao(char* missao, Territorio* mapa, int tamanho) {
    // Exemplo: se a missao contem "3", simulamos que ele precisa de 3 territorios
    if(strstr(missao, "3") != NULL && tamanho >= 3) return 1; 
    return 0; // Nao cumpriu
}

void liberarMemoria(Territorio* mapa, int tamanho) {
    for(int i = 0; i < tamanho; i++) {
        free(mapa[i].missao); // Libera a string da missao 
    }
    free(mapa); // Libera o vetor 
}

int main() {
    srand(time(NULL));
    
    // Vetor de missoes pre-definidas 
    char* bancoMissoes[5] = {
        "Conquistar 3 territorios",
        "Eliminar cor vermelha",
        "Conquistar a Asia",
        "Ter 10 tropas em um territorio",
        "Sobreviver a 5 rodadas"
    };

    int qtd;
    printf("Quantos territorios? ");
    scanf("%d", &qtd);

    Territorio* mapa = (Territorio*) calloc(qtd, sizeof(Territorio));

    for(int i = 0; i < qtd; i++) {
        printf("\nTerritorio %d Nome: ", i+1);
        scanf(" %29[^\n]", mapa[i].nome);
        printf("Cor: ");
        scanf(" %9s", mapa[i].cor);
        mapa[i].tropas = 5; // Valor padrao para teste
        
        // Atribui missao dinamicamente 
        atribuirMissao(&(mapa[i].missao), bancoMissoes, 5);
        printf("Missao secreta: %s\n", mapa[i].missao);
    }

    // Verificacao de vitoria no turno 
    for(int i = 0; i < qtd; i++) {
        if(verificarMissao(mapa[i].missao, mapa, qtd)) {
            printf("\n>>> VITORIA! O territorio %s cumpriu sua missao!\n", mapa[i].nome);
        }
    }

    liberarMemoria(mapa, qtd);
    return 0;
}