#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "AcorBot.c"
int main(){
    if (AcorInit()==1) return 1;
    char Input[128]="";
    while (1){
        printf("\nINPUT: ");
        fgets(Input,sizeof(Input),stdin);
        printf("OUTPUT: %s\n", FindResponse(Input ));
    }
    AcorQuit();
    return 0;
}