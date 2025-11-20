#include "../include/analyzer.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void ensure_capacity(WordFrequencyList *list) {
    if (list->capacity == 0) {
        list->capacity = 8;
        list->items = calloc(list->capacity, sizeof(WordFrequency));
    } else if (list->size >= list->capacity) {
        size_t new_capacity = list->capacity * 2;
        WordFrequency *resized = realloc(list->items, new_capacity * sizeof(WordFrequency));
        if (resized == NULL) {
            return;
        }
        list->items = resized;
        list->capacity = new_capacity;
    }
}

static char *duplicate_word(const char *word) {
    size_t length = strlen(word) + 1;
    char *copy = malloc(length);
    if (copy == NULL) {
        return NULL;
    }

    memcpy(copy, word, length);
    return copy;
}

void init_word_frequency_list(WordFrequencyList *list) {
    list->items = NULL;
    list->size = 0;
    list->capacity = 0;
}

void free_word_frequency_list(WordFrequencyList *list) {
    if (list->items == NULL) {
        return;
    }

    for (size_t i = 0; i < list->size; i++) {
        free(list->items[i].word);
    }

    free(list->items);
    list->items = NULL;
    list->size = 0;
    list->capacity = 0;
}

void add_word(WordFrequencyList *list, const char *word) {
    if (word == NULL || word[0] == '\0') {
        return;
    }

    for (size_t i = 0; i < list->size; i++) {
        if (strcmp(list->items[i].word, word) == 0) {
            list->items[i].count += 1;
            return;
        }
    }

    ensure_capacity(list);
    if (list->items == NULL) {
        return;
    }

    list->items[list->size].word = duplicate_word(word);
    if (list->items[list->size].word != NULL) {
        list->items[list->size].count = 1;
        list->size += 1;
    }
}

static int compare_frequency(const void *a, const void *b) {
    const WordFrequency *left = (const WordFrequency *)a;
    const WordFrequency *right = (const WordFrequency *)b;

    if (left->count < right->count) {
        return 1;
    }
    if (left->count > right->count) {
        return -1;
    }

    return strcmp(left->word, right->word);
}

void sort_word_frequencies(WordFrequencyList *list) {
    qsort(list->items, list->size, sizeof(WordFrequency), compare_frequency);
}

static void finalize_word(char *buffer, size_t length, TextMetrics *metrics, WordFrequencyList *frequencies, size_t *total_word_length) {
    if (length == 0) {
        return;
    }

    buffer[length] = '\0';
    metrics->word_count += 1;
    metrics->longest_word_length = length > metrics->longest_word_length ? length : metrics->longest_word_length;
    *total_word_length += length;
    add_word(frequencies, buffer);
}

void analyze_stream(FILE *stream, TextMetrics *metrics, WordFrequencyList *frequencies) {
    if (stream == NULL || metrics == NULL || frequencies == NULL) {
        return;
    }

    *metrics = (TextMetrics){0};
    size_t total_word_length = 0;
    char word_buffer[WORD_BUFFER_CAPACITY];
    size_t current_word_length = 0;
    int ch = 0;

    while ((ch = fgetc(stream)) != EOF) {
        metrics->character_count += 1;

        if (ch == '\n') {
            metrics->line_count += 1;
        }

        if (ch == '.' || ch == '!' || ch == '?') {
            metrics->sentence_count += 1;
        }

        if (isalnum(ch) || ch == '\'') {
            if (current_word_length < WORD_BUFFER_CAPACITY - 1) {
                word_buffer[current_word_length++] = (char)tolower(ch);
            }
        } else {
            finalize_word(word_buffer, current_word_length, metrics, frequencies, &total_word_length);
            current_word_length = 0;
        }

    }

    finalize_word(word_buffer, current_word_length, metrics, frequencies, &total_word_length);

    if (metrics->line_count == 0 && metrics->character_count > 0) {
        metrics->line_count = 1;
    }

    if (metrics->word_count > 0) {
        metrics->average_word_length = (double)total_word_length / metrics->word_count;
    }

    sort_word_frequencies(frequencies);
}
