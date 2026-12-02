#include <stdio.h>
#include <string.h>
#include "listaDE.h"

// Chamada de funções
static void limparBuffer(void);
static int lerInt(const char *prompt);
static float lerFloat(const char *prompt);
static void lerTexto(const char *prompt, char 
*destino, int tamanho);
static Produto lerProduto(int id);
static void menuCadastrar(Lista *lista);
static void menuConsultar(Lista *lista);
static void menuAtualizar(Lista *lista);
static void menuExcluir(Lista *lista);
static void exibirMenu(void);

// Função principal
int main() {
    Lista estoque;
    inicializarLista(&estoque);

    int opcao;
    do {
        exibirMenu();
        opcao = lerInt("Opcao: ");

        switch(opcao) {
            case 1:
                menuCadastrar(&estoque);
                break;
            
            case 2:
                listarProdutos(&estoque);
                break;
            
            case 3:
                menuConsultar(&estoque);
                break;

            case 4:
                listarProdutos(&estoque);
                menuAtualizar(&estoque);
                break;

            case 5:
                menuExcluir(&estoque);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opção inválida.\n");
        }
    } while(opcao != 0);

    liberarLista(&estoque);
    return 0;
}

// Funções
static void limparBuffer(void) {
    int c;
    while((c = getchar()) != '\n' && c != EOF) {

    }
}

static int lerInt(const char *prompt) {
    int valor;

    printf("%s", prompt);
    while(scanf("%d", &valor) != 1) {
        limparBuffer();
        printf("Entrada inválida. %s", prompt);
    }

    limparBuffer();
    printf("\n");

    return valor;
}

static float lerFloat(const char *prompt) {
    float valor;

    printf("%s", prompt);
    while(scanf("%f", &valor) != 1) {
        limparBuffer();
        printf("Entrada inválida. %s", prompt);
    }

    limparBuffer();

    return valor;
}

static void lerTexto(const char *prompt, char *destino, int tamanho) {
    printf("%s", prompt);

    if(fgets(destino, tamanho, stdin) != NULL) {
        size_t len = strcspn(destino, "\n");
        destino[len] = '\0';
    } else {
        destino[0] = '\0';
    }
}

static Produto lerProduto(int id) {
    Produto p;
    p.id = id;

    lerTexto("nome: ", p.nome, MAX_NOME);
    p.quantidade = lerInt("Quantidade: ");
    p.preco = lerFloat("Preço: ");

    return p;
}

static void menuCadastrar(Lista *lista) {
    int id = lerInt("ID do produto: ");

    if(buscarPorId(lista, id) != NULL) {
        printf("Erro: Já existe um produto com esse ID.\n");
        return;
    }

    Produto p = lerProduto(id);
    int resultado = cadastrarProduto(lista, p);

    if(resultado == 1) {
        printf("\nProduto cadastrado com sucesso!\n");
    } 
    
    else if(resultado == 0) {
        printf("Erro: ID duplicado.\n");
    } 

    else {
        printf("Erro: Falha ao alocar memoria.\n");
    }
}

static void menuConsultar(Lista *lista) {
    int id = lerInt("ID do produto: ");
    No *no = buscarPorId(lista, id);

    if(no == NULL) {
        printf("Produto não encontrado.\n");
        return;
    }

    printf("\nID: %d\n", no -> produto.id);
    printf("Nome: %s\n", no -> produto.nome);
    printf("Quantidade: %d\n", no -> produto.quantidade);
    printf("Preço: R$ %.2f\n", no -> produto.preco);
}

static void menuAtualizar(Lista *lista) {
    int id = lerInt("ID do produto a atualizar: ");

    if(buscarPorId(lista, id) == NULL) {
        printf("Produto não encontrado.\n");
        return;
    }

    Produto novosDados = lerProduto(id);

    if(atualizarProduto(lista, id, novosDados)) {
        printf("Produto atualizado com sucesso.!\n");
    }

    else {
        printf("Erro ao atualizar produto.\n");
    }
}

static void menuExcluir(Lista *lista) {
    int id = lerInt("ID do produto a excluir: ");

    if(excluirProduto(lista, id)) {
        printf("Produto removido com sucesso.!\n");
    }

    else {
        printf("Produto não encontrado.\n");
    }
}

static void exibirMenu(void) {
    printf("\n=== CONTROLE DE ESTOQUE ===\n");
    printf("[1] Cadastrar Produto\t[2] Listar produtos\t[3] Consultar produto\n[4] Atualizar produto\t[5] Excluir produto\t[0] Sair\n\n");
}