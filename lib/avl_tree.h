#ifndef AVL_TREE_H
#define AVL_TREE_H

#define EXT_SIZE 10

typedef struct AVLNode {
    int id;
    int size;
    char extension[EXT_SIZE];
    int height;
    struct AVLNode *left;
    struct AVLNode *right;
} AVLNode;

int getHeight(AVLNode *node);
int max(int a, int b);
AVLNode* createNode(int id, int size, const char *extension);
int getBalance(AVLNode *node);
AVLNode* rotateRight(AVLNode *y);
AVLNode* rotateLeft(AVLNode *x);
AVLNode* insertNode(AVLNode* node, int id, int size, const char *extension);
AVLNode* searchNode(AVLNode* node, int id);
AVLNode* minValueNode(AVLNode* node);
AVLNode* removeNode(AVLNode* root, int id);
void inOrderTraversal(AVLNode *root);
void freeTree(AVLNode *root);
void printTree(AVLNode *root, int space);

#endif // AVL_TREE_H
