#include <stdio.h>
#include <string.h>

#define MAX 100

int stack[MAX];
int top = -1;

// Push operation
void push(int x) {
    if(top == MAX - 1) {
        printf("Stack Overflow\n");
        return;
    }
    stack[++top] = x;
}

// Pop operation
void pop() {
    if(top == -1) {
        printf("Stack Underflow\n");
        return;
    }
    printf("Popped element: %d\n", stack[top--]);
}

// Display stack
void display() {
    if(top == -1) {
        printf("Stack is empty\n");
        return;
    }

    printf("Stack elements:\n");
    for(int i = top; i >= 0; i--) {
        printf("%d\n", stack[i]);
    }
}

// Palindrome check using stack
void palindrome() {
    char str[50];
    int i, flag = 1;

    printf("Enter string: ");
    scanf("%s", str);

    int len = strlen(str);

    // Push characters
    for(i = 0; i < len; i++) {
        stack[++top] = str[i];
    }

    // Check palindrome
    for(i = 0; i < len; i++) {
        if(str[i] != stack[top--]) {
            flag = 0;
            break;
        }
    }

    if(flag)
        printf("Palindrome\n");
    else
        printf("Not Palindrome\n");
}

// Main
int main() {
    int choice, val;

    while(1) {
        printf("\n--- STACK MENU ---\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Palindrome\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                push(val);
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                palindrome();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
}