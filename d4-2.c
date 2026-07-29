#include<stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define Max 100
typedef struct{
    int val[Max];
    int top;
}STACK;
void createstack(STACK *s){
    s->top=-1;
}
int isempty(STACK *s){
    return s->top==-1;
}
int isfull(STACK *s){
    return s->top=Max-1;
}
void push(STACK *s,int num){
    if(s->top<Max-1){
        s->val[++s->top]=num;
    }
}
int pop(STACK *s){
    if(s->top>=0){
       return s->val[s->top--];
    }
    return -1;
}
int top(STACK *s){
    return s->val[s->top];
}
typedef struct {
    STACK s1,s2;
} MyQueue;
MyQueue* myQueueCreate() {
    MyQueue *obj = (MyQueue *)malloc(sizeof(MyQueue));
    createstack(&obj->s1);
    createstack(&obj->s2);
    return obj;
}
void myQueuePush(MyQueue* obj,int x) {
    while (!isempty(&obj->s1)) {
        push(&obj->s2,pop(&obj->s1));
    }
    push(&obj->s1,x);

    while (!isempty(&obj->s2)) {
        push(&obj->s1,pop(&obj->s2));
    }
}
int myQueuePop(MyQueue* obj) {
    return pop(&obj->s1);
}

int myQueuePeek(MyQueue* obj) {
    return top(&obj->s1);
}

bool myQueueEmpty(MyQueue* obj) {
    return isempty(&obj->s1);
}

void myQueueFree(MyQueue* obj) {
    free(obj);
}
int main() {

    MyQueue *q = myQueueCreate();

    myQueuePush(q, 1);
    myQueuePush(q, 2);
    myQueuePush(q, 3);

    printf("Front = %d\n", myQueuePeek(q));

    printf("Deleted = %d\n", myQueuePop(q));

    printf("Front = %d\n", myQueuePeek(q));

    if (myQueueEmpty(q))
        printf("Queue is Empty\n");
    else
        printf("Queue is Not Empty\n");

    myQueueFree(q);

    return 0;
}

/**
 * Your MyQueue struct will be instantiated and called as such:
 * MyQueue* obj = myQueueCreate();
 * myQueuePush(obj, x);
 
 * int param_2 = myQueuePop(obj);
 
 * int param_3 = myQueuePeek(obj);
 
 * bool param_4 = myQueueEmpty(obj);
 
 * myQueueFree(obj);
*/