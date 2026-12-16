#ifndef data_h
#define data_h

typedef struct Word {
    char *text;
    struct Word *prev;
    struct Word *next;
} Word;

struct Word *head;
struct Word *tail;

int loadData(char *filename);

int getNumWords(char *filename);

void freeData();

#endif