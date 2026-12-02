#include <stdio.h>
#include "LibStacKQueue.c"

void InsertBottom(Stack *S, TypeElm V) {
    Stack R;
    TypeElm x;

    InitStack(&R);
    if (isSEmpty(*S)) {
        Push(&R,V);
    } else {
        Pop(S,&x);
        Push(&R,x);
        InsertBottom(S,V);
    }

    if (!isSEmpty(R)) {
        Pop(&R,&x);
        Push(S,x);
    }
}

void ReverseStack(Stack *S) {
    TypeElm x;
    if (!isSEmpty(*S)) {
        Pop(S,&x);
        ReverseStack(S);
        InsertBottom(S,x);
    }
}
