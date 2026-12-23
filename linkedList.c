

//== Linked List ===============================================================

//-- Dependencies --------------------------------
#include "linkedList.h"
#include <stdbool.h>
#include <stdlib.h>

//-- Public Functions ----------------------------
bool listIsEmpty(struct listNode **self) {
    if(NULL == *self) { return true;}
    return false;
}
bool listContains(struct listNode **self, void *data) {
    if(listIsEmpty(self)) { return false;}
    if((*self)->data == data) { return true;}
    while(NULL != (*self)->next) {
        self = &((*self)->next);
        if((*self)->data == data) { return true;}
    }
    return false;
}
struct listNode *listAdd(struct listNode **self, void *data) {
    // Find end of list
    struct listNode **listEnd = self;
    if(!listIsEmpty(self)) {
        do {
            if((*listEnd)->data == data) { return *listEnd;}
            listEnd = &((*listEnd)->next);
        }
        while(NULL != *listEnd);
    }
    // Add to end of list
    struct listNode *nodeNew = calloc(1, sizeof(struct listNode));
    if(NULL == nodeNew) { return NULL;}
    nodeNew->data = data;
    *listEnd = nodeNew;
    return nodeNew;
}
void listRemove(struct listNode **self, void *data) {
    struct listNode **nodeCurrent = self;
    while(!listIsEmpty(nodeCurrent)) {
        // continue until correct node is found
        if((*nodeCurrent)->data != data) {
            nodeCurrent = &((*nodeCurrent)->next);
            continue;
        }
        // This is the correct node
        struct listNode *nodeOld = *nodeCurrent;
        *nodeCurrent = (*nodeCurrent)->next;
        free(nodeOld);
        return;
    }
}
void listEmpty(struct listNode **self) {
    struct listNode *nodeCurrent = *self;
    *self = NULL;
    struct listNode *nodeOld = NULL;
    while(NULL != nodeCurrent) {
        nodeOld = nodeCurrent;
        nodeCurrent = nodeCurrent->next;
        free(nodeOld);
    }
}

//-- Dummied out Tests ---------------------------
/*
struct tester {
    struct listNode *list;
} test = {NULL};
struct testData {
    char key[5];
    uint8_t value;
};
struct testData data[5] = {
    {"zero", 0},
    {"juan", 1},
    {"chew", 2},
    {"thwe", 3},
    {"four", 4}
};
void gameIterate() {
    if(controlPress.bits.primary) {
        // Test is Empty
        if(listIsEmpty(&(test.list))) { printf("PASS -- Empty List Is Empty\n");}
        else { printf("FAIL -- Empty List Is Empty\n");}
        struct listNode nodeTemp;
        test.list = &nodeTemp;
        if(!listIsEmpty(&(test.list))) { printf("PASS -- Full List not Empty\n");}
        else { printf("FAIL -- Full List not Empty\n");}
        test.list = NULL;
        // Test Add
        struct listNode *nodeNext = listAdd(&(test.list), data+0);
        if(test.list->data == data) { printf("PASS -- Add to empty list\n");}
        else { printf("FAIL -- Add to empty list\n");}
        if(NULL == nodeNext || nodeNext->data != data) { printf("FAIL -- Return new list node\n");}
        listAdd(&(test.list), data+1);
        if(NULL != nodeNext->next) { printf("PASS -- Linkage on add\n");}
        else { printf("FAIL -- Linkage on add\n");}
        listAdd(&(test.list), data+2);
        listAdd(&(test.list), data+3);
        if(
            nodeNext->data == data+0
            && nodeNext->next->data == data+1
            && nodeNext->next->next->data == data+2
            && nodeNext->next->next->next->data == data+3
        ) { printf("PASS -- Multi-Add\n");}
        else { printf("FAIL -- Multi-Add\n");}
        nodeNext = listAdd(&(test.list), data+2);
        if(NULL == test.list->next->next->next->next && NULL != nodeNext->next) {
            printf("PASS -- Unique Addition\n");
        }
        else { printf("FAIL -- Unique Addition\n");}
        if(listContains(&(test.list), data+3)) {
            printf("PASS -- Contents can be found\n");
        } else { printf("FAIL -- Contents can be found\n");}
        if(!listContains(&(test.list), data+4)) {
            printf("PASS -- Does not find data not in list\n");
        } else { printf("FAIL -- Does not find data not in list\n");}
        listRemove(&(test.list), data+0);
        if(test.list->data == data+1 && test.list->next->data == data+2) {
            printf("PASS -- Remove from head\n");
        }
        else { printf("FAIL -- Remove from head\n");}
        listRemove(&(test.list), data+2);
        if(test.list->next->data == data+3) {
            printf("PASS -- Remove from middle\n");
        }
        else { printf("FAIL -- Remove from middle\n");}
        listRemove(&(test.list), data+3);
        if(NULL == test.list->next) {
            printf("PASS -- Remove from end\n");
        }
        else { printf("FAIL -- Remove from end\n");}
    }
    */
