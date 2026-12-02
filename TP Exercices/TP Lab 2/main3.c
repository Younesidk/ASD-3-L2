#include <stdio.h>
#include <stdlib.h>

typedef struct CNode{
    char letter;
    struct CNode* next;
}CNode;

void DisplayCLL(CNode* H){
    if(H==NULL){
        return;
    }
    CNode* Q=H;
    do{
        printf("%c", Q->letter);
        Q=Q->next;
    }while(Q!=H);
    printf("\n");
}

CNode* NextStep(CNode* H){
    if(H==NULL){
        return NULL;
    }
    CNode* newH=NULL;
    CNode* newTail=NULL;
    CNode* Q=H;
    do{
        if(Q->letter=='A'){
            char letters[]={'B', 'A', 'C'};
            int i;
            for(i=0;i<3;i++){
                CNode* node=(CNode*)malloc(sizeof(CNode));
                node->letter=letters[i];
                node->next=NULL;
                if(newH==NULL){
                    newH=node;
                    newTail=node;
                }else{
                    newTail->next=node;
                    newTail=node;
                }
            }
        }else if(Q->letter=='B'){
            char letters[]={'C', 'A', 'B'};
            int i;
            for(i=0;i<3;i++){
                CNode* node=(CNode*)malloc(sizeof(CNode));
                node->letter=letters[i];
                node->next=NULL;
                if(newH==NULL){
                    newH=node;
                    newTail=node;
                }else{
                    newTail->next=node;
                    newTail=node;
                }
            }
        }else if(Q->letter=='C'){
        }
        Q=Q->next;
    }while(Q!=H);
    if(newTail!=NULL){
        newTail->next=newH;
    }
    return newH;
}

void FreeCLL(CNode* H){
    if(H==NULL){
        return;
    }
    CNode* Q=H;
    CNode* nextNode;
    do{
        nextNode=Q->next;
        free(Q);
        Q=nextNode;
    }while(Q!=H);
}

int main(){
    int steps=3;
    CNode* H=(CNode*)malloc(sizeof(CNode));
    H->letter='A';
    H->next=H;
    printf("Step 0: ");
    DisplayCLL(H);
    int s;
    for(s=1;s<=steps;s++){
        CNode* nextH=NextStep(H);
        FreeCLL(H);
        H=nextH;
        printf("Step %d: ", s);
        DisplayCLL(H);
    }
    FreeCLL(H);
    return 0;
}
