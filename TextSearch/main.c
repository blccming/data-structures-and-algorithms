#include <stdio.h>
#include <string.h>

#define N_LEN 32

// Search for a string s inside of string text.
void linearTextSearch(char *s, char *text) {
    for (int i = 0; i < N_LEN; i++) {
        for (int j = 0; j < strlen(s); j++) {
            if (s[j] != text[i + j]) {
                break;
            }
            if (j == 2) {
                printf("Match found at index %d.\n", i);
                return;
            }
        }
    }
    printf("No match found.\n");
}

int main() {
    char *s = "hello";

    char text[N_LEN] = "cw1ce7oOpWkCATnVeR6uhvOyTahKjbfv";
    printf("Searching for %s in %s\n", s, text);
    linearTextSearch(s, text);
    printf("\n");

    strncpy(text, "ZlpDS72Tu2N7bjHhelloFf6wFxhm3b0", N_LEN);
    printf("Searching for %s in %s\n", s, text);
    linearTextSearch(s, text);

    return 0;
}
