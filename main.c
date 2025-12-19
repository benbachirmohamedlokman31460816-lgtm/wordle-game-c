#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 5000
#define WORD_LEN 5
#define MAX_TRIES 6

char dict[MAX_WORDS][WORD_LEN + 1];
int dict_size = 0;


void load_dictionary(const char *filename) {
    FILE *f = fopen("words.txt", "r");
    if (f==NULL) {
        printf("Error !\n");
        return 1;
    }

    while (fscanf(f, "%s", dict[dict_size]) != EOF) {
        dict_size++;
    }
    fclose(f);
}


void get_feedback(const char *target, const char *guess, char *fb) {
    int used[WORD_LEN] = {0};

    for (int i = 0; i < WORD_LEN; i++) {
        if (guess[i] == target[i]) {
            fb[i] = 'G';
            used[i] = 1;
        } else {
            fb[i] = 'X';
        }
    }

    for (int i = 0; i < WORD_LEN; i++) {
        if (fb[i] == 'X') {
            for (int j = 0; j < WORD_LEN; j++) {
                if (!used[j] && guess[i] == target[j]) {
                    fb[i] = 'Y';
                    used[j] = 1;
                    break;
                }
            }
        }
    }
    fb[WORD_LEN] = '\0';
}


int matches_feedback(const char *word, const char *guess, const char *fb) {
    char temp[WORD_LEN + 1];
    get_feedback(word, guess, temp);
    return strcmp(temp, fb) == 0;
}

int main() {
    srand(time(NULL));
    load_dictionary("words.txt");

    char target[WORD_LEN + 1];
    strcpy(target, dict[rand() % dict_size]);

    int alive[MAX_WORDS];
    for (int i = 0; i < dict_size; i++)
        alive[i] = 1;

  char guess[WORD_LEN + 1];
strcpy(guess, dict[rand() % dict_size]);

    char fb[WORD_LEN + 1];

    for (int attempt = 1; attempt <= MAX_TRIES; attempt++) {
        get_feedback(target, guess, fb);
        printf("Attempt %d: %s -> %s\n", attempt, guess, fb);

        if (strcmp(fb, "GGGGG") == 0) {
            printf("Solved in %d attempts\n", attempt);
            return 0;
        }

        for (int i = 0; i < dict_size; i++) {
            if (alive[i] && !matches_feedback(dict[i], guess, fb)) {
                alive[i] = 0;
            }
        }

        for (int i = 0; i < dict_size; i++) {
            if (alive[i]) {
                strcpy(guess, dict[i]);
                break;
            }
        }
    }

    printf("Failed. Target word was: %s\n", target);
    return 0;
}

