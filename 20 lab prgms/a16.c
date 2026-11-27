#include <stdio.h>
#include <stdlib.h>

struct Product {
    int id;
    struct Product *left, *right;
};

struct Product* createProduct(int id) {
    struct Product* p = (struct Product*)malloc(sizeof(struct Product));
    p->id = id;
    p->left = p->right = NULL;
    return p;
}

struct Product* addProduct(struct Product* root, int id) {
    if (!root) return createProduct(id);
    if (id < root->id) root->left = addProduct(root->left, id);
    else if (id > root->id) root->right = addProduct(root->right, id);
    return root;
}

struct Product* lowestID(struct Product* root) {
    while (root && root->left) root = root->left;
    return root;
}

struct Product* highestID(struct Product* root) {
    while (root && root->right) root = root->right;
    return root;
}

struct Product* deleteProduct(struct Product* root, int id) {
    if (!root) return NULL;
    if (id < root->id) root->left = deleteProduct(root->left, id);
    else if (id > root->id) root->right = deleteProduct(root->right, id);
    else {
        if (!root->left) {
            struct Product* temp = root->right;
            free(root);
            return temp;
        } else if (!root->right) {
            struct Product* temp = root->left;
            free(root);
            return temp;
        }
        struct Product* temp = lowestID(root->right);
        root->id = temp->id;
        root->right = deleteProduct(root->right, temp->id);
    }
    return root;
}

int searchProduct(struct Product* root, int id) {
    if (!root) return 0;
    if (root->id == id) return 1;
    return (id < root->id) ? searchProduct(root->left, id) : searchProduct(root->right, id);
}

void displaySorted(struct Product* root) {
    if (!root) return;
    displaySorted(root->left);
    printf("%d ", root->id);
    displaySorted(root->right);
}

int main() {
    struct Product* root = NULL;
    root = addProduct(root, 500);
    root = addProduct(root, 250);
    root = addProduct(root, 750);
    root = addProduct(root, 120);

    printf("Sorted Product IDs: "); displaySorted(root); printf("\n");
    printf("Lowest ID: %d, Highest ID: %d\n", lowestID(root)->id, highestID(root)->id);
    printf("Search 250: %s\n", searchProduct(root, 250) ? "Found" : "Not Found");

    root = deleteProduct(root, 250);
    printf("After deleting 250: "); displaySorted(root); printf("\n");
    return 0;
}