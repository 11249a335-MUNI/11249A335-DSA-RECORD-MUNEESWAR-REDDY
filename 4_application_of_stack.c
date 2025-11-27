#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

struct Stack {
    char items[SIZE];
    int top;
};

void init(struct Stack* s) {
    s->top = -1;
}

int isFull(struct Stack* s) {
    return s->top == SIZE - 1;
}

int isEmpty(struct Stack* s) {
    return s->top == -1;
}

void push(struct Stack* s, char value) {
    if(!isFull(s)) s->items[++s->top] = value;
}

char pop(struct Stack* s) {
    if(isEmpty(s)) return '\0';
    return s->items[s->top--];
}

int isMatchingPair(char a, char b) {
    return (a == '(' && b == ')') || (a == '{' && b == '}') || (a == '[' && b == ']');
}

int isBalanced(char* expr) {
    struct Stack s;
    init(&s);
    for(int i = 0; i < strlen(expr); i++) {
        if(expr[i] == '(' || expr[i] == '{' || expr[i] == '[') push(&s, expr[i]);
        else if(expr[i] == ')' || expr[i] == '}' || expr[i] == ']') {
            if(isEmpty(&s) || !isMatchingPair(pop(&s), expr[i])) return 0;
        }
    }
    return isEmpty(&s);
}

int main() {
    char expr[100];
    printf("Enter an expression: ");
    scanf("%s", expr);
    if(isBalanced(expr)) printf("Balanced\n");
    else printf("Not Balanced\n");
    return 0;
}
