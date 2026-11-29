#include <stdio.h>
#include <string.h>

struct Questao {
    int submissoes; // qtd de subm da questao
    bool resolvida; // V ou F
    int tempo; // até resolver
};

struct Equipe { // estrutura informações de uma equipe
    char nome_equipe[51]; 
    char nome_instituicao[51]; 
    char nome_integrante[3][101]; 

    struct Questao questoes[14];
    int resolvidas_total;
    int tempo_total;
    
};

struct Competicao { // estrutura p armazenar info de uma competição
    struct Equipe equipes[5000]; // vetor de equipes participantes buscando dentro da struct Equipe********
    int quantidade_equipes; // qtd de equipes participantes
};

struct Submissao { // estrutura para armazenar informações de uma submissão
    char nome_equipe[51]; // nome da equipe
    char questao; // letra da questao em si
    int tempo_submissao; // qto tempo por submissao
    char avaliacao[4]; // avaliação da submissão
};

void entradaTexto50(char entrada[51]) {
    char temporario[500];
    int tam; // tamanho do texto inserido
    
    do {
        // entrada temporaria que assume que o usuario acertou de primeira
        fgets(temporario, 500, stdin);
        int tam = strlen(temporario);

        // remove o enter do fim da linha e troca por \0
        if (tam > 0 && temporario[tam - 1] == '\n') {
            temporario[tam - 1] = '\0';
            tam = tam - 1;
        }
        
        // verifica se o tamanho esta nos parametros corretos
        if (tam == 0 || tam > 50) {
            printf("Invalido! Preencha entra 1 em 50: \n");
        } else {
            printf("Sucesso! \n");
        }
    } while( tam < 0 && tam > 51 ); // repete toda a funcao enquanto a entrada estiver errada

    strcpy(entrada, temporario); // copia a entrada correta no final para a 
}

void entradaIntegrante(char entrada[101]){
    char temporario[500];
    int tam;
    int validador;

    do {
        validador = 1;
        fgets(temporario, 500, stdin);
        tam = strlen(temporario);

        if (tam > 0 && temporario[tam - 1] == '\n') {
            temporario[tam - 1] == '\0';
            tam = tam - 1;
        }

        if (tam < 5 || tam > 100) {
            validador = 0;
        }

    } while( validador == 0);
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


























