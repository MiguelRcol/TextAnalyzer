# TextAnalyzer

A small C project for practicing systems programming and producing quick text statistics from the command line. The analyzer reads from a file or standard input, reports summary metrics, and lists the most frequent words.

## Building

Requirements: GCC (or another C99-compatible compiler) and `make`.

```bash
make
```

This generates `bin/text_analyzer`.

## Usage

```bash
./bin/text_analyzer [-n TOP] [file]
```

- `-n TOP` – how many of the most common words to display (default: 10)
- `file` – optional path to a text file. If omitted, the program reads from standard input.

### Examples

Analyze a sample file included in the repository:

```bash
./bin/text_analyzer samples/preamble.txt
```

Analyze input from a pipeline and only show the top 5 words:

```bash
echo "Hello world hello" | ./bin/text_analyzer -n 5
```

## What the analyzer reports

- Character, line, word, and sentence counts
- Average word length
- Length of the longest word
- Top-N most frequent words (case-insensitive)

## Project layout

- `include/` – public headers
- `src/` – analyzer implementation and CLI
- `samples/` – example text files for experimenting
- `Makefile` – build instructions
- `bin/` – build output directory (created by `make`)
