#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* next;
}Node;

Node* CreateLifoSLL(int n){
    Node* H=NULL;
    Node* Q;
    int i, val;
    for(i=0;i<n;i++){
        val=rand()%100;
        Q=(Node*)malloc(sizeof(Node));
        Q->data=val;
        Q->next=H;
        H=Q;
    }
    return H;
}

Node* CreateFifoSLL(int n){
    Node* H=NULL;
    Node* Q;
    Node* tail=NULL;
    int i, val;
    for(i=0;i<n;i++){
        val=rand()%100;
        Q=(Node*)malloc(sizeof(Node));
        Q->data=val;
        Q->next=NULL;
        if(H==NULL){
            H=Q;
            tail=Q;
        }else{
            tail->next=Q;
            tail=Q;
        }
    }
    return H;
}

void DisplaySLL(Node* H){
    Node* Q=H;
    while(Q!=NULL){
        printf("%d -> ", Q->data);
        Q=Q->next;
    }
    printf("NULL\n");
}

void DeleteValueSLL(Node** H, int V){
    Node* Q=*H;
    Node* prev=NULL;
    while(Q!=NULL){
        if(Q->data==V){
            if(prev==NULL){
                *H=Q->next;
                free(Q);
                Q=*H;
            }else{
                prev->next=Q->next;
                free(Q);
                Q=prev->next;
            }
        }else{
            prev=Q;
            Q=Q->next;
        }
    }
}

void DeleteDuplicate(Node* H){
    Node* ptr1=H;
    Node* ptr2;
    Node* dup;
    while(ptr1!=NULL && ptr1->next!=NULL){
        ptr2=ptr1;
        while(ptr2->next!=NULL){
            if(ptr2->next->data==ptr1->data){
                dup=ptr2->next;
                ptr2->next=ptr2->next->next;
                free(dup);
            }else{
                ptr2=ptr2->next;
            }
        }
        ptr1=ptr1->next;
    }
}

int isPrefix(Node* L1, Node* L2){
    Node* Q1=L1;
    Node* Q2=L2;
    while(Q1!=NULL){
        if(Q2==NULL || Q1->data!=Q2->data){
            return 0;
        }
        Q1=Q1->next;
        Q2=Q2->next;
    }
    return 1;
}

int main(){
    srand(1);
    int n=5;
    Node* L1=CreateLifoSLL(n);
    printf("LIFO SLL: ");
    DisplaySLL(L1);
    Node* L2=CreateFifoSLL(n);
    printf("FIFO SLL: ");
    DisplaySLL(L2);
    DeleteDuplicate(L2);
    printf("FIFO SLL after duplicate deletion: ");
    DisplaySLL(L2);
    if(L2!=NULL){
        DeleteValueSLL(&L2, L2->data);
        printf("FIFO SLL after deleting first value: ");
        DisplaySLL(L2);
    }
    printf("Is L1 prefix of L2? %d\n", isPrefix(L1, L2));
    return 0;
}
