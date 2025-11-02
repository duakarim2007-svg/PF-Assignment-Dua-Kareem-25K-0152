#include <stdio.h>
#define MAX 5   

void push(int stack[], int *top);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[MAX];
    int top = -1;
    int choice;

    do {
        printf("\n===== STACK MENU =====\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEK\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                push(stack, &top);
                break;
            case 2:
                pop(stack, &top);
                break;
            case 3:
                peek(stack, top);
                break;
            case 4:
                display(stack, top);
                break;
            case 5:
                printf("\nExiting program...\n");
                break;
            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while(choice != 5);

    return 0;
}


void push(int stack[], int *top) {
    int val;
    if (*top == MAX - 1) {
        printf("\nStack Overflow! Cannot push.\n");
    } else {
        printf("Enter value to push: ");
        scanf("%d", &val);
        (*top)++;
        stack[*top] = val;
        printf("Value %d pushed successfully.\n", val);
    }
}

void pop(int stack[], int *top) {
    int popped;
    if (*top == -1) {
        printf("\nStack Underflow! Nothing to pop.\n");
    } else {
        popped = stack[*top];
        (*top)--;
        printf("Value %d popped successfully.\n", popped);
    }
}

void peek(int stack[], int top) {
    if (top == -1) {
        printf("\nStack is empty.\n");
    } else {
        printf("\nTop element: %d\n", stack[top]);
    }
}

void display(int stack[], int top) {
    int i;
    if (top == -1) {
        printf("\nStack is empty.\n");
    } else {
        printf("\nStack elements:\n");
        for (i = top; i >= 0; i--) {
            printf("%d\n", stack[i]);
        }
    }
}

