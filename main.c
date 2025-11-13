#include "indexer.h"

int main() {
    Node *hashTable[TABLE_SIZE] = {NULL};

    printf("Indexing documents in ./docs ...\n");
    indexDocuments(hashTable, "docs");
    printf("Indexing complete!\n");

    startSearch(hashTable);

    freeIndex(hashTable);
    return 0;
}
