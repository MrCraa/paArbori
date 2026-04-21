#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct node {
    int data;
    struct node *stanga;
    struct node *dreapta;
};

// --- Functii Helper ---
struct node* newNode(int data) {
    struct node* node = (struct node*)malloc(sizeof(struct node));
    node->data = data;
    node->stanga = node->dreapta = NULL;
    return node;
}

// 1. Verificare Arbore Echilibrat (Balanced)
int height(struct node* node) {
    if (node == NULL) return 0;
    int h_st = height(node->stanga);
    int h_dr = height(node->dreapta);
    return 1 + (h_st > h_dr ? h_st : h_dr);
}

int isBalanced(struct node* root) {
    if (root == NULL) return 1;
    int lh = height(root->stanga);
    int rh = height(root->dreapta);
    if (abs(lh - rh) <= 1 && isBalanced(root->stanga) && isBalanced(root->dreapta))
        return 1;
    return 0;
}

// 2. Verificare Binary Search Tree (BST)
int isBST(struct node* root, struct node* min, struct node* max) {
    if (root == NULL) return 1;
    if (min != NULL && root->data <= min->data) return 0;
    if (max != NULL && root->data >= max->data) return 0;
    return isBST(root->stanga, min, root) && isBST(root->dreapta, root, max);
}

// 3. Cel mai apropiat stramos comun (LCA)
struct node* findLCA(struct node* root, int n1, int n2) {
    if (root == NULL) return NULL;
    if (root->data == n1 || root->data == n2) return root;

    struct node* left_lca = findLCA(root->stanga, n1, n2);
    struct node* right_lca = findLCA(root->dreapta, n1, n2);

    if (left_lca && right_lca) return root;
    return (left_lca != NULL) ? left_lca : right_lca;
}

// 4. Serializare/Deserializare (Arbore -> String -> Arbore)
void serialize(struct node* root, char* str) {
    if (root == NULL) {
        strcat(str, "# ");
        return;
    }
    char buf[20];
    sprintf(buf, "%d ", root->data);
    strcat(str, buf);
    serialize(root->stanga, str);
    serialize(root->dreapta, str);
}

// 5. Verificare Verisori (Cousins)
int getLevel(struct node* root, int val, int level) {
    if (root == NULL) return 0;
    if (root->data == val) return level;
    int l = getLevel(root->stanga, val, level + 1);
    if (l != 0) return l;
    return getLevel(root->dreapta, val, level + 1);
}

int isSibling(struct node* root, int a, int b) {
    if (root == NULL) return 0;
    return ((root->stanga && root->dreapta && ((root->stanga->data == a && root->dreapta->data == b) || (root->stanga->data == b && root->dreapta->data == a))) ||
            isSibling(root->stanga, a, b) || isSibling(root->dreapta, a, b));
}

int areCousins(struct node* root, int a, int b) {
    return (getLevel(root, a, 1) == getLevel(root, b, 1)) && !isSibling(root, a, b);
}

// --- Traversari ---
void printPreorder(struct node* node) {
    if (node == NULL) return;
    printf("%d ", node->data);
    printPreorder(node->stanga);
    printPreorder(node->dreapta);
}

void printInorder(struct node* node) {
    if (node == NULL) return;
    printInorder(node->stanga);
    printf("%d ", node->data);
    printInorder(node->dreapta);
}

void printPostorder(struct node* node) {
    if (node == NULL) return;
    printPostorder(node->stanga);
    printPostorder(node->dreapta);
    printf("%d ", node->data);
}

int main() {
    // Construim arborele din exemplul tau
    struct node* root = newNode(27);
    root->stanga = newNode(14);
    root->dreapta = newNode(35);
    root->stanga->stanga = newNode(10);
    root->stanga->dreapta = newNode(19);
    root->dreapta->stanga = newNode(31);
    root->dreapta->dreapta = newNode(42);

    printf("1. Echilibrat: %s\n", isBalanced(root) ? "DA" : "NU");
    printf("Traversare Preorder: "); printPreorder(root); printf("\n\n");

    printf("2. Este BST: %s\n", isBST(root, NULL, NULL) ? "DA" : "NU");
    printf("Traversare Inorder: "); printInorder(root); printf("\n\n");

    struct node* lca = findLCA(root, 10, 19);
    printf("3. LCA pentru 10 si 19: %d\n", lca->data);
    printf("Traversare Postorder: "); printPostorder(root); printf("\n\n");

    char buffer[100] = "";
    serialize(root, buffer);
    printf("4. Serializare: %s\n\n", buffer);

    printf("5. Sunt 10 si 31 verisori? %s\n", areCousins(root, 10, 31) ? "DA" : "NU");

    return 0;
}