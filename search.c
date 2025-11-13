#include "indexer.h"

void startSearch(Node **hashTable) {
    char query[256];

    while (1) {
        printf("\nEnter search word (or 'exit' to quit): ");
        scanf("%255s", query);

        if (strcmp(query, "exit") == 0)
            break;

        cleanWord(query);
        unsigned int index = hash(query);
        Node *temp = hashTable[index];

        while (temp && strcmp(temp->word, query) != 0)
            temp = temp->next;

        if (!temp) {
            printf("No documents found containing '%s'\n", query);
        } else {
            int count = 0;
            printf("\nDocuments containing '%s':\n", query);
            DocNode *doc = temp->docs;
            while (doc) {
                printf("📄 %s\n", doc->docName);
                count++;
                doc = doc->next;
            }
            printf("Total documents found: %d\n", count);
        }
    }
}
