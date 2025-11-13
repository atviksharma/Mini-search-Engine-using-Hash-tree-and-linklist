#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#ifdef _WIN32
#include <direct.h>
#define mkdir(dir) _mkdir(dir)
#endif

const char *topics[] = {
    "Computer Science", "Artificial Intelligence", "Data Structures",
    "Machine Learning", "Deep Learning", "C Programming",
    "Operating Systems", "Computer Networks", "Cyber Security",
    "Algorithms", "Mathematics", "Space Exploration", "World History",
    "Physics", "Chemistry", "Biology", "Astronomy", "Economics",
    "Geography", "Environmental Science"
};

const char *facts[] = {
    "is an important field of study worldwide.",
    "helps improve human life through technology.",
    "has many applications in daily activities.",
    "continues to evolve with new discoveries.",
    "is essential for innovation and research.",
    "is used in healthcare, education, and engineering."
};

int main(int argc, char *argv[]) {
    int numDocs = 500;
    if (argc > 1) numDocs = atoi(argv[1]);
    srand(time(NULL));

    struct stat st = {0};
    if (stat("docs", &st) == -1) mkdir("docs");

    printf("Generating %d documents in ./docs ...\n", numDocs);

    for (int i = 1; i <= numDocs; i++) {
        char filename[50];
        sprintf(filename, "docs/doc%04d.txt", i);
        FILE *fp = fopen(filename, "w");
        if (!fp) continue;

        fprintf(fp, "Document %d\n", i);
        for (int j = 0; j < 3; j++) {
            int t = rand() % (sizeof(topics)/sizeof(topics[0]));
            int f = rand() % (sizeof(facts)/sizeof(facts[0]));
            fprintf(fp, "%s %s\n", topics[t], facts[f]);
        }

        fclose(fp);
    }

    printf("Documents generated successfully!\n");
    return 0;
}