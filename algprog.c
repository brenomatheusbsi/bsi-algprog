#include <stdio.h>
#include <string.h>

struct Equipe { // Estrutura para armazenar informações de uma equipe
    char nome_equipe[51]; // Nome da equipe
    char nome_instituicao[51]; // Nome da instituição
    char nome_integrante[3][101]; // Nomes dos integrantes da equipe
};

struct Competicao { // Estrutura para armazenar informações de uma competição
    struct Equipe equipes[5000]; // Vetor de equipes participantes
    int quantidade_equipes; // Quantidade de equipes participantes
};

struct submissao { // Estrutura para armazenar informações de uma submissão
    char nome_equipe[51]; // Nome da equipe
    char questao; // Questão submetida
    int tempo_submissao; // Tempo de submissão
    char avaliacao[4]; // Avaliação da submissão
};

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

}


























