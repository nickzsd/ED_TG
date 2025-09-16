#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl_tree.h"

int getHeight(AVLNode *node) {
    if (node == NULL) return 0;
    return node->height;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

AVLNode* createNode(int id, int size, const char *extension) {
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    node->id = id;
    node->size = size;
    strncpy(node->extension, extension, EXT_SIZE);
    node->height = 1;
    node->left = node->right = NULL;
    return node;
}

int getBalance(AVLNode *node) {
    if (node == NULL) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

AVLNode* rotateRight(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    return x;
}

AVLNode* rotateLeft(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}

AVLNode* insertNode(AVLNode* node, int id, int size, const char *extension) {
    if (node == NULL)
        return createNode(id, size, extension);
    if (id < node->id)
        node->left = insertNode(node->left, id, size, extension);
    else if (id > node->id)
        node->right = insertNode(node->right, id, size, extension);
    else
        return node; // IDs duplicados nao permitidos
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);
    // Rotacao esquerda
    if (balance < -1 && id > node->right->id)
        return rotateLeft(node);
    // Rotacao direita
    if (balance > 1 && id < node->left->id)
        return rotateRight(node);
    // Rotacao dupla esquerda-direita
    if (balance > 1 && id > node->left->id) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // Rotacao dupla direita-esquerda
    if (balance < -1 && id < node->right->id) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

AVLNode* searchNode(AVLNode* node, int id) {
    if (node == NULL || node->id == id)
        return node;
    if (id < node->id)
        return searchNode(node->left, id);
    else
        return searchNode(node->right, id);
}

AVLNode* minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

AVLNode* removeNode(AVLNode* root, int id) {
    if (root == NULL)
        return root;
    if (id < root->id)
        root->left = removeNode(root->left, id);
    else if (id > root->id)
        root->right = removeNode(root->right, id);
    else {
        if ((root->left == NULL) || (root->right == NULL)) {
            AVLNode *temp = root->left ? root->left : root->right;
            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else
                *root = *temp;
            free(temp);
        } else {
            AVLNode* temp = minValueNode(root->right);
            root->id = temp->id;
            root->size = temp->size;
            strncpy(root->extension, temp->extension, EXT_SIZE);
            root->right = removeNode(root->right, temp->id);
        }
    }
    if (root == NULL)
        return root;
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));
    int balance = getBalance(root);
    // Rotacao direita
    if (balance > 1 && getBalance(root->left) >= 0)
        return rotateRight(root);
    // Rotacao dupla esquerda-direita
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }
    // Rotacao esquerda
    if (balance < -1 && getBalance(root->right) <= 0)
        return rotateLeft(root);
    // Rotacao dupla direita-esquerda
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }
    return root;
}

void inOrderTraversal(AVLNode *root) {
    if (root != NULL) {
        inOrderTraversal(root->left);
        printf("ID: %d, Tamanho: %d, Extensao: %s\n", root->id, root->size, root->extension);
        inOrderTraversal(root->right);
    }
}

void freeTree(AVLNode *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

#define COLOR_RESET   "\x1b[0m"
#define COLOR_NODE    "\x1b[32m"
#define COLOR_LEFT    "\x1b[34m"
#define COLOR_RIGHT   "\x1b[31m"

// Visualizacao vertical da arvore AVL

// Função auxiliar para imprimir espaços
void printSpaces(int n) {
    for (int i = 0; i < n; i++) printf(" ");
}

// Função para calcular a altura da árvore
int getTreeHeight(AVLNode *root) {
    if (root == NULL) return 0;
    int lh = getTreeHeight(root->left);
    int rh = getTreeHeight(root->right);
    return 1 + (lh > rh ? lh : rh);
}

// Nova visualização vertical simples
void printTreeSimple(AVLNode *root, int depth, char child) {
    if (root == NULL) return;
    for (int i = 0; i < depth; i++) printf("    ");
    if (child == 'L') printf("\x1b[34m[L] ");
    if (child == 'R') printf("\x1b[31m[R] ");
    printf("\x1b[32m[%d]\x1b[0m\n", root->id);
    printTreeSimple(root->left, depth + 1, 'L');
    printTreeSimple(root->right, depth + 1, 'R');
}

void printTree(AVLNode *root, int space) {
    if (root == NULL) {
        printf("(arvore vazia)\n");
        return;
    }
    printTreeSimple(root, 0, ' ');
}
