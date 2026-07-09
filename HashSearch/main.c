#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 16

// ##############################################################################
// LISTS

typedef struct ListElement {
    char *value;
    struct ListElement *next;
} ListElement;

typedef struct List {
    ListElement *head;
} List;

void printList(const List *l) {
    printf("List elements: ");
    ListElement *e = l->head;
    while (e != NULL) {
        printf(" %s", e->value);
        e = e->next;
    }
    printf("\n");
}

void appendToList(List *l, ListElement* new) {
    // get first element of list
    ListElement *e = l->head;

    // get last element of list
    while (e->next != NULL) {
        e = e->next;
    }

    // finally, append the new element
    e->next = new;
}

List* createNewListWithElement(ListElement* new) {
    List *l = malloc(sizeof(List));
    l->head = new;
    new->next = NULL;
    return l;
}

ListElement* searchList(List *l, char *s) {
    if (l == NULL) return NULL;

    ListElement *e = l->head;
    while(e->value != s && e->next != NULL) {
        e = e->next;
    }
    if (e->value != s) {
        return NULL;
    }
    return e;
}

int getListIndex(List *l, ListElement *e) {
    int index = 0;
    ListElement *le = l->head;

    while(le != e && le->next != NULL) {
        le = le->next;
        index++;
    }
    if (le != e) {
        return -1;
    }

    return index;
}

void freeList(List *l) {
    if (l == NULL) return;

    ListElement *e = l->head;
    while (e != NULL) {
        ListElement *next = e->next;
        free(e);
        e = next;
    }
    free(l);
}

// ##############################################################################
// HASH FUNCTIONS

// more hashing algorithms partow.net/programming/hashfunctions
int createHash(char *input, int length) {
    int hash = input[0] + input[length - 1] * 11 + length * 26;
    return hash % TABLE_SIZE;
}

void addToHashTable(List *table[], char *s) {
    int hash = createHash(s, strlen(s));

    ListElement *new = malloc(sizeof(ListElement));
    new->value = s;

    if (table[hash] == NULL) {
        table[hash] = createNewListWithElement(new);
    } else {
        appendToList(table[hash], new);
    }
}

void printHashTable(List *table[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i] != NULL) {
            printf("\nHash: %d\n", i);
            printList(table[i]);
        }
    }
}

void searchHashTable(List *table[], char *s) {
    // find hash
    int hash = createHash(s, strlen(s));

    // do actual search
    ListElement *e = searchList(table[hash], s);

    // console output
    printf("Element \"%s\" with hash %d ", s, hash);
    if (e == NULL) {
        printf("has not been found.\n");
        return;
    }
    printf("has been found at index %d.\n", getListIndex(table[hash], e));
}

void freeHashTable(List *table[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        freeList(table[i]);
    }
}

// ##############################################################################
// TEST FUNCTIONS / MAIN

void test_hash_table() {
    #define WORD_AMOUNT 32

    List *hash_table[TABLE_SIZE] = { NULL };

    char *testText[WORD_AMOUNT] = {
        "pennsylvanicus",
        "title-page",
        "Menodice",
        "amphid",
        "coercend",
        "hyetometrographic",
        "bramah",
        "tear-pictured",
        "spondylolisthesis",
        "colicker",
        "turdine",
        "pre-explain",
        "matza",
        "oversentimentalism",
        "overindulges",
        "bistered",
        "Ebionitism",
        "untimed",
        "throttled",
        "chymosin",
        "Polygonella",
        "untwist",
        "underminister",
        "demutization",
        "skinflintiness",
        "Hermas",
        "conscripttion",
        "dummered",
        "full-flocked",
        "alang-alang",
        "interpretament",
        "Taimi"
    };

    // populate hash table with lists
    for (int i = 0; i < WORD_AMOUNT; i++) {
        addToHashTable(hash_table, testText[i]);
    }

    // print out the hash table
    printHashTable(hash_table);
    printf("\n");

    // search for existing and non-existing element
    searchHashTable(hash_table, testText[3]);
    searchHashTable(hash_table, testText[30]);

    freeHashTable(hash_table);
}

int main() {
    test_hash_table();

    return 0;
}
