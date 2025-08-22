#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ------------------------------------------------------
   OBSERVAÇÕES (anotações minhas):
   - Implementação da fila de peças futuras do Tetris Stack.
   - Usei fila circular com tamanho fixo de 5 posições.
   - Estrutura de dados: struct Peca { nome, id }.
   - Funções principais: enqueue (inserir), dequeue (remover), exibirFila.
   - As peças são geradas automaticamente por gerarPeca().
   - Controle de frente e tras da fila para reaproveitamento de espaço.
   ------------------------------------------------------ */

#define TAM_FILA 5

// Estrutura que representa uma peça do jogo
typedef struct {
    char nome;  // tipo da peça: 'I', 'O', 'T', 'L'
    int id;     // identificador único
} Peca;

// Estrutura da fila circular
typedef struct {
    Peca itens[TAM_FILA];
    int frente;
    int tras;
    int qtd;
} Fila;

// Variável global para gerar IDs incrementais
int contadorId = 0;

// -------------------- Funções da Fila --------------------

// Inicializa a fila
void inicializarFila(Fila *f) {
    f->frente = 0;
    f->tras = -1;
    f->qtd = 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *f) {
    return f->qtd == TAM_FILA;
}

// Verifica se a fila está vazia
int filaVazia(Fila *f) {
    return f->qtd == 0;
}

// Gera automaticamente uma peça com tipo aleatório
Peca gerarPeca() {
    Peca nova;
    char tipos[] = {'I', 'O', 'T', 'L'};
    int sorteio = rand() % 4;
    nova.nome = tipos[sorteio];
    nova.id = contadorId++;
    return nova;
}

// Insere peça no final da fila (enqueue)
void enqueue(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("\nA fila de pecas esta cheia! Nao foi possivel inserir.\n");
        return;
    }
    f->tras = (f->tras + 1) % TAM_FILA;
    f->itens[f->tras] = p;
    f->qtd++;
    printf("\nPeca [%c %d] inserida com sucesso!\n", p.nome, p.id);
}

// Remove peça da frente da fila (dequeue)
void dequeue(Fila *f) {
    if (filaVazia(f)) {
        printf("\nA fila esta vazia! Nao ha peca para jogar.\n");
        return;
    }
    Peca removida = f->itens[f->frente];
    f->frente = (f->frente + 1) % TAM_FILA;
    f->qtd--;
    printf("\nJogando peca [%c %d]...\n", removida.nome, removida.id);
}

// Exibe o estado atual da fila
void exibirFila(Fila *f) {
    printf("\nFila de pecas: ");
    if (filaVazia(f)) {
        printf("(vazia)\n");
        return;
    }
    int i, idx;
    for (i = 0; i < f->qtd; i++) {
        idx = (f->frente + i) % TAM_FILA;
        printf("[%c %d] ", f->itens[idx].nome, f->itens[idx].id);
    }
    printf("\n");
}

// -------------------- Programa Principal --------------------
int main() {
    Fila fila;
    int opcao;
    srand(time(NULL));

    inicializarFila(&fila);

    // Inicializa a fila com 5 peças
    for (int i = 0; i < TAM_FILA; i++) {
        enqueue(&fila, gerarPeca());
    }

    do {
        exibirFila(&fila);

        printf("\n1. Jogar peca (dequeue)\n");
        printf("2. Inserir nova peca (enqueue)\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                dequeue(&fila);
                break;
            case 2:
                enqueue(&fila, gerarPeca());
                break;
            case 0:
                printf("\nSaindo do sistema...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }

        printf("\nPressione Enter para continuar...");
        getchar(); // consome \n
        getchar(); // espera Enter

    } while (opcao != 0);

    return 0;
}
