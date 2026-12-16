#include "data.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int loadData(char *fileName){
    int numWords = getNumWords(fileName);
    
    if(numWords <= 0){
        printf("File \"%s\" either was unable to be opened or does not contain any data\n", fileName);
        return -1;
    }

    printf("Number of words to load: %d\n", numWords);

    //I don't like this tbh
    //Create the data structure with empty values.
    for(int i = 0; i < numWords; i++){
        Word *tmp = malloc(sizeof(Word));
        tmp->next = NULL;
        tmp->prev=NULL;
        if(head == NULL){
            head = tmp;
            tail = tmp;
        } else {
            tail->next = tmp;
            tmp->prev = tail;
            tail = tmp;
        }
    }

    //Load data into the structure
    FILE *file = fopen(fileName, "r");

    char line[256];
    char *charPtr;
    Word *wordPtr = head;
    int count = 0;

    while(fgets(line, sizeof(line), file)){
        charPtr = strstr(line, "\n");
        if(charPtr != NULL){
            *charPtr = '\0';
        }
        wordPtr->text = strdup(line);
        wordPtr = wordPtr->next;
        count++;
    }

    printf("Words Loaded: %d\n", count);
    return 1;
}

int getNumWords(char *filename){
    FILE *file = fopen(filename, "r");

    if(!file){
        printf("Error opening file at: %s\n", filename);
        return -1;
    }

    char line[256];
    int i = 0;

    while(fgets(line, sizeof(line), file)){
        i++;
    }
    
    fclose(file);
    return i;
}

void freeData(){
    Word *ptr;

    while(head != NULL){
        ptr = head;
        head = head->next;
        free(ptr->text);
        free(ptr);
    }
}