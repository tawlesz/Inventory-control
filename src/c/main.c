// Bibliotecas
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Criação dos "typedef struct" para a lista duplamente encadeada
typedef struct Produto {
    int id;
    char nome[100];
    int quantidade;
    float preco;
} Produto;

typedef struct No {
    Produto produto;
    struct No* ant;
    struct No* prox;
} No;

typedef struct Lista {
    No* inicio;
    No* fim;
    int tamanho;
} Lista;

