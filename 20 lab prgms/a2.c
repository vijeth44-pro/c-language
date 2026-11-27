#include <stdio.h>
#include <string.h>

#define MAX 100
#define URL_LEN 100

char history[MAX][URL_LEN];
int top = -1;

void visit(char *url) {
    if (top == MAX - 1) {
        printf("History full!\n");
        return;
    }
    strcpy(history[++top], url);
    printf("Visited: %s\n", url);
}

void goBack() {
    if (top <= 0) {
        printf("No previous webpage to go back to!\n");
        return;
    }
    top--;
    printf("Went back to: %s\n", history[top]);
}

void displayCurrent() {
    if (top == -1) {
        printf("No webpage open.\n");
        return;
    }
    printf("Current webpage: %s\n", history[top]);
}

int main() {
    int choice;
    char url[URL_LEN];
    while (1) {
        printf("\n1. Visit Webpage\n2. Go Back\n3. Display Current\n4. Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter URL: ");
                scanf("%s", url);
                visit(url);
                break;
            case 2:
                goBack();
                break;
            case 3:
                displayCurrent();
                break;
            case 4:
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}