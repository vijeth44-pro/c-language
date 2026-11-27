#include <stdio.h>
#include <stdlib.h>

struct Emp {
    int id;
    struct Emp *left, *right;
};

struct Emp* newEmp(int id) {
    struct Emp* e = (struct Emp*)malloc(sizeof(struct Emp));
    e->id = id;
    e->left = e->right = NULL;
    return e;
}

void preorder(struct Emp* root) {
    if (!root) return;
    printf("%d ", root->id);
    preorder(root->left);
    preorder(root->right);
}

void inorder(struct Emp* root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->id);
    inorder(root->right);
}

void postorder(struct Emp* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->id);
}

void levelOrder(struct Emp* root) {
    if (!root) return;
    struct Emp* queue[100];
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        struct Emp* curr = queue[front++];
        printf("%d ", curr->id);
        if (curr->left) queue[rear++] = curr->left;
        if (curr->right) queue[rear++] = curr->right;
    }
}

int treeHeight(struct Emp* root) {
    if (!root) return -1;
    int l = treeHeight(root->left);
    int r = treeHeight(root->right);
    return (l > r ? l : r) + 1;
}

int totalEmployees(struct Emp* root) {
    if (!root) return 0;
    return 1 + totalEmployees(root->left) + totalEmployees(root->right);
}

int main() {
    struct Emp* ceo = newEmp(1);
    ceo->left = newEmp(2);
    ceo->right = newEmp(3);
    ceo->left->left = newEmp(4);
    ceo->left->right = newEmp(5);

    printf("Preorder: "); preorder(ceo); printf("\n");
    printf("Inorder: "); inorder(ceo); printf("\n");
    printf("Postorder: "); postorder(ceo); printf("\n");
    printf("Level-order: "); levelOrder(ceo); printf("\n");
    printf("Height: %d\n", treeHeight(ceo));
    printf("Total Employees: %d\n", totalEmployees(ceo));
    return 0;
}   