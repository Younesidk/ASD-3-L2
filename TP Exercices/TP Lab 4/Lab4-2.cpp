#include <iostream>


typedef struct Node {
    int data;
    struct Node* next;
} Node;


void DisplaySLL(Node *Head) {
    if (Head != nullptr) {
        DisplaySLL(Head->next);
        printf("%d", Head->data);
    }
}

int SumFirst(Node *Head, int K) {
    if (Head != nullptr && K > 0) {
        return Head->data + SumFirst(Head->next, K-1);
    }
    return 0;
}

// We suppose we have the length of the linked list I guess
int SumLast(Node *Head, int K, int Length) {
    if ( K > Length) {
        return 0;
    }

    if (Head != nullptr && K > 0) {
        if (Length > K) {
            return SumLast(Head->next, K + 1, Length);
        }
        return Head->data + SumLast(Head->next, K, Length);
    }
    return 0;
}


