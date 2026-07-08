# Mini Search Engine

A CLI-based text search engine built in C++ from scratch, implementing an inverted index for fast word-to-document lookups across multiple files.

## Overview

This project indexes `.txt` files from a directory and lets users search for words instantly using a hash-map-based inverted index — no external search libraries, no database. Built as a hands-on C++ learning project to go deeper into STL containers, file I/O, and search/indexing algorithms.

## Features

- **Recursive file indexing** — scans a directory (including subfolders) for `.txt` files at startup
- **Inverted index** — maps each word to the files, lines, and positions where it appears
- **Tokenization & cleaning** — lowercases text, strips punctuation, and filters common stopwords (the, is, and, etc.)
- **Exact word search** — instantly returns every file, line, and position where a word occurs
- **Multi-word AND/OR search** — find files containing all query words, or any of them
- **Same-line co-occurrence search** — detects when multiple query words appear together on the same line, not just the same file
- **CLI loop** — interactive prompt for repeated searches without restarting the program

## How It Works

1. On startup, the program recursively scans a target directory and collects all `.txt` file paths.
2. Each file is read line by line. Every line is cleaned (lowercased, punctuation stripped) and split into words.
3. Stopwords and single-character tokens are filtered out during indexing.
4. Remaining words are inserted into an inverted index: `word → fileNumber → [(line, position), ...]`
5. At query time, the index is looked up directly — no re-scanning files — giving near-instant results.
6. For multi-word queries, per-word file/line sets are intersected (AND) or unioned (OR) to find matches.

## Tech Stack

C++ · C++ STL (`unordered_map`, `unordered_set`, `vector`) · Object-Oriented Design · File I/O · `std::filesystem` · CLI

## Project Structure

```
├── main.cpp        # CLI entry point and search loop
├── srch.h / .cpp   # Indexing and search logic
├── index.h / .cpp  # File discovery via filesystem scan
```

## Usage

```bash
# Build
g++ -std=c++17 main.cpp src/*.cpp -Include -o search_engine

# Run
./search_engine
```

```
=== Mini Search Engine ===
Indexing files...
Indexing complete. Type a word to search (or 'exit' to quit).

Search: build
File: files/post.txt | Line: 7 | Pos: 2
...

Search: exit
Goodbye!
```

## Future Improvements

This project is being built incrementally as a learning exercise. Planned next steps:

- [ ] **TF-IDF ranking** — score and sort search results by relevance instead of returning unordered matches
- [ ] **Index persistence** — serialize the inverted index to disk (JSON) so the program doesn't re-index every run
- [ ] **REST API layer** — expose search functionality over HTTP using `cpp-httplib` + `nlohmann/json`, enabling integration with a frontend
- [ ] **Trie-based prefix search** — support autocomplete-style queries (e.g. `prog` matching `program`, `programming`)
- [ ] **Phrase search** — exact multi-word phrase matching using adjacent word positions
- [ ] **Configurable stopword list** — load stopwords from an external file instead of hardcoding them
- [ ] **Incremental indexing** — detect and index only new/changed files instead of a full re-scan

## Learning Goals

This project was built to strengthen practical C++ skills: STL containers for real-world problems, file system traversal, string processing, and designing data structures around actual query patterns rather than theory alone.
