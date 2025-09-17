#ifndef DOUBLE_LINKED
#define DOUBLE_LINKED

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    struct Node* next;
    struct Node* prev;
    int value;
} typedef Node;

typedef struct
{
    Node* head;
    Node* tail;
    int size;
} DoublyLinkedList;

Node* createNode(int value);
void init(DoublyLinkedList*list);
void insertBack(DoublyLinkedList*list,int*value);
void insertFront(DoublyLinkedList*list,int*value);
void insertAfter(DoublyLinkedList*list,Node*NODE,int*value);
void insertBefore(DoublyLinkedList*list,Node* NODE,int*value);
void insert(DoublyLinkedList*list,int position,int*value);
void print(const DoublyLinkedList*list);
void removeFront(DoublyLinkedList*list);
void removeBack(DoublyLinkedList*list);
void removeNode(DoublyLinkedList*list,Node*NODE);
Node* search(DoublyLinkedList*list,int*value);
int getSize(const DoublyLinkedList*list);
int isEmpty(const DoublyLinkedList*list);
void printBackward(const DoublyLinkedList*list);
void reverse(DoublyLinkedList*list);
void copy(const DoublyLinkedList*list,DoublyLinkedList*dest);
void destroy(DoublyLinkedList*list);

#endif