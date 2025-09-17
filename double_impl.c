#include "double_prot.h"

Node* createNode(int value){
    Node*tmp=(Node*)malloc(sizeof(Node));
    if(tmp == NULL){
        printf("Memory allocation failed:\n");
        exit(EXIT_FAILURE);
    }
    tmp->next = NULL;
    tmp->prev = NULL;
    tmp->value = value;
    return tmp;
}
void init(DoublyLinkedList*list){
    list->size = 0;
    list->head = NULL;
    list->tail = NULL;
}
void insertBack(DoublyLinkedList*list,int*value){
    Node* ptr = createNode(*value);
    if(list->size == 0){
        list->head = ptr;
        list->head->prev = NULL;
    }
    else{
    list->tail->next = ptr;
    ptr->prev = list->tail;
    }
    list->tail = ptr;
    list->tail->next = NULL;
    list->size++;
}
void insertFront(DoublyLinkedList*list,int*value){
    Node* ptr = createNode(*value);
    if(list->size == 0){
        list->tail = ptr;
        list->tail->next = NULL;
    }
    else{
        list->head->prev = ptr;
        ptr->next = list->head;
    }
    list->head = ptr;
    list->head->prev = NULL;
    list->size++;
}
void insertAfter(DoublyLinkedList*list,Node* NODE,int*value){
    if(NODE == NULL){
        printf("The given Node doesn't exist:\n");
        return;
    }
    if(list->size == 0){
        printf("CANT PUT THE NODE CAUSE THE LIST IS EMPTY:\n");
        return;
    }
    if(NODE == list->tail){
        insertBack(list,value);
        return;
    }
    Node* tmp = list->head;
    for(int i=0;i < list->size-1 && tmp != NODE;++i){
        tmp = tmp->next;
    }
    if(tmp != NODE){
        printf("Node not found:\n");
        return;
    }
    Node* ptr = createNode(*value);
    ptr->prev = tmp;
    tmp->next->prev = ptr;
    ptr->next = tmp->next;
    tmp->next = ptr;
    list->size++;
}
void insertBefore(DoublyLinkedList*list,Node*NODE,int*value){
    if(NODE == NULL){
        printf("The given Node doesn't exist:\n");
        return;
    }
    if(list->size == 0){
        printf("CANT PUT THE NODE CAUSE THE LIST IS EMPTY:\n");
        return;
    }
    if(NODE == list->head){
        insertFront(list,value);
        return;
    }
    Node* tmp = list->head;
    for(int i=0;i < list->size-1 && tmp != NODE;++i){
        tmp = tmp->next;
    }
    if(tmp != NODE){
        printf("Node not found:\n");
        return;
    }
    Node*ptr=createNode(*value);
    ptr->next = tmp;
    ptr->prev = tmp->prev;
    tmp->prev->next = ptr;
    tmp->prev = ptr;
    list->size++;
}
void insert(DoublyLinkedList*list,int position,int*value){
    if(position < 0 || position > list->size){
        printf("False position:\n");
        return;
    }
    if(position == 0){
        insertFront(list,value);
        return;
    }
    if(position == list->size || list->size ==0){
        insertBack(list,value);
        return;
    }
    Node*tmp=list->head;
    for(int i=0;i < position;++i){
        tmp = tmp->next;
    }
    Node*ptr = createNode(*value);
    ptr->next = tmp;
    ptr->prev = tmp->prev;
    tmp->prev->next = ptr;
    tmp->prev = ptr;
    ++list->size;

}
void removeFront(DoublyLinkedList*list){
    if(list->size == 0){
        printf("Cant remove a Node cause the list is empty:\n");
        return;
    }
    if(list->size == 1){
        free(list->head);
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;
        return;
    }
    list->head = list->head->next;
    list->head->prev->next = NULL;
    free(list->head->prev);
    list->head->prev = NULL;
    --list->size;
}
void removeBack(DoublyLinkedList*list){
    if(list->size == 0){
        printf("Cant remove a Node cause the list is empty:\n");
        return;
    }
    if(list->size == 1){
        free(list->head);
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;
        return;
    }
    list->tail = list->tail->prev;
    list->tail->next->prev = NULL;
    free(list->tail->next);
    list->tail->next = NULL;
    --list->size;

}
void removeNode(DoublyLinkedList*list,Node*NODE){
    if(list->size == 0){
        printf("Cant remove a Node cause the list is empty:\n");
        return;
    }
    if(NODE == list->head){
        removeFront(list);
        return;
    }
    else if(NODE == list->tail){
        removeBack(list);
        return;
    }
    Node* tmp = list->head;//start
    for(int i=0;i < list->size-1 && tmp != NODE;++i){
        tmp = tmp->next;
    }
    if(tmp != NODE){
        printf("Node not found:\n");
        return;
    }//This way we can prevent Nodes from other lists
    NODE->prev->next = NODE->next;
    NODE->next->prev = NODE->prev;
    NODE->next = NULL;
    NODE->prev = NULL;
    free(NODE);
    --list->size;
}
Node* search(DoublyLinkedList*list,int*value){
    if(list->size == 0){
        printf("NO elements found(list is empty):\n");
        return NULL;
    }
    Node*tmp=list->head;
    for(int i=0;i < list->size;++i){
        if(tmp->value == *value){
            return tmp;
        }
        tmp = tmp->next;
    }
    printf("VALUE NOT FOUND:\n");
    return NULL;
}
void print(const DoublyLinkedList*list){
    if(list->size == 0){
        printf("The list is empty:\n");
        return;
    }
    Node*tmp=list->head;
    for(int i=0;i < list->size;++i){
        printf("%d -> ",tmp->value);
        tmp = tmp->next;
    }
    printf("NULL\n");
}
int getSize(const DoublyLinkedList*list){
    return list->size;
}
int isEmpty(const DoublyLinkedList*list){
    return !(list->size);
}
void printBackward(const DoublyLinkedList*list){
    if(list->size == 0){
        printf("THE LIST IS EMPTY:\n");
        return;
    }
    Node*tmp = list->tail;
    for(int i=0;i < list->size;++i){
        printf("%d -> ",tmp->value);
        tmp = tmp->prev;
    }
    printf("NULL\n");
    return;
}
void reverse(DoublyLinkedList*list){
    if(list->size == 0){
        printf("NO REVERSE(the list is empty):");
        return;
    }
    if(list->size == 1){
        return;
    }
    Node*tmp = list->head;
    list->tail = list->head;
    Node*test = NULL;
    for(int i=0;i < list->size;++i){
        test = tmp->prev;
        tmp->prev = tmp->next;
        tmp->next = test;
        if(tmp->prev == NULL){
            break;
        }
        tmp = tmp->prev;
    }
    list->head = tmp;
}
void copy(const DoublyLinkedList*list,DoublyLinkedList*dest){
    if(list->size == 0){
        printf("Nothing to copy:\n");
        return;
    }
    Node*tmp = list->head;
    int value=0;
    for(int i=0;i < list->size;++i){
        value = tmp->value;
        insertBack(dest,&value);
        tmp = tmp->next;
    }
}
void destroy(DoublyLinkedList*list){
    if(list->head == NULL){
        printf("The list is empty(can't be destroyed:)\n");
        return;
    }
    Node*tmp = list->head;
    for(int i=0;i < list->size;++i){
        if(tmp->next == NULL){
            free(tmp);
            break;
        }
        tmp = tmp->next;
        free(tmp->prev);
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}