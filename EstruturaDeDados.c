//=======================================================
/* PRÁTICA; SISTEMA DE BIBLIOTECA - PARTE 2
 *
 *OBJETIVO DESTA PARTE:
 *Adicionando a funcionalidade de emprestimo e introduzindo alocação de memória dinâmica
 *Alocação de memória dinâmica com funções malloc(), calloc().
 *Os arrays de livros e emprestimos são alocados com calloc() e malloc().
 *Nova Struct Emprestimo.
 *Foco em structs, entrada/saída de dados e organização básica.
 *Liberação de memória com a função free(), após a execução do programa.
 *
 */
//========================================================
// PRÉ-PROCESSADORES
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Para strcspn();

//---Declaração de Constantes Globais---;
// O NOME DAS CONSTANTES SÃO MAIÚCULAS
#define MAX_LIVROS 50
#define TAM_STRING 100
#define MAX_EMPRESTIMO 100
//-------------------------------------;

//-----------Espaço para declaração de Structs---------------------------
// DEFINIÇÃO DA ESTRUTURA (STRUCT)
// struct Livro tem um campo 'disponivel' para controlar o status.
struct livro
{
    char nome[TAM_STRING];
    char autor[TAM_STRING];
    char editora[TAM_STRING];
    int edicao;
    int disponivel; // 1 para SIM, e 0 para NÃO
};

// Nova struct para armazenar informações de emprestimo.
struct emprestimo
{
    int indiceLivro;              // Para saber qual livro do array 'Biblioteca', foi emprestado;
    char nomeUsuario[TAM_STRING]; // Nome do Usuário que pegou o Livro
};
//----------------------------------------;

// Função para limpar mo Buffer de entrada ----
void limparBufferEntrada()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}
//----------------------------------------;

// Início do programa, função pricipal (main)
int main(void)
{
    // 1. ALOCAÇÃO DINÂMICA DE MEMÓRIA
    // Agora, em vez de usamos Arrays estáticos, usamos ponteiros
    //  Declaração e inicialização;
    struct livro *biblioteca;
    struct emprestimo *emprestimos;

    // Usamos calloc para array de livros. calloc(num_elementos, tam_de_cada_elemento)
    // Vantagem: ja inicializa toda a memória com zero. isso significa que 'disponivel' já começa com zero.
    biblioteca = (struct livro *)calloc(MAX_LIVROS, sizeof(struct livro));

    // Usamos malloc para o array de empréstimos. malloc(tamanho_total_em_bytes);
    emprestimos = (struct emprestimos *)malloc(MAX_EMPRESTIMO * sizeof(struct emprestimo));

    // VERIFICAÇÃO: É crucial verificar se alocação dinâmica deu certo.
    if (biblioteca == NULL || emprestimos == NULL)
    {
        printf("Erro: Falha ao alocar memória.\n");
        return 1; // Para indicar um erro.
    };

    // Inicialização das variaveis;
    int totalLivros = 0;
    int totalEmprestimos = 0;
    int opcao;

    /// Laço principal do menu -----
    do
    {
        // exibir o menu de opções;
        printf("========================================\n");
        printf("      BIBLIOTECA - PARTE 2\n");
        printf("========================================\n");
        printf("1 - Cadastrar novo livro\n");
        printf("2 - Listar todos os livros\n");
        printf("3 - Realizar emprestimo\n");
        printf("4 - Listar emprestimos\n");
        printf("0 - sair\n");
        printf("----------------------------------------\n");
        printf("Escolha uma opcao: ");

        scanf("%d", &opcao);
        limparBufferEntrada(); // Limpar o '\n' deixado pelo scanf;

        // procesamento da opção
        switch (opcao)
        {
        case 1: // Cadastro de Livro;
            printf("-----Cadastro de novo Livro-----\n\n");

            if (totalLivros < MAX_LIVROS)
            {

                printf("Digite o nome do livro: ");
                fgets(biblioteca[totalLivros].nome, TAM_STRING, stdin);

                printf("Digite o autor: ");
                fgets(biblioteca[totalLivros].nome, TAM_STRING, stdin);

                printf("Digite a editora: ");
                fgets(biblioteca[totalLivros].nome, TAM_STRING, stdin);

                biblioteca[totalLivros].nome[strcspn(biblioteca[totalLivros].nome, "\n")] = '\0';
                biblioteca[totalLivros].autor[strcspn(biblioteca[totalLivros].autor, "\n")] = '\0';
                biblioteca[totalLivros].editora[strcspn(biblioteca[totalLivros].editora, "\n")] = '\0';

                printf("Digite a edicao: ");
                scanf("%d", &biblioteca[totalLivros].edicao);
                limparBufferEntrada();

                totalLivros++; // Para ir adicionando ao contador;

                printf("\nLivro cadastrado com sucesso!\n");
            }
            else
            {
                printf("Biblioteca cheia!. Não é possível cadastrar mais livros.\n");
            }
            printf("Pressione enter para continuar...");
            getchar(); // Pausa parao usuário ler a mensagem antes de voltar parao menu;
            break;

        case 2: // LISTAGEM DE LIVROS;
            printf("---Lista de Livros cadastrados--- \n\n");

            if (totalLivros == 0)
            {
                printf("Nenhum livro cadastrado ainda.\n");
            }
            else
            {
                for (int i = 0; i < totalLivros; i++)

                {
                    printf("-----------------------------------");
                    printf("LIVRO %d\n", i + 1);
                    printf("Nome: %s\n", biblioteca[i].nome);
                    printf("Autor: %s\n", biblioteca[i].autor);
                    printf("Editora: %s\n", biblioteca[i].editora);
                    printf("Edicao: %d\n", biblioteca[i].edicao);
                    printf("Status: ");
                    printf("-----------------------------------");
                }
                printf("-----------------------------------");
            }

            // Pause é crucial para que o usuário veja a lista antes
            // antes do próximo loop limpar a tela;
            printf("\nPressione enter para continuar...\n");
            getchar();
            break;
        case 3: // Realizar emprestimo
            printf("------ Realizar emprestimo -----\n\n");
            if (totalEmprestimos >= MAX_EMPRESTIMO)
            {
                printf("Limite total de emprestimos atingido!");
            }
            else
            {
                printf("Livros disponiveis:\n");
                int disponiveis = 0;
                for (int i = 0; i < totalLivros; i++)
                {
                    if (biblioteca[i].disponivel)
                    {
                        printf("%d - %s\n", i + 1, biblioteca[i].nome);
                        disponiveis++;
                    }
                }
                if (disponiveis == 0)
                {
                    printf("Nenhum livro disponivel para emprestimo\n");
                }
                else
                {
                    printf("Digiteo número do livro que deseja emprestar: \n");
                    int numLivro;
                    scanf("%d", &numLivro);
                    limparBufferEntrada();

                    int indice = numLivro - 1; // Converte para o indice do array ( 0 a N-1).

                    // Validação da escolha do usuário.
                    if (indice >= 0 && indice < totalLivros && biblioteca[indice].disponivel)
                    {
                        printf("Digite o nome do usuario que esta pegando o livro: ");
                        fgets(emprestimos[totalEmprestimos].nomeUsuario, TAM_STRING, stdin);

                        emprestimos[totalEmprestimos].nomeUsuario[strcspn(emprestimos[totalEmprestimos].nomeUsuario, "\n")] = '\0';

                        // Registrar o emprestimo;
                        emprestimos[totalEmprestimos].indiceLivro = indice;

                        // Atualiza o Status do Livro para indisponivel;
                        biblioteca[indice].disponivel = 0;

                        totalEmprestimos++;
                        printf("Emprestimo realizado com sucesso!\n");
                    }
                    else
                    {
                        printf("Número do livro invalido. Ou Livro indisponivel\n");
                    }
                }
            }

            break;
        case 4: // LISTAR EMPRESTIMOS
            printf("----Listar Emprestimos----");
            if (totalEmprestimos == 0)
            {
                printf("Nenhum emprestimo realizado.\n");
            }
            else
            {
                for (int i = 0; i < totalEmprestimos; i++)
                // Usar o indice armazenadono emprestimo para buscar o livro
                {
                    int indiceLivro = emprestimos[i].indiceLivro;
                    printf("-------------------------\n");
                    printf("EMPRESTIMO %d\n", i = 1);
                    printf("Livro: %s", biblioteca[i].nome);
                    printf("Usuario: %s", emprestimos[i].nomeUsuario);
                }
                printf("--------------------------------\n");
            }
            printf("Pressione Enter para continuar....");
            getchar();

            break;

        case 0: // SAIR
            printf("\nSaindo do sistema....\n");
            break;

        default: // OPCAO INVÁLIDA
            printf("Opcao invalida! Tente novamente.\n");
            printf("Pressione enter para continuar...\n");
            getchar();
            break;
        }

    } while (opcao != 0);

    // 2. LIBERAÇÃO DE MEMÓRIA
    // Antes de terminar o programa é ESSENCIAL liberar a memória que foi alocada dinamicamente.
    // Isso evita "memory leaks" (Vazamento de memória)
    free(biblioteca);
    free(emprestimos);

    printf("Memória liberada com sucesso!\n");

    return 0; // Fim do programa;
}