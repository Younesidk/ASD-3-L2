#include <stdio.h>
#include <stdlib.h>

typedef struct DNode{
    int data;
    struct DNode* prev;
    struct DNode* next;
}DNode;

DNode* CreateFifoDLL(int n){
    DNode* H=NULL;
    DNode* tail=NULL;
    DNode* Q;
    int i, val;
    for(i=0;i<n;i++){
        val=rand()%100;
        Q=(DNode*)malloc(sizeof(DNode));
        Q->data=val;
        Q->next=NULL;
        Q->prev=NULL;
        if(H==NULL){
            H=Q;
            tail=Q;
        }else{
            tail->next=Q;
            Q->prev=tail;
            tail=Q;
        }
    }
    return H;
}

void DisplayDLL(DNode* H){
    DNode* Q=H;
    while(Q!=NULL){
        printf("%d <-> ", Q->data);
        Q=Q->next;
    }
    printf("NULL\n");
}

void DeleteValueDLL(DNode** H, int V){
    DNode* Q=*H;
    while(Q!=NULL){
        if(Q->data==V){
            if(Q==*H){
                *H=Q->next;
                if(*H!=NULL){
                    (*H)->prev=NULL;
                }
                free(Q);
                Q=*H;
            }else{
                Q->prev->next=Q->next;
                if(Q->next!=NULL){
                    Q->next->prev=Q->prev;
                }
                DNode* temp=Q;
                Q=Q->next;
                free(temp);
            }
        }else{
            Q=Q->next;
        }
    }
}

void RightRotation(DNode** H){
    if(*H==NULL || (*H)->next==NULL){
        return;
    }
    DNode* tail=*H;
    while(tail->next!=NULL){
        tail=tail->next;
    }
    tail->prev->next=NULL;
    tail->prev=NULL;
    tail->next=*H;
    (*H)->prev=tail;
    *H=tail;
}

int isSuffix(DNode* L1, DNode* L2){
    if(L1==NULL){
        return 1;
    }
    if(L2==NULL){
        return 0;
    }
    DNode* tail1=L1;
    while(tail1->next!=NULL){
        tail1=tail1->next;
    }
    DNode* tail2=L2;
    while(tail2->next!=NULL){
        tail2=tail2->next;
    }
    DNode* Q1=tail1;
    DNode* Q2=tail2;
    while(Q1!=NULL){
        if(Q2==NULL || Q1->data!=Q2->data){
            return 0;
        }
        Q1=Q1->prev;
        Q2=Q2->prev;
    }
    return 1;
}

int main(){
    srand(1);
    int n=5;
    DNode* L1=CreateFifoDLL(n);
    printf("FIFO DLL: ");
    DisplayDLL(L1);
    RightRotation(&L1);
    printf("DLL after Right Rotation: ");
    DisplayDLL(L1);
    if(L1!=NULL){
        DeleteValueDLL(&L1, L1->data);
        printf("DLL after deleting value: ");
        DisplayDLL(L1);
    }
    DNode* L2=CreateFifoDLL(n);
    printf("Second FIFO DLL: ");
    DisplayDLL(L2);
    printf("Is L1 suffix of L2? %d\n", isSuffix(L1, L2));
    return 0;
}
