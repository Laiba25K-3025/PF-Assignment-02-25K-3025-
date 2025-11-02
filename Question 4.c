#include <stdio.h>

void push(int stack[], int *top, int maxSize);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int maxSize = 5;
    int stack[5];
    int top = -1;
    int choice;
    int run = 1;

    while(run) {
        printf("\nStack Menu\n");
        printf("1 Push\n");
        printf("2 Pop\n");
        printf("3 Peek\n");
        printf("4 Display\n");
        printf("5 Exit\n");
        printf("Enter choice ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                push(stack, &top, maxSize);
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
                run = 0;
                printf("Program ended\n");
                break;

            default:
                printf("Invalid input\n");
        }
    }

    return 0;
}

void push(int stack[], int *top, int maxSize) {
    int value;
    if(*top == maxSize - 1) {
        printf("Stack overflow\n");
    } else {
        printf("Enter value to push ");
        scanf("%d", &value);
        (*top)++;
        stack[*top] = value;
        printf("Value pushed\n");
    }
}

void pop(int stack[], int *top) {
    if(*top == -1) {
        printf("Stack underflow\n");
    } else {
        printf("Popped value %d\n", stack[*top]);
        (*top)--;
    }
}

void peek(int stack[], int top) {
    if(top == -1) {
        printf("Stack is empty\n");
    } else {
        printf("Top value %d\n", stack[top]);
    }
}

void display(int stack[], int top) {
    int i;
    if(top == -1) {
        printf("Stack is empty\n");
    } else {
        printf("Stack elements\n");
        for(i = top; i >= 0; i--) {
            printf("%d\n", stack[i]);
        }
    }
}
