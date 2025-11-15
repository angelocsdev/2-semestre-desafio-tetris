#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5  // Tamanho fixo da fila de peças

// ----------------------------
// Definição da struct Peça
// ----------------------------
typedef struct {
    char nome;  // Tipo da peça ('I', 'O', 'T', 'L')
    int id;     // Identificador único
} Peca;

// ----------------------------
// Variáveis globais da fila
// ----------------------------
Peca fila[TAM_FILA];
int inicio = 0;     // Índice do primeiro elemento
int fim = 0;        // Índice onde será inserido o próximo elemento
int qtd = 0;        // Quantidade atual de elementos na fila
int contadorID = 0; // Gera IDs únicos automaticamente

// -----------------------------------------------
// Função que gera automaticamente uma nova peça
// -----------------------------------------------
Peca gerarPeca() {
    char modelos[4] = {'I', 'O', 'T', 'L'};
    Peca nova;

    nova.nome = modelos[rand() % 4];  // Escolhe um tipo de peça aleatório
    nova.id = contadorID++;           // ID único incremental

    return nova;
}

// -----------------------------------------------
// Função para inserir peça (enqueue)
// -----------------------------------------------
void enqueue() {
    if (qtd == TAM_FILA) {
        printf("\nA fila está cheia! Não é possível inserir mais peças.\n");
        return;
    }

    fila[fim] = gerarPeca();
    fim = (fim + 1) % TAM_FILA;  // Movimento circular
    qtd++;

    printf("\nPeça inserida com sucesso!\n");
}

// -----------------------------------------------
// Função para remover peça (dequeue)
// -----------------------------------------------
void dequeue() {
    if (qtd == 0) {
        printf("\nA fila está vazia! Não há peça para jogar.\n");
        return;
    }

    Peca retirada = fila[inicio];
    inicio = (inicio + 1) % TAM_FILA;
    qtd--;

    printf("\nPeça jogada: [%c %d]\n", retirada.nome, retirada.id);
}

// -----------------------------------------------
// Função para exibir o estado da fila
// -----------------------------------------------
void exibirFila() {
    printf("\n=====================================\n");
    printf("           Fila de Peças\n");
    printf("=====================================\n");

    if (qtd == 0) {
        printf("(fila vazia)\n");
        return;
    }

    int i = inicio;
    for (int c = 0; c < qtd; c++) {
        printf("[%c %d] ", fila[i].nome, fila[i].id);
        i = (i + 1) % TAM_FILA;
    }

    printf("\n=====================================\n");
}

// -----------------------------------------------
// Função principal
// -----------------------------------------------
int main() {
    srand(time(NULL));

    // Inicializar fila com 5 peças
    printf("Inicializando a fila com %d peças...\n", TAM_FILA);
    for (int i = 0; i < TAM_FILA; i++) {
        enqueue();
    }

    int opcao;
    do {
        exibirFila();

        printf("\nOpções:\n");
        printf("1 - Jogar peça (dequeue)\n");
        printf("2 - Inserir nova peça (enqueue)\n");
        printf("0 - Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                dequeue();
                break;
            case 2:
                enqueue();
                break;
            case 0:
                printf("\nSaindo do jogo...\n");
                break;
            default:
                printf("\nOpção inválida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}
