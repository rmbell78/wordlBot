#include <stdio.h>
#include "data.h"


int main(int argc, char *argv[]){
    if(loadData("Data/combined_wordlist.txt") < 0){
        printf("Error, exiting . . .\n");
        freeData();
        return -1;
    }



    freeData();
    return 0;
}

void testLoading(){
    Word *ptr = head;
    while(ptr != NULL){
        printf("%s\n", ptr->text);
        ptr = ptr->next;
    }
}