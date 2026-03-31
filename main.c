#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <time.h>

void game(int *is_quit, char *buffer, int *choice, char **endptr, int *computer, int *w, int *l, int *d);
void stat(int w, int l, int d);

int main (void) {
    srand(time(NULL));
    int choice, computer, is_quit = 0, w = 0, l = 0, d = 0;
    char buffer[100], *endptr;
    puts("Wecome to Rock, Scissors, Papers game!");
    game(&is_quit, buffer, &choice, &endptr, &computer, &w, &l, &d);
    stat(w, l, d);
    return 0;
}

void game(int *is_quit, char *buffer, int *choice, char **endptr, int *computer, int *w, int *l, int *d) {
    while (!*is_quit) {
        puts("Please, enter:");
        puts("Rock – 0");
        puts("Scissors - 1");
        puts("Papers - 2");
        puts("For exit - q");

        if (fgets(buffer, 10, stdin) == NULL) {
            continue;
        }
        errno = 0;

        if (*buffer == 'q') { *is_quit = 1; return; }

        *choice = strtol(buffer, endptr, 10);

        if (errno == ERANGE || *choice < 0 || *choice > 2) continue;
        if (*endptr == buffer) continue;

        while (**endptr == ' ' || **endptr == '\t') (*endptr)++;
        if (**endptr != '\n' && **endptr != '\0') continue;

        printf("Ok, you enter - %d\n", *choice);
        *computer = rand() % 3;

        puts("Rock, scissors, papers!");
        if (*choice == *computer) {
            puts("Draw! Repeat.");
            *d += 1;
        } else if ((*choice + 1 ) % 3 == *computer) {
            puts("You lose!");
            *l += 1;
        } else {
            puts("You win!");
            *w += 1;
        }
    }
}

void stat(const int w, const int l, const int d) {
    printf("Your statistic for this session: \nWins – %d\nLoses – %d\nDraws – %d\n", w, l, d);
}