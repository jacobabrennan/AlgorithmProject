

//== Linked List ===============================================================

/*-- Notes ---------------------------------------
How to use:
    Create a listNode. Treat the listNode as the list.
    Pass it to the various functions to perform the tasks.
Caveats:
    The list cannot contain duplicate items.
        If an item is added that already exists, the list is unchanged.
    listContains checks for pointers, not the value pointed at.
Future Considerations:
    Consider hiding the implementation details of the listNode.
        Rename listNode to linkedList.
        Declare linkedList in the header but move the definition to the c file.
        Add functions for getNext, getData, and (perhaps) addAfter.
*/

//-- Include Guard -------------------------------
#pragma once

//-- Dependencies --------------------------------
#include <stdbool.h>

//-- Data ----------------------------------------
struct listNode {
    void *data;
    struct listNode *next;
};

//-- Public Functions ----------------------------
bool listIsEmpty(struct listNode **self);
bool listContains(struct listNode **self, void *data);
struct listNode *listAdd(struct listNode **self, void *data);
void listRemove(struct listNode **self, void *data);
void listEmpty(struct listNode **self);
