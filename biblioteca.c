#include <stdio.h>   // biblioteca padrão de entrada e saída
#include <stdlib.h>  // biblioteca para funções utilitárias de propósito geral
#include <string.h>  // biblioteca de manipulação de strings 
#pragma execution_character_set("utf-8")
#define MAX_LIVROS 50
#define MAX_EMPRESTIMOS 100 // Aqui definimos uma capacidade para empréstimos.
#define TAM_STRING 100

// Estrutura para armazenar os livros
struct Livro {
    char nome[TAM_STRING];
    char autor[TAM_STRING];
    char editora[TAM_STRING];
    int edicao;
    int disponivel; // 1 para sim, 0 para não.
};

// Struct para armazenar informações do empréstimo.
struct emprestimo {
    int indiceLivro; // Para saber qual livro do array 'biblioteca' foi emprestado.
    char nomeUsuario[TAM_STRING];
};

// Função para limpar o buffer de entrada
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// --- Função Principal (main) ---
int main() {
    // 1. ALOCAÇÃO DINÂMICA DE MEMÓRIA
    struct Livro *biblioteca;
    struct emprestimo *emprestimos;

    // Usamos calloc para o array de livros (num_elementos tamanho_de_cada_elemento)
    // Vantagem: inicializa toda a memória com zeros.
    biblioteca = (struct Livro *)calloc(MAX_LIVROS, sizeof(struct Livro));

    // Usamos malloc para o array de empréstimos. malloc(tamanho_total_em_bytes)
    emprestimos = (struct emprestimo *)malloc(MAX_EMPRESTIMOS * sizeof(struct emprestimo));

    // VERIFICAÇÃO DE ALOCAÇÃO DE MEMÓRIA.
    if (biblioteca == NULL || emprestimos == NULL) {
        printf("Erro: Falha ao alocar memória.\n");
        return 1; // Retorna 1 para indicar um erro.
    }

    int totalLivros = 0;
    int totalEmprestimos = 0;
    int opcao;

    do {
        printf("======================================\n");
        printf("      Biblioteca - Menu Principal\n");
        printf("======================================\n");
        printf("1 - Cadastrar novo livro\n");
        printf("2 - Listar todos os livros\n");
        printf("3 - Realizar empréstimo\n");
        printf("4 - Listar empréstimos\n");
        printf("0 - Sair\n");
        printf("======================================\n");
        printf("Escolha uma opção: ");

        scanf("%d", &opcao);
        limparBufferEntrada();

        switch (opcao) {
            case 1:
                printf("\n--- Cadastro de Novo Livro ---\n");

                if (totalLivros < MAX_LIVROS) {
                    printf("Digite o nome do livro: ");
                    fgets(biblioteca[totalLivros].nome, TAM_STRING, stdin);
                    biblioteca[totalLivros].nome[strcspn(biblioteca[totalLivros].nome, "\n")] = '\0';

                    printf("Digite o autor: ");
                    fgets(biblioteca[totalLivros].autor, TAM_STRING, stdin);
                    biblioteca[totalLivros].autor[strcspn(biblioteca[totalLivros].autor, "\n")] = '\0';

                    printf("Digite a editora: ");
                    fgets(biblioteca[totalLivros].editora, TAM_STRING, stdin);
                    biblioteca[totalLivros].editora[strcspn(biblioteca[totalLivros].editora, "\n")] = '\0';

                    printf("Digite a edição: ");
                    scanf("%d", &biblioteca[totalLivros].edicao);
                    limparBufferEntrada();

                    // Ao cadastrar, o livro automaticamente se torna disponível.
                    biblioteca[totalLivros].disponivel = 1;

                    totalLivros++;

                    printf("\nLivro cadastrado com sucesso!\n\n");
                } else {
                    printf("Limite máximo de livros atingido.\n");
                }
                printf("\nPressione Enter para continuar...");
                getchar();
                break;

            case 2: // LISTAGEM DE LIVROS
                printf("\n--- Lista de Livros ---\n");
                if (totalLivros == 0) {
                    printf("Nenhum livro cadastrado.\n");
                } else {
                    for (int i = 0; i < totalLivros; i++) {
                        printf("\nLivro %d:\n", i + 1);
                        printf("Nome: %s\n", biblioteca[i].nome);
                        printf("Autor: %s\n", biblioteca[i].autor);
                        printf("Editora: %s\n", biblioteca[i].editora);
                        printf("Edição: %d\n", biblioteca[i].edicao);
                    }
                }
                printf("------------\n");
                break;

            case 3: // REALIZAR EMPRÉSTIMO
                printf("\n--- Realizar Empréstimo ---\n\n");

                if (totalEmprestimos >= MAX_EMPRESTIMOS) {
                    printf("Limite de empréstimos atingido!\n");
                } else {
                    printf("Livros disponíveis:\n");
                    int disponiveis = 0;
                    for (int i = 0; i < totalLivros; i++) {
                        if (biblioteca[i].disponivel) {
                            printf("%d - %s\n", i + 1, biblioteca[i].nome);
                            disponiveis++;
                        }
                    }
                    if (disponiveis == 0) {
                        printf("Nenhum livro disponível para empréstimo.\n");
                    } else {
                        printf("\nDigite o número do livro que deseja emprestar: ");
                        int numLivro;
                        scanf("%d", &numLivro);
                        limparBufferEntrada();

                        int indice = numLivro - 1; // Converte para o índice do array (0 a N-1).

                        if (indice >= 0 && indice < totalLivros && biblioteca[indice].disponivel) {
                            printf("Digite o nome do usuário que está pegando o livro: ");
                            fgets(emprestimos[totalEmprestimos].nomeUsuario, TAM_STRING, stdin);
                            emprestimos[totalEmprestimos].nomeUsuario[strcspn(emprestimos[totalEmprestimos].nomeUsuario, "\n")] = '\0';

                            // Registro do empréstimo
                            emprestimos[totalEmprestimos].indiceLivro = indice;

                            // Atualiza o status do livro para indisponível.
                            biblioteca[indice].disponivel = 0;

                            totalEmprestimos++;
                            printf("\nEmpréstimo realizado com sucesso!\n");
                        } else {
                            printf("\nNúmero de livro inválido ou livro indisponível.\n");
                        }
                    }
                }
                printf("\nPressione Enter para continuar...");
                getchar();
                break;

            case 4: // LISTAR EMPRÉSTIMOS
                printf("--- Lista de Empréstimos ---\n");
                if (totalEmprestimos == 0) {
                    printf("Nenhum empréstimo realizado.\n");
                } else {
                    for (int i = 0; i < totalEmprestimos; i++) {
                        int indiceLivro = emprestimos[i].indiceLivro;
                        printf("-------------------------\n");
                        printf("EMPRÉSTIMO %d\n", i + 1);
                        printf("Livro: %s\n", biblioteca[indiceLivro].nome);
                        printf("Usuário: %s\n", emprestimos[i].nomeUsuario);
                    }
                    printf("---------------------------------------------\n");
                }
                printf("\nPressione Enter para continuar...");
                getchar();
                break;

            case 0:
                printf("Saindo do programa...\n");
                break;

            default:
                printf("Opção inválida. Tente novamente.\n");
                printf("Pressione Enter para continuar...\n");
                getchar();
                break;
        }

    } while (opcao != 0);

    // 2. LIBERAÇÃO DA MEMÓRIA ALOCADA (evita memory leaks)
    free(biblioteca);
    free(emprestimos);

    printf("Memória liberada com sucesso.\n");

    return 0;
}