#include <stdio.h>    // biblioteca padrão de entrada e saída
#include <stdlib.h>   // biblioteca para funções utilitárias de propósito geral
#include <string.h>   // biblioteca de manipulação de strings 
#pragma execution_character_set("utf-8")
#include <windows.h>  // Necessário para SetConsoleOutputCP

// --- constantes globais ---
#define MAX_LIVROS 50
#define MAX_EMPRESTIMOS 100 
#define TAM_STRING 100

// --- definição das structs ---
struct Livro {
    char nome[TAM_STRING];
    char autor[TAM_STRING];
    char editora[TAM_STRING];
    int edicao;
    int disponivel; // 1 para sim, 0 para não.
};

struct emprestimo {
    int indiceLivro; 
    char nomeUsuario[TAM_STRING];
};

// --- Protótipos das Funções ---
void limparBufferEntrada();
void exibirMenu();
void cadastrarLivro(struct Livro *biblioteca, int *totalLivros);
void listarLivros(const struct Livro *biblioteca, int totalLivros);
void realizarEmprestimo(struct Livro *biblioteca, struct emprestimo *emprestimos, int *totalEmprestimos, int totalLivros);
void listarEmprestimos(const struct Livro *biblioteca, const struct emprestimo *emprestimos, int totalEmprestimos);
void liberarMemoria(struct Livro *biblioteca, struct emprestimo *emprestimos); 

// --- Função Principal (main) ---
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleOutputCP(CP_UTF8);
    
    // Alocação dinâmica de memória para os arrays
    struct Livro *biblioteca = (struct Livro *) calloc(MAX_LIVROS, sizeof(struct Livro));
    struct emprestimo *emprestimos = (struct emprestimo *) malloc(MAX_EMPRESTIMOS * sizeof(struct emprestimo));

    // Verificação de alocação de memória
    if (biblioteca == NULL || emprestimos == NULL) {
        printf("Erro: Falha ao alocar memória.\n");
        return 1;
    }

    int totalLivros = 0;
    int totalEmprestimos = 0;
    int opcao;

    do {
        exibirMenu();
        scanf("%d", &opcao);
        limparBufferEntrada();
        
        switch (opcao) {
            case 1:
                cadastrarLivro(biblioteca, &totalLivros);
                break;
            case 2:
                listarLivros(biblioteca, totalLivros);
                break;
            case 3:
                realizarEmprestimo(biblioteca, emprestimos, &totalEmprestimos, totalLivros);
                break;
            case 4:
                listarEmprestimos(biblioteca, emprestimos, totalEmprestimos);
                break;
            case 0:
                printf("\nSaindo do programa...\n");
                break;
            default:
                printf("Opção inválida. Tente novamente.\n");
                getchar(); // Pausa a tela para o usuário ver a mensagem.
                break;
        }
    } while (opcao != 0);

    // Chamar a função para liberar a memória alocada antes de encerrar o programa.
    liberarMemoria(biblioteca, emprestimos);

    return 0;
}

// --- Implementação das Funções ---

/**
 * @brief Limpa o buffer de entrada do teclado.
 */
void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * @brief Exibe o menu principal da biblioteca.
 */
void exibirMenu() {
    printf("======================================\n");
    printf("        Biblioteca - Menu Principal\n");
    printf("======================================\n");
    printf("1 - Cadastrar novo livro\n");
    printf("2 - Listar todos os livros\n");
    printf("3 - Realizar empréstimo\n");
    printf("4 - Listar empréstimos\n");
    printf("0 - Sair\n");
    printf("======================================\n");
    printf("Escolha uma opção: ");
}

/**
 * @brief Função para cadastrar um novo livro na biblioteca.
 * @param biblioteca O array de livros.
 * @param totalLivros Ponteiro para o contador de livros cadastrados.
 */
void cadastrarLivro(struct Livro *biblioteca, int *totalLivros) {
    printf("\n--- Cadastro de Novo Livro ---\n");

    if (*totalLivros < MAX_LIVROS) {
        int indice = *totalLivros;
        printf("Digite o nome do livro: ");
        fgets(biblioteca[indice].nome, TAM_STRING, stdin);
        printf("Digite o autor: ");
        fgets(biblioteca[indice].autor, TAM_STRING, stdin);
        printf("Digite a editora: ");
        fgets(biblioteca[indice].editora, TAM_STRING, stdin);

        // Remove o '\n' lido pelo fgets
        biblioteca[indice].nome[strcspn(biblioteca[indice].nome, "\n")] = '\0';
        biblioteca[indice].autor[strcspn(biblioteca[indice].autor, "\n")] = '\0';
        biblioteca[indice].editora[strcspn(biblioteca[indice].editora, "\n")] = '\0';

        printf("Digite a edição: ");
        scanf("%d", &biblioteca[indice].edicao);
        limparBufferEntrada();
        
        biblioteca[indice].disponivel = 1;

        (*totalLivros)++;
        printf("\nLivro cadastrado com sucesso!\n\n");
    } else {
        printf("Biblioteca Cheia.\n");
    }
    printf("\nPressione Enter para continuar...");
    getchar();
}

/**
 * @brief Lista todos os livros cadastrados na biblioteca.
 * @param biblioteca O array de livros.
 * @param totalLivros O número total de livros cadastrados.
 */
void listarLivros(const struct Livro *biblioteca, int totalLivros) {
    printf("\n--- Lista de Livros ---\n");
    if (totalLivros == 0) {
        printf("Nenhum livro cadastrado.\n");
    } else {
        for (int i = 0; i < totalLivros; i++) {
            printf("-------------------------\n");
            printf("LIVRO %d\n", i + 1);
            printf("Nome: %s\n", biblioteca[i].nome);
            printf("Autor: %s\n", biblioteca[i].autor);
            printf("Editora: %s\n", biblioteca[i].editora);
            printf("Edição: %d\n", biblioteca[i].edicao);
            printf("Status: %s\n", biblioteca[i].disponivel ? "Disponível" : "Emprestado");
        }
        printf("---------------------------------------------\n");
    }
    printf("\nPressione Enter para continuar...");
    getchar();
}

/**
 * @brief Realiza um empréstimo de livro.
 * @param biblioteca Array de livros.
 * @param emprestimos Array de empréstimos.
 * @param totalEmprestimos Ponteiro para o contador de empréstimos.
 * @param totalLivros Total de livros cadastrados.
 */
void realizarEmprestimo(struct Livro *biblioteca, struct emprestimo *emprestimos, int *totalEmprestimos, int totalLivros) {
    printf("\n--- Realizar Empréstimo ---\n\n");

    if (*totalEmprestimos >= MAX_EMPRESTIMOS) {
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

            int indice = numLivro - 1;

            if (indice >= 0 && indice < totalLivros && biblioteca[indice].disponivel) {
                printf("Digite o nome do usuário que está pegando o livro: ");
                fgets(emprestimos[*totalEmprestimos].nomeUsuario, TAM_STRING, stdin);
                emprestimos[*totalEmprestimos].nomeUsuario[strcspn(emprestimos[*totalEmprestimos].nomeUsuario, "\n")] = '\0';

                emprestimos[*totalEmprestimos].indiceLivro = indice;
                biblioteca[indice].disponivel = 0;

                (*totalEmprestimos)++;
                printf("\nEmpréstimo realizado com sucesso!\n");
            } else {
                printf("\nNúmero de livro inválido ou livro indisponível.\n");
            }
        }
    }
    printf("\nPressione Enter para continuar...");
    getchar();
}

/**
 * @brief Lista todos os empréstimos realizados.
 * @param biblioteca Array de livros.
 * @param emprestimos Array de empréstimos.
 * @param totalEmprestimos Total de empréstimos realizados.
 */
void listarEmprestimos(const struct Livro *biblioteca, const struct emprestimo *emprestimos, int totalEmprestimos) {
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
}

/**
 * @brief Libera a memória alocada para os arrays de livros e empréstimos.
 */
void liberarMemoria(struct Livro *biblioteca, struct emprestimo *emprestimos) {
    free(biblioteca);
    free(emprestimos);
    printf("Memória liberada com sucesso.\n");
}