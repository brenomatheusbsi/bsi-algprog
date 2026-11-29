#include <stdio.h>
#include <string.h>

struct Questao {
    int submissoes;
    bool resolvida;
    int tempo;
};

struct Equipe { // Estrutura para armazenar informações de uma equipe
    char nome_equipe[51]; // Nome da equipe
    char nome_instituicao[51]; // Nome da instituição
    char nome_integrante[3][101]; // Nomes dos integrantes da equipe

    struct Questao questoes[14];
    int resolvidas_total;
    int tempo_total;
    
};

struct Competicao { // Estrutura para armazenar informações de uma competição
    struct Equipe equipes[5000]; // Vetor de equipes participantes
    int quantidade_equipes; // Quantidade de equipes participantes
};

struct Submissao { // Estrutura para armazenar informações de uma submissão
    char nome_equipe[51]; // Nome da equipe
    char questao; // Questão submetida
    int tempo_submissao; // Tempo de submissão
    char avaliacao[4]; // Avaliação da submissão
};

void entradaTexto50(char entrada[51]) {
    char temporario[500];
    int tam; // Tamanho do texto inserido
    
    do {
        fgets(temporario, 500, stdin);
        int tam = strlen(temporario);

        if (tam > 0 && temporario[tam - 1] == '\n') {
            temporario[tam - 1] = '\0';
            tam = tam - 1;
        }

        if (tam == 0 || tam > 50) {
            printf("Invalido! Preencha entra 1 em 50: \n");
        }
    } while( tam < 0 && tam > 51 );

    strcpy(entrada, temporario);
}

void entradaIntegrante(char entrada[101]){
    char temporario[500];
    int tam;
    int validador;

    do {
        validador = 1;
        fgets(temporario, 500, stdin);
        tam = 

        if (tam < 5 || tam > 100) {
            validador = 0;
        }

    } while();
}

void menu() {
    int opcao;

    printf("1 - Cadastrar Equipe\n");
    printf("2 -\n");
    printf("3 -\n");
    printf("4 -\n");
    printf("Escolha: \n");
    scanf("%d", &opcao);

    switch(opcao) {
        case 1:
        case 2:
        case 3:
    }
}

int main() {

    Equipe equipes[5000];
    int qtd_equipes = 0;

}


























