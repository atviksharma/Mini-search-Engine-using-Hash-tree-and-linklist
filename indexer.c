#define _CRT_SECURE_NO_WARNINGS
#include "indexer.h"
#include <errno.h>

#ifdef _WIN32
#include <malloc.h>
#include <io.h>
char *my_strdup(const char *s) {
    size_t len = strlen(s) + 1;
    char *d = malloc(len);
    if (d) memcpy(d, s, len);
    return d;
}
#define strdup my_strdup
#endif

unsigned int hash(const char *word) {
    unsigned int hashVal = 0;
    while (*word)
        hashVal = (hashVal * 31 + *word++) % TABLE_SIZE;
    return hashVal;
}

void cleanWord(char *word) {
    int i, j = 0;
    for (i = 0; word[i]; i++)
        if (isalpha((unsigned char)word[i]))
            word[j++] = tolower(word[i]);
    word[j] = '\0';
}

void insertWord(Node **hashTable, const char *word, const char *docName) {
    unsigned int index = hash(word);
    Node *temp = hashTable[index];
    while (temp) {
        if (strcmp(temp->word, word) == 0) {
            DocNode *docTemp = temp->docs;
            while (docTemp) {
                if (strcmp(docTemp->docName, docName) == 0)
                    return;
                docTemp = docTemp->next;
            }
            DocNode *newDoc = malloc(sizeof(DocNode));
            newDoc->docName = strdup(docName);
            newDoc->next = temp->docs;
            temp->docs = newDoc;
            return;
        }
        temp = temp->next;
    }
    Node *newNode = malloc(sizeof(Node));
    newNode->word = strdup(word);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    newNode->docs = malloc(sizeof(DocNode));
    newNode->docs->docName = strdup(docName);
    newNode->docs->next = NULL;
}

void indexDocuments(Node **hashTable, const char *folderPath) {
    DIR *dir;
    struct dirent *entry;
    char filePath[512], word[256];
    struct stat st;

    if ((dir = opendir(folderPath)) == NULL) {
        perror("opendir");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.')
            continue;

        snprintf(filePath, sizeof(filePath), "%s/%s", folderPath, entry->d_name);
        if (stat(filePath, &st) == -1)
            continue;

        if (S_ISREG(st.st_mode)) {
            FILE *fp = fopen(filePath, "r");
            if (!fp)
                continue;

            while (fscanf(fp, "%255s", word) == 1) {
                cleanWord(word);
                if (strlen(word) > 0)
                    insertWord(hashTable, word, entry->d_name);
            }
            fclose(fp);
        }
    }
    closedir(dir);
}

void freeIndex(Node **hashTable) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node *temp = hashTable[i];
        while (temp) {
            Node *toFree = temp;
            temp = temp->next;

            free(toFree->word);

            DocNode *docTemp = toFree->docs;
            while (docTemp) {
                DocNode *dFree = docTemp;
                docTemp = docTemp->next;
                free(dFree->docName);
                free(dFree);
            }
            free(toFree);
        }
    }
}
