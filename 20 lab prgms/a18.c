#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

struct Node {
    char data;
    struct Node *left, *right;
};

struct Node* createNode(char data) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = data;
    n->left = n->right = NULL;
    return n;
}

int isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

struct Node* buildTree(char *postfix) {
    struct Node* stack[100];
    int top = -1;

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if (isspace(c)) continue;
        struct Node* n = createNode(c);
        if (isOperator(c)) {
            n->right = stack[top--];
            n->left = stack[top--];
        }
        stack[++top] = n;
    }
    return stack[top];
}

void printInfix(struct Node* root) {
    if (!root) return;
    if (isOperator(root->data)) printf("(");
    printInfix(root->left);
    printf("%c", root->data);
    printInfix(root->right);
    if (isOperator(root->data)) printf(")");
}

void printPrefix(struct Node* root) {
    if (!root) return;
    printf("%c", root->data);
    printPrefix(root->left);
    printPrefix(root->right);
}

void printPostfix(struct Node* root) {
    if (!root) return;
    printPostfix(root->left);
    printPostfix(root->right);
    printf("%c", root->data);
}

int evaluate(struct Node* root) {
    if (!root) return 0;
    if (!isOperator(root->data)) return root->data - '0';

    int l = evaluate(root->left);
    int r = evaluate(root->right);
    switch (root->data) {
        case '+': return l + r;
        case '-': return l - r;
        case '*': return l * r;
        case '/': return l / r;
        case '^': return (int)pow(l, r);
    }
    return 0;
}

int main() {
    char postfix[] = "23*54*+9-";
    struct Node* root = buildTree(postfix);

    printf("Infix: "); printInfix(root); printf("\n");
    printf("Prefix: "); printPrefix(root); printf("\n");
    printf("Postfix: "); printPostfix(root); printf("\n");
    printf("Evaluated Result: %d\n", evaluate(root));
    return 0;
}