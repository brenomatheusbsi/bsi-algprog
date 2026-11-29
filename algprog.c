#include <stdio.h>
#include <string.h>

struct Questao {
    int submissoes; // qtd de subm da questao
    bool resolvida; // V ou F
    int tempo; // até resolver

    // ta faltando um aqui = Veredito final ou indicador visual da questão no placar ('A', 'X', '-')
};

struct Equipe { // estrutura informações de uma equipe
    char nome_equipe[51]; 
    char nome_instituicao[51]; 
    char nome_integrante[3][101]; 

    struct Questao questoes[14]; //vetor das 14 questoes
    int resolvidas_total;
    int tempo_total;   
};

struct Competicao { // estrutura p armazenar info da competição
    struct Equipe equipes[5000]; // vetor de equipes participantes buscando dentro da struct Equipe********
    int qtd_equipes; // qtd de equipes participantes
};

struct Submissao { // estrutura para armazenar informações de uma submissão
    char nome_equipe[51]; // nome da equipe
    char questao; // letra da questao em si
    int tempo_submissao; // qto tempo por submissao
    char avaliacao[4]; // avaliação da submissão
};

void entradaTexto50(char entrada[51]) { // valida a entrada de texto com no maximo 50 caracteres
    char temporario[500];
    int tam; // tamanho do texto inserido
    
    do {
        // entrada temporaria que assume que o usuario acertou de primeira
        fgets(temporario, 500, stdin);
        tam = strlen(temporario);

        // remove o enter do fim da linha e troca por \0
        if (tam > 0 && temporario[tam - 1] == '\n') {
            temporario[tam - 1] = '\0';
            tam = tam - 1;
        }
        
        // verifica se o tamanho esta nos parametros corretos
        if (tam == 0 || tam > 50) {
            printf("Invalido! Preencha entre 1 em 50: \n");
        } else {
            printf("Sucesso! \n");
        }
    } while( tam == 0 || tam > 50 ); // repete toda a funcao enquanto a entrada estiver errada

    strcpy(entrada, temporario); // copia a entrada correta no final para a variavel da struct
}

void entradaIntegrante(char entrada[101]){
    char temporario[500];
    int tam;
    int validador;

    do {
        // entrada temporaria que assume que o usuario acertou de primeira
        validador = 1; // serve como um interruptor que desliga se falhar em qualquer uma das validacoes
        int tem_letra = 0; // ainda nao tem letra
        int tem_espaco = 0; // ainda nao tem espaco
        
        fgets(temporario, 500, stdin);
        tam = strlen(temporario);

        // remove o enter do fim da linha e troca por \0
        if (tam > 0 && temporario[tam - 1] == '\n') {
            temporario[tam - 1] = '\0';
            tam = tam - 1;
        }

        // verifica se o tamanho esta nos parametros corretos
        if (tam < 5 || tam > 100) {
            validador = 0;
        }

        for (int i = 0; i < tam; i++){
            char caracter = temporario[i];

            //seguindo a ordem alfabetica da tabela ASCII
            if ((caracter >= 'A' && caracter <= 'Z') || (caracter >= 'a' && caracter <= 'z')) {
                tem_letra = 1; // encontrou letra na entrada do usuario
            } else if (caracter == ' ') {
                tem_espaco = 1; // encontrou espaco na entrada do usuario
            } else if (caracter == '-' || caracter == '\'') { 
                // hifen e apostrofo nao altera a validacao pq sao aceitos
            } else {
                validador = 0; // qlqr outro caracter reprova
            }
        }

        if (tem_letra == 0 || tem_espaco == 0) { // verifica se tem nome(letra) e sobrenome(se houver espaco)
            validador = 0; // se nao tiver, reprova
        }

        if (validador == 0) {
            printf("Nome invalido! Preencha nome e sobrenome (5 a 100 letras, sem acentos ou numeros): \n");
        }

    } while( validador == 0);

    strcpy(entrada, temporario); // copia a entrada correta no final para a variavel da struct
}

int verificarEquipeDuplicada(struct Equipe equipes[], int qtd_equipes, char nome_equipe[51]){
    for (int i = 0; i < qtd_equipes; i++) {
        if (strcmp(equipes[i].nome_equipe, nome_equipe) == 0) {
            return 1; // se retornar 1 e pq ja existe
        }
    }
    return 0; // Nome livre
}

void cadastrarEquipe(struct Equipe equipes[], int qtd_equipes) {
    char temporario[51];
    int duplicada; // vai servir de parametro pro loop continuar se o nome da equipe estiver repetido
    
    do {
        printf("Nome da equipe: \n");
        entradaTexto50(temporario); // passa pela verificacao do tamanho

        duplicada = verificarEquipeDuplicada(equipes, qtd_equipes, temporario); // compara se a entrada ja ta cadastrada
        
        if (duplicada == 1) {
            printf("Erro: ja existe uma equipe com esse nome! Digite outro.\n");
        }    
    } while (duplicada == 1); // roda esse loop ate a entrada nao ser igual a uma existente
    
    strcpy(equipes[qtd_equipes].nome_equipe, temporario); //copia o texto de temporario para nome_equipe

    printf("Nome da instituição: \n");
    entradaTexto50(equipes[qtd_equipes].nome_instituicao); // passa pela verificacao de tamanho

    for (int i = 0; i < 3; i++) {
        printf("Nome do integrante %d: \n", i + 1);
        entradaIntegrante(equipes[qtd_equipes].nome_integrante[i]); //passa pelo vetor cadastrando os integrantes
    }

    printf("\nEquipe cadastrada com sucesso!\n"); 
}
















void buscaInstituição(struct equipe equipes[], quantidade_equipes){
    char buscador[51];
    int equipesEncontradas = 0;
    int indices[5000];
    // pede e armazena o nome da instituição ao usuario
    printf("Digite o nome da instituição a ser buscada: ");
    fgets(buscador,51,stdin);

    // Aqui vai estar o sistema de indices que vai ser usado no booble sort 
    //e coloca o validador aqui dentro que fica mais facil bb, ent capricha no codiguin do free fire

    //Lógica dessa parte:
    // O for vai percorrer a parte de instituições dos structs e armazenar quando o buscador for igual 
    // ao nome da inst, nisso o contador de equipe vai aumentar, caso seja 0 o cod vai entender que não 
    // há instituição cadastrada com aquele nome 
    for(int cont = 0; cont < 5000; cont++ ){
        if(strcmp(buscador,equipes[cont].nome_instituição) == 0){
            indices[equipesEncontradas] = cont;
            equipesEncontradas ++;
        }
    }
    if(equipesEncontradas == 0){
        printf("Sem resultados para '%s'/n " ,buscador);
        buscaInstituição();
    }
    else{
        
    }








}









// função de ordenação ( bubble sort )
// O BOBBLE SORT SEGUINTE È UM MODELO DO SLIDE DO PROF PRA VC SE BASEAR!!!!

void bubble_sort( int arr [], int tam ) {
    for( int topo = tam-1; topo > 0; topo-- )
        // varremos o array "simulando" a subida das bolhas
        for( int p_bolha = 0; p_bolha < topo; p_bolha++ )
        // cada bolha sobe se é maior do que a seguinte
            if( arr[p_bolha] > arr[p_bolha+1] )
                troca( arr, p_bolha, p_bolha+1 );

}

//SEU BUBBLE SORT 
// Aqui vc vai mexer com um vetor de indice que vc ainda n criou bb, vai criar na parte de instituição
// ESQUECE N HEIN 

void bubble_sort(equipes[], )


void submeter( struct Competicao comp ) {

    return comp;
}

void menu() { // menu principal do programa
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
    // resolvidas_total, tempo_total, struct questao submissoes e tempo = 0 -> analisar se vai receber
    // valores antes de serem usadas, para não receber lixo de memória e quebrar o código
    struct Competicao maratonaprog;
    maratonaprog.qtd_equipes = 0;
    submeter( maratonaprog );
}


























