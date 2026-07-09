#include <stdio.h>
#include <stdlib.h>

typedef struct sElement {
    int value;
    struct sElement* next;
} sElement;

typedef struct Stack {
    sElement* top;
} Stack;

Stack create() {
    Stack s = {.top = NULL};
    return s;
}

int empty(const Stack s) {
   return (s.top == NULL);
}

void push(Stack *s, int value) {
    sElement *e = malloc(sizeof(*e));
    if (!e) exit(1);
    e->value = value;
    if (s->top == NULL) {
        s->top = e;
        return;
    }
    e->next = s->top;
    s->top = e;
}

void pop(Stack *s) {
    if (!s->top) return;
    sElement top = *s->top;
    s->top = top.next;
}

int top(const Stack s) {
    return s.top ? s.top->value : 0;
}

int main() {
    Stack s = create();

    for (int i = 0; i < 20; i += 2) {
        push(&s, i);
    }

    while (!(empty(s))) {
        printf("%d\n", top(s));
        pop(&s);
    }

    return 0;
}
