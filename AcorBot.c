#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>
FILE *Knowledge=NULL;
FILE *ContextKnowledge=NULL;
int NumOfLines=1;
int ContextKnowledgeLines=1;
char Data[1024][128]; //Default Message+Response Database. Has zero contextual awerness other then some variables.
char ContextData[1024][256]; //Second database for Message+Response+Message+Response. Is slightly better at context.
char Fallbacks[4][32]={"Could you rephrase that?","I may not understand you fully.","I see...","Say that again?"};
char RepeatResponses[4][64]={"Uhh you literally just said that","Yeah, I heard you the first time","You already said that","No need to say it twice"};
char *Word=NULL;
char FinalResponse[128];
char Symbols[5]="!?.,'";
struct info{
    char Name[32];
    char Interests[5][32];
    char LastMessage[128];
};
struct botinfo{
    char Name[8];
    char LastResponse[128];
    char Response[128];
};
struct botinfo BotInfo;
struct info UserInfo;
struct SwappableWordsStruct{
    char Word[32];
    char Alternative[32];
};
struct SwappableWordsStruct SwappableWords[7];
void AcorQuit();
int AcorInit(){
    srand(time(NULL));
    strcpy(UserInfo.Name,"Buddy");
    Knowledge=fopen("Knowledge.txt","r");
    ContextKnowledge=fopen("ContextKnowledge.txt","r");
    if (!Knowledge||!ContextKnowledge) AcorQuit();
    int Num=1;
    int Num2=1;
    while ((Num=fgetc(Knowledge))!=EOF&&NumOfLines<1024) if (Num=='\n') NumOfLines++;
    while ((Num2=fgetc(ContextKnowledge))!=EOF && ContextKnowledgeLines<1024) if (Num2=='\n') ContextKnowledgeLines++;
    if (NumOfLines%2!=0) NumOfLines-=1;
    if (ContextKnowledgeLines%2!=0) ContextKnowledgeLines-=1;
    rewind(Knowledge);
    rewind(ContextKnowledge);
    for (int i=0; i<NumOfLines; i++) if (fgets(Data[i],128,Knowledge)==NULL) return 1;
    for (int i=0; i<ContextKnowledgeLines; i++) if (fgets(ContextData[i],128,ContextKnowledge)==NULL) return 1;

    //This right here sets the swappable words
    strcpy(SwappableWords[0].Word, "hey");
    strcpy(SwappableWords[0].Alternative, "hello");
    strcpy(SwappableWords[1].Word, "alright");
    strcpy(SwappableWords[1].Alternative, "okay");
    strcpy(SwappableWords[2].Word, "good");
    strcpy(SwappableWords[2].Alternative, "great");
    strcpy(SwappableWords[3].Word, "hey");
    strcpy(SwappableWords[3].Alternative, "hello");
    strcpy(SwappableWords[4].Word, "yes");
    strcpy(SwappableWords[4].Alternative, "sure");
    strcpy(SwappableWords[5].Word, "no");
    strcpy(SwappableWords[5].Alternative, "nah");
    strcpy(SwappableWords[6].Word, "hi");
    strcpy(SwappableWords[6].Alternative, "hello");
    strcpy(UserInfo.LastMessage,"");
    return 0;
}
int StringDifference(char *String1, char *String2){
    int Num=0;
    int Difference=0;
    if (strlen(String1) >= strlen(String2)){
        Num=strlen(String1)-strlen(String2);
        for (int i=0; i<strlen(String2); i++){
            if (String1[i]!=String2[i]) Difference++;
        }
    }
    else if (strlen(String2) >= strlen(String1)){
        Num=strlen(String2)-strlen(String1);
        for (int i=0; i<strlen(String1); i++){
            if (String1[i]!=String2[i]) Difference++;
        }
    }
    Difference+=Num;
    return Difference;
}
const char* FindResponse(char Input[]){
    char Text[128]="";
    for (int i=0;i<127 && Input[i] != '\0';i++) Text[i]=tolower(Input[i]);
    strcpy(BotInfo.LastResponse,BotInfo.Response);
    memset(BotInfo.Response,0,sizeof(BotInfo.Response));
    //Finds the closest match within the default Message+Response database
    int BestFit = 0;
    int LowestScore=1000;
    for (int i=0;i<NumOfLines;i+=2){
        int Similarity=StringDifference(Text,Data[i]);
        if (Similarity<LowestScore){
            BestFit=i;              //The actual index for it
            LowestScore=Similarity; //How similar it is
        }
    }
    char ContextText[384]="";
    snprintf(ContextText,sizeof(ContextText),"%s",UserInfo.LastMessage);
    snprintf(ContextText+strlen(ContextText),sizeof(ContextText)-strlen(ContextText),"%s",BotInfo.LastResponse);
    snprintf(ContextText+strlen(ContextText),sizeof(ContextText)-strlen(ContextText),"%s",Text);
    for (int i=0;i<strlen(ContextText);i++) if (ContextText[i]=='\n') ContextText[i]=' ';
    int ContextBestFit=0;
    int ContextLowestScore=1000;
    for (int i=0;i<ContextKnowledgeLines;i+=2){
        int Similarity=StringDifference(ContextText,ContextData[i]);
        if (Similarity<ContextLowestScore){
            ContextBestFit=i;              //The actual index for it
            ContextLowestScore=Similarity; //How similar it is
        }
    }
    char ResponseWords[32][128];
    char Message[128];
    if (LowestScore<ContextLowestScore-2) snprintf(Message,sizeof(Message),"%s",Data[BestFit+1]); //If the message doesnt require context, use normal database.
    else snprintf(Message,sizeof(Message),"%s",ContextData[ContextBestFit+1]); //If it DOES need context then use the Context DataBase
    //snprintf(Word,64,"%s",strtok(Message," "));
    Word=strtok(Message," ");
    int Counter=0;
    while (Word!=NULL&&Counter<32){
        strcpy(ResponseWords[Counter],Word);
        Word=strtok(NULL," ");
        Counter++;
    }
    //Checks if it can swap, and if it can, then do (Maybe I might change later on idk blahh)
    for (int i=0;i<Counter;i++){
        for (int q=0;q<7;q++){
            if (strstr(ResponseWords[i],"{USERNAME}")) strcpy(ResponseWords[i],UserInfo.Name);
            if (strcmp(ResponseWords[i],SwappableWords[q].Word)==0 && rand()%2==1) strcpy(ResponseWords[i],SwappableWords[q].Alternative);
            else if (strcmp(ResponseWords[i],SwappableWords[q].Alternative)==0 && rand()%2==1) strcpy(ResponseWords[i],SwappableWords[q].Word);
        }
    }
    //Turns the array to one string!!
    for (int i=0;i<Counter;i++){
        snprintf(BotInfo.Response+strlen(BotInfo.Response),sizeof(BotInfo.Response)-strlen(BotInfo.Response),"%s",ResponseWords[i]);
        snprintf(BotInfo.Response+strlen(BotInfo.Response),sizeof(BotInfo.Response)-strlen(BotInfo.Response),"%s"," ");
    }
    if (StringDifference(Text,UserInfo.LastMessage)<2) snprintf(BotInfo.Response,sizeof(BotInfo.Response),"%s",RepeatResponses[rand()%4]);
    snprintf(UserInfo.LastMessage,sizeof(UserInfo.LastMessage),"%s",Text);
    if (LowestScore>20) snprintf(BotInfo.Response,sizeof(BotInfo.Response),"%s",Fallbacks[rand()%4]);
    return BotInfo.Response;
}
void AcorQuit(){
    if (Knowledge) fclose(Knowledge);
    if (ContextKnowledge) fclose(ContextKnowledge);
    exit(1);
}
