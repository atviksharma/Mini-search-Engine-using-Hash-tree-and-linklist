#ifndef INDEXER_H
#define INDEXER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>
#include <sys/stat.h>
#include <sys/types.h>

#define TABLE_SIZE 10007  // Hash table size

typedef struct DocNode {
    char *docName;
    struct DocNode *next;
} DocNode;

typedef struct Node {
    char *word;
    DocNode *docs;
    struct Node *next;
} Node;

unsigned int hash(const char *word);
void cleanWord(char *word);
void insertWord(Node **hashTable, const char *word, const char *docName);
void indexDocuments(Node **hashTable, const char *folderPath);
void startSearch(Node **hashTable);
void freeIndex(Node **hashTable);

#endif
