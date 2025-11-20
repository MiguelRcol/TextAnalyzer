#ifndef ANALYZER_H
#define ANALYZER_H

#include <stdio.h>
#include <stddef.h>

#define WORD_BUFFER_CAPACITY 256

typedef struct {
    size_t character_count;
    size_t word_count;
    size_t line_count;
    size_t sentence_count;
    double average_word_length;
    size_t longest_word_length;
} TextMetrics;

typedef struct {
    char *word;
    size_t count;
} WordFrequency;

typedef struct {
    WordFrequency *items;
    size_t size;
    size_t capacity;
} WordFrequencyList;

void init_word_frequency_list(WordFrequencyList *list);
void free_word_frequency_list(WordFrequencyList *list);
void add_word(WordFrequencyList *list, const char *word);
void sort_word_frequencies(WordFrequencyList *list);

void analyze_stream(FILE *stream, TextMetrics *metrics, WordFrequencyList *frequencies);

#endif
