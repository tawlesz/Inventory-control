# Sistema de Controle de Estoque

<p align="center">
  Sistema acadêmico de gerenciamento de estoque, desenvolvido em grupo utilizando a linguagem C e tecnologias web.
</p>

---

## Sobre o projeto

O **Sistema de Controle de Estoque** tem como objetivo desenvolver uma aplicação capaz de gerenciar produtos de maneira simples e organizada.

Atualmente, a lógica principal está implementada em **C** e funciona como uma aplicação de terminal: os produtos são mantidos em memória em uma **lista duplamente encadeada** e manipulados por um menu interativo. Ao encerrar o programa, a memória alocada é liberada; ainda não há persistência em arquivo.

A integração com **WebAssembly (WASM)** e uma interface web estão previstas para permitir que o mesmo código C seja executado no navegador. A estrutura inicial da interface já existe em `web/index.html`.

O projeto também tem como propósito colocar em prática conceitos de programação, estruturas de dados, desenvolvimento web e trabalho colaborativo com Git e GitHub.

## Tecnologias

| Tecnologia | Utilização | Status |
|:--|:--|:--|
| C | Lógica, menu e operações do sistema | Implementado |
| Lista duplamente encadeada | Armazenamento dos produtos em memória | Implementado |
| Makefile | Compilação nativa | Em ajuste (ver [Como executar](#-como-executar)) |
| WebAssembly | Execução do código C no navegador | Planejado |
| Emscripten | Compilação de C para WebAssembly | Planejado |
| HTML | Estrutura da interface web | Estrutura inicial |
| CSS | Estilização da interface | Planejado |
| JavaScript | Comunicação entre a interface e o WASM | Planejado |
| Git e GitHub | Versionamento e colaboração | Em uso |

## Funcionalidades

### Implementadas

- [x] Cadastrar produtos com ID único (nome, quantidade e preço)
- [x] Listar produtos cadastrados
- [x] Consultar produto pelo ID
- [x] Atualizar nome, quantidade e preço de um produto
- [x] Excluir produto pelo ID
- [x] Controlar a quantidade em estoque por meio do campo `quantidade`

### Previstas

- [ ] Persistência dos dados em arquivo
- [ ] Compilação do código C para WebAssembly
- [ ] Interface web para cadastrar, listar, consultar, atualizar e excluir produtos
- [ ] Testes automatizados

O menu atual oferece as seguintes opções:

```
[1] Cadastrar Produto
[2] Listar produtos
[3] Consultar produto
[4] Atualizar produto
[5] Excluir produto
[0] Sair
```

## Como executar

Pré-requisito: compilador `gcc` disponível no sistema.

```bash
mkdir -p build
gcc -Wall -Wextra -Isrc/c/utils \
  src/c/main.c src/c/utils/listaDE.c \
  -o build/controle-estoque
./build/controle-estoque
```

> **Observação:** o `Makefile` atual compila apenas `src/c/main.c`, sem incluir `src/c/utils/listaDE.c`. Por isso, a compilação via `make` ainda apresenta erros de referência indefinida; utilize o comando acima até que o `Makefile` seja atualizado. O comando `make clean` continua válido para remover o diretório `build/`.

## Organização do projeto

```
Inventory-control/
│
├── src/
│   └── c/
│       ├── main.c                 # Menu e interação com o usuário
│       ├── models/                # Reservado para novos tipos de dados
│       ├── structures/            # Reservado para outras estruturas
│       ├── operations/            # Reservado para novas operações
│       └── utils/
│           ├── listaDE.c          # Operações da lista duplamente encadeada
│           └── listaDE.h          # Tipos Produto/No/Lista e protótipos
│
├── web/
│   ├── index.html                 # Estrutura inicial da interface
│   ├── css/                       # Estilos (a implementar)
│   ├── js/                        # Integração com WASM (a implementar)
│   └── assets/                    # Recursos da interface
│
├── wasm/                          # Saída da compilação WebAssembly (planejado)
├── tests/
│   └── c/                         # Testes da lógica em C (a implementar)
├── docs/                          # Documentação complementar
│
├── .gitignore
├── Makefile
└── README.md
```

O diretório `build/` é gerado na compilação e ignorado pelo Git.

## Equipe

Desenvolvido colaborativamente por:

- Thalles Fernando Alves Nonato
- Luan Estrela de Oliveira
- Gabriel Santos Cardoso

## Objetivo acadêmico

Aplicar conhecimentos de programação em C, manipulação de dados com estruturas dinâmicas, integração entre diferentes tecnologias e desenvolvimento colaborativo de software.
