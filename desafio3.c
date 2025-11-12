#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//--------------------------------------------
// Definições de peças
//--------------------------------------------

typedef struct {
    char nome[20];
    int largura;
    int altura;
    int id; // identificador numérico
} Peca;

//--------------------------------------------
// Pilha dinâmica de peças
//--------------------------------------------

typedef struct Node {
    Peca peca;
    struct Node *prox;
} Node;

typedef struct {
    Node *topo;
    int tamanho;
} Stack;

//--------------------------------------------
// Funções da pilha
//--------------------------------------------

void inicializarStack(Stack *s) {
    s->topo = NULL;
    s->tamanho = 0;
}

int stackVazia(Stack *s) {
    return s->topo == NULL;
}

void push(Stack *s, Peca p) {
    Node *novo = (Node *)malloc(sizeof(Node));
    if (!novo) return;
    novo->peca = p;
    novo->prox = s->topo;
    s->topo = novo;
    s->tamanho++;
}

Peca pop(Stack *s) {
    Peca vazia = {"Vazia", 0, 0, -1};
    if (stackVazia(s)) return vazia;

    Node *temp = s->topo;
    Peca p = temp->peca;
    s->topo = temp->prox;
    free(temp);
    s->tamanho--;
    return p;
}

Peca verTopo(Stack *s) {
    Peca vazia = {"Vazia", 0, 0, -1};
    if (stackVazia(s)) return vazia;
    return s->topo->peca;
}

//--------------------------------------------
// Banco dinâmico de peças
//--------------------------------------------

typedef struct {
    Peca *vetor;
    int qtd;
} BancoPecas;

void inicializarBanco(BancoPecas *b) {
    b->vetor = NULL;
    b->qtd = 0;
}

void adicionarPeca(BancoPecas *b, Peca p) {
    b->vetor = (Peca *)realloc(b->vetor, sizeof(Peca) * (b->qtd + 1));
    b->vetor[b->qtd] = p;
    b->qtd++;
}

void listarPecas(BancoPecas *b) {
    printf("\n--- Peças Registradas ---\n");
    for (int i = 0; i < b->qtd; i++) {
        printf("ID %d | %s | %dx%d\n", b->vetor[i].id, b->vetor[i].nome, b->vetor[i].largura, b->vetor[i].altura);
    }
}

//--------------------------------------------
// Simulação de encaixe tipo Tetris
//--------------------------------------------

#define ALTURA 10
#define LARGURA 6

int grid[ALTURA][LARGURA];

void limparGrid() {
    for (int i = 0; i < ALTURA; i++)
        for (int j = 0; j < LARGURA; j++)
            grid[i][j] = 0;
}

void mostrarGrid() {
    printf("\n--- GRID ---\n");
    for (int i = 0; i < ALTURA; i++){
        for (int j = 0; j < LARGURA; j++){
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int encaixarPeca(Peca p) {
    for (int linha = ALTURA - p.altura; linha >= 0; linha--) {
        int cabe = 1;
        for (int l = 0; l < p.altura; l++) {
            for (int c = 0; c < p.largura; c++) {
                if (grid[linha + l][c] != 0) {
                    cabe = 0;
                    break;
                }
            }
            if (!cabe) break;
        }
        if (cabe) {
            for (int l = 0; l < p.altura; l++)
                for (int c = 0; c < p.largura; c++)
                    grid[linha + l][c] = p.id;
            return 1;
        }
    }
    return 0;
}

//--------------------------------------------
// Menu principal
//--------------------------------------------

int main() {
    Stack pilha;
    BancoPecas banco;
    inicializarStack(&pilha);
    inicializarBanco(&banco);
    limparGrid();
    srand(time(NULL));

    int opc;
    do {
        printf("\n============= TETRIS STACK =============\n");
        printf("1 - Cadastrar peça\n");
        printf("2 - Listar peças\n");
        printf("3 - Empilhar peça (push)\n");
        printf("4 - Desempilhar peça (pop)\n");
        printf("5 - Ver topo da pilha\n");
        printf("6 - Encaixar peça do topo no grid\n");
        printf("7 - Mostrar grid\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opc);
        getchar();

        if (opc == 1) {
            Peca p;
            printf("Nome da peça: ");
            fgets(p.nome, 20, stdin);
            p.nome[strcspn(p.nome, "\n")] = 0;
            printf("Largura: ");
            scanf("%d", &p.largura);
            printf("Altura: ");
            scanf("%d", &p.altura);
            p.id = banco.qtd + 1;
            adicionarPeca(&banco, p);
            printf("Peça cadastrada!\n");
        }
        else if (opc == 2) {
            listarPecas(&banco);
        }
        else if (opc == 3) {
            if (banco.qtd == 0) {
                printf("Nenhuma peça cadastrada.\n");
                continue;
            }
            int id;
            listarPecas(&banco);
            printf("Digite o ID da peça para empilhar: ");
            scanf("%d", &id);
            if (id > 0 && id <= banco.qtd) {
                push(&pilha, banco.vetor[id-1]);
                printf("Peça empilhada!\n");
            } else printf("ID inválido!\n");
        }
        else if (opc == 4) {
            Peca p = pop(&pilha);
            if (p.id == -1) printf("Pilha vazia.\n");
            else printf("Desempilhado: %s\n", p.nome);
        }
        else if (opc == 5) {
            Peca p = verTopo(&pilha);
            if (p.id == -1) printf("Pilha vazia.\n");
            else printf("Topo: %s (%dx%d)\n", p.nome, p.largura, p.altura);
        }
        else if (opc == 6) {
            if (stackVazia(&pilha)) {
                printf("Pilha vazia.\n");
                continue;
            }
            Peca p = pop(&pilha);
            if (encaixarPeca(p)) printf("Peça encaixada no grid!\n");
            else printf("Não foi possível encaixar a peça.\n");
        }
        else if (opc == 7) {
            mostrarGrid();
        }

    } while (opc != 0);

    printf("Saindo...\n");
    return 0;
}
