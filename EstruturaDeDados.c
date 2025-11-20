//=======================================================
/* PRÁTICA; SISTEMA DE BIBLIOTECA - PARTE 1
 *
 *OBJETIVO DESTA PARTE:
 *Implementar o cadastro e a listagem de livros usando um array estático.
 *Foco em structs, entrada/saída de dados e organização básica.
 *
 */
//========================================================
// PRÉ-PROCESSADORES
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Para strcspn();

//---Constantes Globais---;
// O NOME DAS CONSTANTES SÃO MAIÚCULAS
#define MAX_LIVROS 50
#define TAM_STRING 100

// DEFINIÇÃO DA ESTRUTURA (STRUCT)
struct livro
{
    char nome[TAM_STRING];
    char autor[TAM_STRING];
    char editora[TAM_STRING];
    int edicao;
};

// Função para limpar mo Buffer de entrada ----
void limparBufferEntrada()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// Início do programa
int main(void)
{

    // Declaração e inicialização;
    struct livro biblioteca[MAX_LIVROS];
    int totalLivros = 0;
    int opcao;

    /// Laço principal do menu -----
    do
    {

        // exibir o menu de opções;
        printf("========================================\n");
        printf("      BIBLIOTECA - PARTE 1\n");
        printf("========================================\n");
        printf("1 - Cadastrar novo livro\n");
        printf("2 - Listar todos os livros\n");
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
                    printf("LIVRO %d\n", i + 1);
                    printf("Nome: %s\n", biblioteca[i].nome);
                    printf("Autor: %s\n", biblioteca[i].autor);
                    printf("Editora: %s\n", biblioteca[i].editora);
                    printf("Edicao: %d\n", biblioteca[i].edicao);
                }
                printf("-----------------------------------");
            }

            // Pause é crucial para que o usuário veja a lista antes
            // antes do próximo loop limpar a tela;
            printf("\nPressione enter para continuar...\n");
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

    return 0; // Fim do programa;
}