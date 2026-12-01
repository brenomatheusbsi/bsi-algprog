#include <stdio.h>
#include <string.h>
#include <ctype.h>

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

//Por conta do fgets armazenar o enter, preciso mudar isso para o isspace funcionar na função abaixo
//1b
void limpadorDeEspaco(char string[]){
    for(int i = 0; string[i] != '\0'; i++){
        if(string[i] =='\n'){
            string[i]='\0';
            break;
        }
    }
}

//HUMBERTO CHECA ISSO AQUI FAZENDO O FAVOR Q ESSE RETORNO N TA FAZENDO SENTIDO N 

//Checa se a entrada do usuario ta vazia
//1b
/*void validadorDeEntradaVazia(char string[]){
    if(strlen(string)==0){
        printf("Sem resultados para '%s' \n Tente novamente \n" ,string);
        break;
    }
}

//checa se o usuario so digitou espaco
//1b
    
    void verificadorDeEspaco(char string[]){
        for(int i = 0; i < strlen(buscador); i++){
        if(isspace(string[i])) == 0){
            printf("Sem resultados para '%s' \n Tente novamente \n" ,string);
            break;   
        }
    }
 }
*/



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
            return i; // retorna i pq precisamos da opcao caso seja duplicada e o avaliador queira sobrescrever sobre a equipe existente
        }
    }
    return -1; // retorna -1 pq nao e um valor existente no vetor significando que nao e duplicado
    // Corrigir a regra de equipe duplicada: Hoje o código dele rejeita nomes repetidos ("Erro: ja existe...").
    // O item 1 do enunciado pede para perguntar se o usuário quer atualizar os dados daquela equipe existente 
    // e, se confirmar, sobrescrever instituição, integrantes e zerar o desempenho dela.
}

int cadastrarEquipe(struct Equipe equipes[], int qtd_equipes) {
    char temporario[51];
    int indice; // vai servir de parametro pro loop continuar se o nome da equipe estiver repetido
    int opcao = 0; // 1 atualiza a existente e 0 cadastra uma nova
    int novo_nome;

    do {
        printf("Nome da equipe: \n");
        entradaTexto50(temporario); // passa pela verificacao do tamanho

        indice = verificarEquipeDuplicada(equipes, qtd_equipes, temporario); // compara se a entrada ja ta cadastrada
        
        if (indice != -1) {
            printf("Ja existe uma equipe com esse nome!\n");
            do {
                printf("Deseja atualizar os dados da equipe existente? (1 - Sim / 0 - Nao, cadastrar nova): \n");
                scanf("%d", &opcao);
                getchar(); // remove o enter no scanf pra n atrapalhar o proximo fgets
            } while (opcao != 0 && opcao != 1);

            if (opcao == 1) {
                novo_nome = indice; // escolhe reescrever o nome da equipe ja existente guardada nesse indice
                break;                 // força a saida do loop do do-while
            }
            // se a opcao for 0, o novo_nome recebe a posicao seguinte do vetor pra cadastrar uma nova equipe
        } else {
            novo_nome = qtd_equipes;
        }

    } while (indice != -1); // roda esse loop ate a entrada nao ser igual a uma existente
    
    strcpy(equipes[novo_nome].nome_equipe, temporario);

    printf("Nome da instituicao: \n");
    entradaTexto50(equipes[novo_nome].nome_instituicao);

    for (int i = 0; i < 3; i++) {
        printf("Nome do integrante %d: \n", i + 1);
        entradaIntegrante(equipes[novo_nome].nome_integrante[i]);
    }

    if (opcao == 1) {
        printf("Dados da equipe atualizados com sucesso!\n");
        return 0; // retorna 0 para avisar que nao aumentou a quantidade total de equipes e avisa la no menu pra nao somar
    } else {
        printf("Equipe cadastrada com sucesso!\n");
        return 1; // retorna 1 para avisar que uma nova equipe foi adicionada e soma na qtd total la no menu
    } 
}


void buscaInstituição(struct equipe equipes[], quantidade_equipes){
    char buscador[51];
    int equipesEncontradas = 0;
    int indices[5000];
    // pede e armazena o nome da instituição ao usuario
    printf("Digite o nome da instituição a ser buscada: ");
    fgets(buscador,51,stdin);
    limpadorDeEspaco(buscador);
     //validador de espaço entrada vazia       
    validadorDeEntradaVazia(buscador);
    verificadorDeEspaco(buscador);

    //Lógica dessa parte:
    // O for vai percorrer a parte de instituições dos structs e armazenar quando o buscador for igual 
    // ao nome da inst, nisso o contador de equipe vai aumentar, caso seja 0 o cod vai entender que não 
    // há instituição cadastrada com aquele nome 
    for(int cont = 0; cont < quantidade_equipes; cont++ ){
        if(strcmp(buscador,equipes[cont].nome_instituição) == 0){
            indices[equipesEncontradas] = cont;
            equipesEncontradas ++;
        }
    }

    // Se não achou nenhuma avisa e chama a função de novo, caso ache, mostra as equipes e os integrantes da mesma.
    if(equipesEncontradas == 0){
        printf("Sem resultados para '%s' \n Tente novamente \n" ,buscador);
    }
    else{     
        for(int cont = 0;cont < equipesEncontradas; cont++ ){
            printf("%s \n \n %s \n", equipes[indices[cont]].nome_equipe , equipes[indices[cont]].nome_integrante[0]);
            printf("%s \n %s \n", equipes[indices[cont]].nome_integrante[1] , equipes[indices[cont]].nome_integrante[2]);
        }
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


struct Competicao submeter( struct Competicao comp ) {
    if (comp.qtd_equipes == 0) {
        printf("não há equipes cadastradas ainda!");
        return comp;
    }
    printf("Digite o nome da equipe: ");
    char nome_busca[51];
    int pos_equipe_vetor = -1;
    do {
        entradaTexto50(nome_busca);
        for ( int i = 0; i < (comp.qtd_equipes); i++ ) {
            if ( strcmp(comp.equipes[i].nome_equipe, nome_busca) == 0 ) {
            pos_equipe_vetor = i;
            break;
            }
        }
        if (pos_equipe_vetor == -1) {
        printf("Equipe não encontrada, digite novamente! ");
        }
    } while (pos_equipe_vetor == -1);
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
            if (comp->qtd_equipes >= 5000) {
                printf("Erro: limite de 5000 equipes atingido!\n");
            } else {
                
                if (cadastrarEquipe(comp->equipes, comp->qtd_equipes) == 1) {
                    comp->qtd_equipes++; // se for igual a 1, uma nova equipe foi adicionada, se nao, continua a mesma qtd
                }
                // Se devolveu 0 (atualizou existente), ele pula o if e nao soma nada
            }
            break;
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


























