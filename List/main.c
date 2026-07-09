#include <stdio.h>
#include <stdlib.h>

typedef struct listElement {
    int value;
    struct listElement* next;
} listElement;

typedef listElement* List;

List create() {
    List newList = NULL;
    return newList;
}

void prepend(List* list, int value) {
    listElement* newElement = malloc(sizeof(*newElement));
    newElement->value = value;
    newElement->next = *list;
    *list = newElement;
}

void print(const List list) {
    if (list == NULL) {
        return;
    }

    printf("%d ", list->value);
    print(list->next);
}

listElement head(const List list) {
    if (list == NULL) {
        exit(1);
    }
    return *list;
}

listElement last(const List list) {
    if (list == NULL) {
        exit(1);
    }

    listElement e = *list;
    while(e.next != NULL) {
        e = *e.next;
    }
    return e;
}

int isEmpty(const List list) {
    return (list == NULL);
}

int in(const List list, int i) {
    if (list == NULL) {
        return 0;
    }
    if (list->value == i) {
        return 1;
    }
    return in(list->next, i);
}

// no worky
void deleteFirst(List *list, int value) {
    if (*list == NULL) {
        return;
    }
    if ((*list)->next->value == value) {
        (*list)->next = (*list)->next->next;
        return;
    }
    deleteFirst(list, value);
}

int main() {
    List list = create();
    prepend(&list, 20);
    prepend(&list, 30);
    print(list);
    printf("%d\n", head(list).value);
    printf("%d\n", last(list).value);
    printf("%d\n", isEmpty(list));
    printf("%d\n", in(list, 20));
    printf("%d\n", in(list, 50));
    deleteFirst(&list, 30);
    print(list);

    return 0;
}
