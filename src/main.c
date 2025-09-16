#include <stdio.h>
#include <stdlib.h>
#include "../lib/avl_tree.h"
#include "../lib/utils.h"

void menu() {
    printInfo("\n=== Sistema de Gerenciamento de Arquivos (AVL) ===\n");
    printInfo("--- Operacoes principais ---");
    printf("1. Inserir novo arquivo\n");
    printf("2. Buscar arquivo por identificador\n");
    printf("3. Remover arquivo\n");
    printf("4. Listar todos os arquivos (ordenado)\n");
    printf("5. Visualizar estrutura da arvore\n\n");
    printInfo("--- Testes rapidos ---");
    printf("6. Popular arvore para teste \n");
    printf("7. Limpar arvore \n\n");
    printInfo("--- Sistema ---");
    printf("0. Sair\n\n");
    printf("Digite o numero da opcao desejada: ");
}

int main() {
    AVLNode *root = NULL;
    int option, id, size;
    char extension[EXT_SIZE];
    while (1) {
        menu();
        scanf("%d", &option);
        switch (option) {
            case 1:
                printf("\nDigite o identificador unico do arquivo: ");
                scanf("%d", &id);
                if (searchNode(root, id)) {
                    printError("Erro: Ja existe um arquivo com esse identificador! O arquivo NAO foi inserido.");
                    break;
                }
                printf("Digite o tamanho do arquivo (em bytes): ");
                scanf("%d", &size);
                printf("Digite a extensao do arquivo (ex: txt): ");
                scanf("%s", extension);
                root = insertNode(root, id, size, extension);
                printSuccess("Arquivo inserido com sucesso!\n");
                break;
            case 2:
                printf("\nDigite o identificador do arquivo para buscar: ");
                scanf("%d", &id);
                AVLNode *search = searchNode(root, id);
                if (search)
                    printSuccess("Arquivo encontrado!");
                else {
                    printError("Arquivo nao encontrado.");
                    break;
                }
                printf("ID: %d | Tamanho: %d bytes | Extensao: %s\n", search->id, search->size, search->extension);
                break;
            case 3:
                printf("\nDigite o identificador do arquivo para remover: ");
                scanf("%d", &id);
                if (!searchNode(root, id)) {
                    printError("Arquivo nao encontrado para remocao.");
                    break;
                }
                root = removeNode(root, id);
                printSuccess("Arquivo removido com sucesso! \n");
                break;
            case 4:
                printInfo("\nArquivos cadastrados (em ordem):");
                inOrderTraversal(root);
                break;
            case 5:
                printInfo("\n==== Estrutura Visual da Arvore AVL ====");
                printf("Legenda: ");
                printf("\x1b[32mID\x1b[0m ");
                printf("\x1b[34m[L]\x1b[0m ");
                printf("\x1b[31m[R]\x1b[0m\n");
                printf("(ID = identificador, [L] = filho esquerdo, [R] = filho direito)\n\n");
                printTree(root, 0);
                printf("\n\n");
                break;
            case 6:
                printInfo("\n/=== Teste: populando arvore ===\\");
                root = insertNode(root, 10, 100, "txt");
                root = insertNode(root, 20, 200, "pdf");
                root = insertNode(root, 5, 50, "doc");
                root = insertNode(root, 15, 150, "jpg");
                root = insertNode(root, 25, 250, "png");
                printSuccess("/=== Arvore populada para teste ===\\ \n");
                break;
            case 7:
                printInfo("\n/=== Teste: limpando arvore ===\\");
                freeTree(root);
                root = NULL;
                printSuccess("/=== Arvore limpa ===\\ \n");
                break;
            case 0:
                printInfo("\nSaindo do sistema. Obrigado!");
                freeTree(root);
                return 0;
            default:
                printError("\nOpcao invalida! Tente novamente.");
        }
    }
    return 0;
}
