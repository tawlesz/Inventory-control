#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "listaDE.h"

/* Inicializa a lista como vazia. */
void inicializarLista(Lista *lista) {
    /* Protege contra ponteiro nulo antes de acessar os campos. */
    if (lista == NULL) {
        return;
    }
    /* Sem nós: ponteiros de início/fim apontam para NULL e o tamanho é zero. */
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

/* Busca um produto pelo ID percorrendo a lista do início ao fim. */
No *buscarPorId(Lista *lista, int id) {
    No *atual;

    if (lista == NULL) {
        return NULL;
    }

    /* Caminha nó a nó usando o ponteiro "prox" até encontrar o ID. */
    atual = lista->inicio;
    while (atual != NULL) {
        if (atual->produto.id == id) {
            return atual; /* Nó encontrado. */
        }
        atual = atual->prox;
    }

    return NULL; /* Percorreu tudo sem encontrar. */
}

/* Cadastra um produto no fim da lista (inserção no final). */
int cadastrarProduto(Lista *lista, Produto dados) {
    No *novo;

    if (lista == NULL) {
        return -1;
    }

    /* Verifica duplicidade: o ID já deve existir? Então recusa. */
    if (buscarPorId(lista, dados.id) != NULL) {
        return 0;
    }

    /* Aloca memória para o novo nó. */
    novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        return -1;
    }

    /* Copia os dados e liga o novo nó após o antigo fim da lista. */
    novo->produto = dados;
    novo->ant = lista->fim;
    novo->prox = NULL;

    /* Ajusta os encaixes: liga o antigo último nó ao novo. */
    if (lista->fim != NULL) {
        lista->fim->prox = novo;
    } else {
        /* Lista estava vazia: o novo nó também é o início. */
        lista->inicio = novo;
    }

    /* O novo nó passa a ser o fim e o tamanho cresce. */
    lista->fim = novo;
    lista->tamanho++;

    return 1;
}

/* Exibe todos os produtos cadastrados, do início ao fim. */
void listarProdutos(const Lista *lista) {
    No *atual;

    /* Caso a lista esteja vazia ou não exista, informa o usuário. */
    if (lista == NULL || lista->inicio == NULL) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    /* Percorre cada nó e imprime os campos do produto. */
    atual = lista->inicio;
    while (atual != NULL) {
        printf("ID: %d\n", atual->produto.id);
        printf("Nome: %s\n", atual->produto.nome);
        printf("Quantidade: %d\n", atual->produto.quantidade);
        printf("Preco: R$%.2f\n", atual->produto.preco);
        printf("-------------------------\n");
        atual = atual->prox;
    }
}

/* Atualiza os dados de um produto existente, mantendo o ID como chave. */
int atualizarProduto(Lista *lista, int id, Produto novosDados) {
    No *no;

    /* Localiza o nó pelo ID; se não existir, retorna falha. */
    no = buscarPorId(lista, id);
    if (no == NULL) {
        return 0;
    }

    /* Copia o nome de forma segura (limita a MAX_NOME e garante '\0'). */
    no->produto.nome[0] = '\0';
    strncpy(no->produto.nome, novosDados.nome, MAX_NOME - 1);
    no->produto.nome[MAX_NOME - 1] = '\0';
    /* Atualiza os demais campos; o ID permanece o mesmo. */
    no->produto.quantidade = novosDados.quantidade;
    no->produto.preco = novosDados.preco;

    return 1;
}

/* Remove um produto pelo ID, religando os nós vizinhos. */
int excluirProduto(Lista *lista, int id) {
    No *no;

    /* Localiza o nó a ser removido. */
    no = buscarPorId(lista, id);
    if (no == NULL) {
        return 0;
    }

    /* Ajusta o "prox" do nó anterior (ou o início, se for o primeiro). */
    if (no->ant != NULL) {
        no->ant->prox = no->prox;
    } else {
        lista->inicio = no->prox;
    }

    /* Ajusta o "ant" do próximo nó (ou o fim, se for o último). */
    if (no->prox != NULL) {
        no->prox->ant = no->ant;
    } else {
        lista->fim = no->ant;
    }

    /* Libera a memória do nó removido e decrementa o tamanho. */
    free(no);
    lista->tamanho--;

    return 1;
}

/* Libera todos os nós da lista e a deixa vazia novamente. */
void liberarLista(Lista *lista) {
    No *atual;
    No *proximo;

    if (lista == NULL) {
        return;
    }

    /* Guarda o próximo antes de liberar o atual, para não perder a referência. */
    atual = lista->inicio;
    while (atual != NULL) {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    /* Restaura o estado inicial da lista. */
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}