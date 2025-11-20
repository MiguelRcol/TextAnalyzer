#include "../include/analyzer.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s [-n TOP] [file]\n", program_name);
    fprintf(stderr, "  -n TOP   Number of top words to display (default: 10)\n");
    fprintf(stderr, "  file     Optional path to a text file. If omitted, reads from stdin.\n");
}

static void print_metrics(const TextMetrics *metrics) {
    printf("Characters      : %zu\n", metrics->character_count);
    printf("Lines           : %zu\n", metrics->line_count);
    printf("Words           : %zu\n", metrics->word_count);
    printf("Sentences       : %zu\n", metrics->sentence_count);
    printf("Avg word length : %.2f\n", metrics->average_word_length);
    printf("Longest word    : %zu characters\n", metrics->longest_word_length);
}

static void print_top_words(const WordFrequencyList *list, int top_n) {
    if (list->size == 0) {
        printf("No words found.\n");
        return;
    }

    if (top_n < 0) {
        top_n = (int)list->size;
    }

    printf("\nTop %d words:\n", top_n);
    int limit = top_n < (int)list->size ? top_n : (int)list->size;
    for (int i = 0; i < limit; i++) {
        printf("%3d. %-20s %5zu\n", i + 1, list->items[i].word, list->items[i].count);
    }
}

int main(int argc, char *argv[]) {
    const char *path = NULL;
    int top_n = 10;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Missing value for -n option.\n");
                print_usage(argv[0]);
                return EXIT_FAILURE;
            }
            top_n = atoi(argv[++i]);
            if (top_n <= 0) {
                fprintf(stderr, "Top value must be positive.\n");
                return EXIT_FAILURE;
            }
        } else if (path == NULL) {
            path = argv[i];
        } else {
            fprintf(stderr, "Unexpected argument: %s\n", argv[i]);
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    FILE *input = stdin;
    if (path != NULL) {
        input = fopen(path, "r");
        if (input == NULL) {
            fprintf(stderr, "Unable to open %s: %s\n", path, strerror(errno));
            return EXIT_FAILURE;
        }
    }

    WordFrequencyList frequencies;
    init_word_frequency_list(&frequencies);
    TextMetrics metrics;
    analyze_stream(input, &metrics, &frequencies);

    if (path != NULL) {
        fclose(input);
    }

    print_metrics(&metrics);
    print_top_words(&frequencies, top_n);

    free_word_frequency_list(&frequencies);
    return EXIT_SUCCESS;
}
