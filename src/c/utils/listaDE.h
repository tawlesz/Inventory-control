#ifndef LISTADE_H
#define LISTADE_H

#define MAX_NOME 100

typedef struct Produto {
    int id;
    char nome[MAX_NOME];
    int quantidade;
    float preco;
} Produto;

typedef struct No {
    Produto produto;
    struct No *ant;
    struct No *prox;
} No;

typedef struct Lista {
    No *inicio;
    No *fim;
    int tamanho;
} Lista;

/* Inicializa a lista como vazia. */
void inicializarLista(Lista *lista);

/* Busca um produto pelo ID. Retorna o nó encontrado ou 
NULL. */
No *buscarPorId(Lista *lista, int id);

/* Cadastra um produto no fim da lista.
   Retorna: 1 = sucesso, 0 = ID duplicado, -1 = erro de 
memória. */
int cadastrarProduto(Lista *lista, Produto dados);

/* Exibe todos os produtos cadastrados. */
void listarProdutos(const Lista *lista);

/* Atualiza os dados de um produto existente.
   Retorna: 1 = sucesso, 0 = produto não encontrado. */
int atualizarProduto(Lista *lista, int id, Produto 
novosDados);

/* Remove um produto pelo ID.
   Retorna: 1 = sucesso, 0 = produto não encontrado. */
int excluirProduto(Lista *lista, int id);

/* Libera todos os nós da lista. */
void liberarLista(Lista *lista);

#endif