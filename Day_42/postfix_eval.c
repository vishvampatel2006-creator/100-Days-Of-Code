#include <stdio.h>
#include <ctype.h>
#include <math.h>

#define MAX 100

int stack[MAX];
int top = -1;

void push(int val) {
    if (top < MAX - 1) {
        stack[++top] = val;
    }
}

int pop(void) {
    if (top >= 0) {
        return stack[top--];
    }
    return 0;
}

int eval_postfix(const char *expr) {
    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];

        if (isspace((unsigned char)ch)) {
            continue;
        }
        if (isdigit((unsigned char)ch)) {
            push(ch - '0');
        } else {
            int b = pop();
            int a = pop();
            switch (ch) {
                case '+': push(a + b); break;
                case '-': push(a - b); break;
                case '*': push(a * b); break;
                case '/': push(b != 0 ? a / b : 0); break;
                case '^': push((int)pow((double)a, (double)b)); break;
                default: break;
            }
        }
    }
    return pop();
}

int main(void) {
    const char *expr = "231*+9-";
    printf("Postfix: %s\n", expr);
    printf("Result: %d\n", eval_postfix(expr));
    return 0;
}