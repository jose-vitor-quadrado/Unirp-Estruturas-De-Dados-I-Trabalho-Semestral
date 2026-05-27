// Utilizar as funções de input e output
#include <stdio.h>
// Utilizar a função de teste se é ou não uma letra do alfabeto
#include <ctype.h>
// Funções para trabalhar com strings
#include <string.h>

// Constante que define o maximo de elementos da expressão
#define TAMANHO_MAXIMO 100

// Estrutura da pilha com elementos e topo
typedef struct {
    char elementos[TAMANHO_MAXIMO];
    int topo;
} Pilha;

// Inicializa o topo com -1 para evitar erros
void inicializar(Pilha *p) {
    p->topo = -1;
}

// Evitar repetição de condição
int vazia(Pilha *p) {
    return p->topo == -1;
}

// Adiciona um elemento novo ao topo
void push(Pilha *p, char c) {
    p->elementos[++p->topo] = c;
}

// Retirar o elemento do topo
char pop(Pilha *p) {
    return p->elementos[p->topo--];
}

// Retorna o elemento que está no topo
char topo(Pilha *p) {
    return p->elementos[p->topo];
}

// Define as prioridades de operadores
int prioridadeDeOperadores(char op) {
    // Maior prioridade
    if (op == '*' || op == '/') {
        return 2;
    }
    // Menor prioridade
    if (op == '+' || op == '-') {
        return 1;
    }

    // Caso não tenha operadores
    return 0;
}

void infixaParaPosfixa(char infixa[], char posfixa[]) {
    // Cria e inicializa a pilha com o topo valendo -1
    Pilha p;
    inicializar(&p);

    // Índice da posfixa
    int j = 0;

    for (int i = 0; i < strlen(infixa); i++) {
        char c = infixa[i];

        // Ignora espaços
        if (c == ' ') {
            continue;
        }

        // Se for operando (letra)
        if (isalpha(c)) {
            posfixa[j++] = c;
        }
        // Se for '('
        else if (c == '(') {
            push(&p, c);
        }
        // Se for ')'
        else if (c == ')') {
            while (!vazia(&p) && topo(&p) != '(') {
                posfixa[j++] = pop(&p);
            }
            pop(&p);
        }
        // Se for operador
        else {
            while (!vazia(&p) && prioridadeDeOperadores(topo(&p)) >= prioridadeDeOperadores(c)) {
                posfixa[j++] = pop(&p);
            }
            push(&p, c);
        }
    }

    // Remove os operadores restantes
    while (!vazia(&p)) {
        posfixa[j++] = pop(&p);
    }
    posfixa[j] = '\0';
}

int main() {
    // Inicia os vetores
    char infixa[TAMANHO_MAXIMO];
    char posfixa[TAMANHO_MAXIMO];
    
    // Recebe os dados do usuário
    printf("Digite a expressao infixa: ");
    fgets(infixa, TAMANHO_MAXIMO, stdin);

    // Encontra a posição do \n e muda para \0 para determinar o final do vetor
    infixa[strcspn(infixa, "\n")] = '\0';

    // Chama a função que converte a expressão de infixa para posfixa
    infixaParaPosfixa(infixa, posfixa);

    // Por fim mostra na tela ambas as expressões
    printf("\nExpressao Infixa: %s\n", infixa);
    printf("\nExpressao Posfixa: %s\n", posfixa);

    return 0;
}