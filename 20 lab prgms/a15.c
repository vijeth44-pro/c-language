#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[50];
    struct Patient *left, *right;
};

struct Patient* newPatient(int id, char *name) {
    struct Patient* node = (struct Patient*)malloc(sizeof(struct Patient));
    node->id = id;
    strcpy(node->name, name);
    node->left = node->right = NULL;
    return node;
}

struct Patient* insert(struct Patient* root, int id, char *name) {
    if (!root) return newPatient(id, name);
    if (id < root->id) root->left = insert(root->left, id, name);
    else if (id > root->id) root->right = insert(root->right, id, name);
    return root;
}

struct Patient* findMin(struct Patient* root) {
    while (root && root->left) root = root->left;
    return root;
}

struct Patient* findMax(struct Patient* root) {
    while (root && root->right) root = root->right;
    return root;
}

struct Patient* deletePatient(struct Patient* root, int id) {
    if (!root) return root;
    if (id < root->id) root->left = deletePatient(root->left, id);
    else if (id > root->id) root->right = deletePatient(root->right, id);
    else {
        if (!root->left) {
            struct Patient* temp = root->right;
            free(root);
            return temp;
        } else if (!root->right) {
            struct Patient* temp = root->left;
            free(root);
            return temp;
        }
        struct Patient* temp = findMin(root->right);
        root->id = temp->id;
        strcpy(root->name, temp->name);
        root->right = deletePatient(root->right, temp->id);
    }
    return root;
}

struct Patient* search(struct Patient* root, int id) {
    if (!root || root->id == id) return root;
    return (id < root->id) ? search(root->left, id) : search(root->right, id);
}

void inorder(struct Patient* root) {
    if (!root) return;
    inorder(root->left);
    printf("[ID: %d, Name: %s] ", root->id, root->name);
    inorder(root->right);
}

int height(struct Patient* root) {
    if (!root) return -1; // Height in edges (use 0 for nodes)
    int lh = height(root->left);
    int rh = height(root->right);
    return (lh > rh ? lh : rh) + 1;
}

int main() {
    struct Patient* root = NULL;
    root = insert(root, 102, "Alice");
    root = insert(root, 101, "Bob");
    root = insert(root, 105, "Charlie");

    printf("Inorder: "); inorder(root); printf("\n");
    printf("Min ID: %d, Max ID: %d\n", findMin(root)->id, findMax(root)->id);
    printf("Tree Height: %d\n", height(root));

    struct Patient* p = search(root, 105);
    if (p) printf("Found patient: %s\n", p->name);

    root = deletePatient(root, 102);
    printf("After deleting 102: "); inorder(root); printf("\n");
    return 0;
}