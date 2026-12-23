

//== Traversal Graph ===========================================================

//-- Dependencies --------------------------------
// Project files
#include "linkedList.h"
#include "traversalGraph.h"
#include "questGraph.h"
#include "seedManager.h"
// Standard C Libraries
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>

//-- Priority Queue Data & Forward Declarations --
#define TRAVERSAL_GRAPH_PRIORITY_QUEUE_CAPACITY 128
enum priorityQueueObjectType {
    TRAVERSAL_GRAPH_PRIORITY_QUEUE_NODE,
    TRAVERSAL_GRAPH_PRIORITY_QUEUE_EDGE
};
struct priorityQueueEntry {
    enum priorityQueueObjectType type;
    uint8_t priority;
    union {
        struct traversalGraphNode *node;
        struct traversalGraphEdge *edge;
    } object;
};
struct priorityQueue {
    uint8_t size;
    struct priorityQueueEntry entries[
        TRAVERSAL_GRAPH_PRIORITY_QUEUE_CAPACITY
    ];
};
static void priorityQueueInit(struct priorityQueue *queue);
static void priorityQueueSiftUp(struct priorityQueue *queue, uint8_t index);
static void priorityQueueSiftDown(struct priorityQueue *queue, uint8_t index);
static bool priorityQueuePush(
    struct priorityQueue *queue,
    enum priorityQueueObjectType type,
    void *object,
    uint8_t priority
);
static bool priorityQueuePop(
    struct priorityQueue *queue,
    struct priorityQueueEntry *entry
);

//-- Private Implementation ----------------------
static struct traversalGraphEdge *traversalGraphEdgeAdd(
    struct traversalGraphNode *start,
    struct traversalGraphNode *end,
    enum traversalGraphEdgeType edgeType,
    uint8_t edgeDependencies
) {
    // State: Managed Memory
    struct traversalGraphEdge *self = NULL;
    // Allocate and configure new edge
    self = malloc(sizeof(struct traversalGraphEdge));
    if(NULL == self) { goto failure;}
    self->edgeType = edgeType;
    self->directed = false;
    self->dependencies = edgeDependencies;
    self->start = start;
    self->end = end;
    // Add to start linked list
    if(NULL == listAdd(&start->edges, self)) { goto failure;}
    if(NULL == listAdd(&end->edges, self)) { goto failure;}
    // Handle Success
    return self;
    // Handle Failure
    failure:
    if(NULL != self) {
        listRemove(&start->edges, self);
        listRemove(&end->edges, self);
        free(self);
    }
    return NULL;
}
static void traversalGraphEdgeRemove(struct traversalGraphEdge *self) {
    if(NULL == self) { return;}
    if(NULL != self->start) {
        listRemove(&self->start->edges, self);
    }
    if(NULL != self->end) {
        listRemove(&self->end->edges, self);
    }
    free(self);
}

//-- Public Implementation -----------------------
struct traversalGraphNode *traversalGraphGenerate(struct questGraph *questGraph) {
    /* Notes:
    The start and dungeon entrance nodes of the Quest DAG are initially embedded directly in the graph via this algorithm:
    A starting or hub area node is created, representing the Quest DAG start.
    Four nodes, R0 through R3, are created representing regions that each contain a Quest DAG dungeon.
    R0-R3 are assigned a specific node type: region.
    These are linked to the starting hub via a specific edge type: exploration.
    The item requirements of the exploration edges are set to corresponding item dependencies from the Quest DAG.
    To ensure the paths can be embedded in a 2D space, dungeon area nodes are connected as follows:
        Select node R0. Connect it to two randomly chosen nodes R1-R3 (call these RA and RB).
        Connect RA and RB to the remaining dungeon node, RC. This ensures a quadrilateral with no diagonals.
        These edges have their appropriate state and associated expansion rule.
        The outer edges have any item requirements not shared by their connected DAG dungeons, to prevent path breaking.
    This creates a hub-and-wheel structure to the entire map.
    The final dungeon and region design is currently incomplete, and thus are omitted from this document.
    */
    // State
    uint8_t dungeonIndices[QUEST_GRAPH_DUNGEON_COUNT];
    uint8_t dungeonIndex;
    uint8_t dungeonSwapIndex;
    uint8_t dungeonSwap;
    // State: Managed Memory (must be freed on failure)
    struct traversalGraphNode *root = NULL;
    struct traversalGraphNode *start = NULL;
    struct traversalGraphNode *dungeonNode[QUEST_GRAPH_DUNGEON_COUNT];
    struct traversalGraphEdge *edge = NULL;
    struct priorityQueue *queue = NULL;
    // State: Unmanaged Memory
    struct priorityQueueEntry queueEntry;
    struct listNode *llEntryCurrent = NULL;
    struct listNode *llEntryNext = NULL;
    // Initialization 
    for(dungeonIndex = 0; dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT; dungeonIndex++) {
        dungeonNode[dungeonIndex] = NULL;
    }
    queue = malloc(sizeof(struct priorityQueue));
    if(NULL == queue) { goto failure;}
    priorityQueueInit(queue);
    // Shuffle dungeon locations (Fisher–Yates shuffle)
    for(dungeonIndex = 0; dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT; dungeonIndex++) {
        dungeonIndices[dungeonIndex] = dungeonIndex;
    }
    for(dungeonIndex = 0; dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT-1; dungeonIndex++) {
        dungeonSwapIndex = dungeonIndex + randomNext()%(QUEST_GRAPH_DUNGEON_COUNT-dungeonIndex);
        dungeonSwap = dungeonIndices[dungeonIndex];
        dungeonIndices[dungeonIndex] = dungeonIndices[dungeonSwapIndex];
        dungeonIndices[dungeonSwapIndex] = dungeonSwap;
    }
    // Allocate initial nodes
    start = malloc(sizeof(struct traversalGraphNode));
    if(NULL == start) { goto failure;}
    for(dungeonIndex = 0; dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT; dungeonIndex++) {
        dungeonNode[dungeonIndex] = malloc(sizeof(struct traversalGraphNode));
        if(NULL == dungeonNode[dungeonIndex]) { goto failure;}
        dungeonNode[dungeonIndex]->nodeType = TRAVERSAL_GRAPH_NODE_TYPE_DUNGEON_REGION;
        dungeonNode[dungeonIndex]->dungeon = dungeonIndices[dungeonIndex];
        dungeonNode[dungeonIndex]->dungeonDependencies = questGraphDungeonGetItemDependencies(questGraph, dungeonIndices[dungeonIndex]);
        dungeonNode[dungeonIndex]->edges = NULL;
    }
    // Add nodes to priority queue
    root = start;
    start = NULL;
    root->nodeType = TRAVERSAL_GRAPH_NODE_TYPE_START_REGION;
    root->dungeon = TRAVERSAL_GRAPH_DUNGEON_NONE;
    root->dungeonDependencies = TRAVERSAL_GRAPH_DEPENDENCIES_NONE;
    root->edges = NULL;
    if(!priorityQueuePush(queue, TRAVERSAL_GRAPH_PRIORITY_QUEUE_NODE, root, 0)) {
        goto failure;
    }
    for(dungeonIndex = 0; dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT; dungeonIndex++) {
        if(!priorityQueuePush(queue, TRAVERSAL_GRAPH_PRIORITY_QUEUE_NODE, dungeonNode[dungeonIndex], 0)) {
            goto failure;
        }
    }
    // Connect hub to dungeon nodes
    for(dungeonIndex = 0; dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT; dungeonIndex++) {
        edge = traversalGraphEdgeAdd(
            root,
            dungeonNode[dungeonIndex],
            TRAVERSAL_GRAPH_EDGE_TYPE_EXPLORATION,
            questGraphDungeonGetItemDependencies(questGraph, dungeonNode[dungeonIndex]->dungeon)
        );
        if(NULL == edge) { goto failure;}
        dungeonNode[dungeonIndex] = NULL;
        if(!priorityQueuePush(queue, TRAVERSAL_GRAPH_PRIORITY_QUEUE_EDGE, edge, 0)) {
            goto failure;
        }
    }
    // Connect outer edges of polygon
    llEntryCurrent = root->edges;
    for(dungeonIndex = 0; dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT; dungeonIndex++) {
        llEntryNext = llEntryCurrent->next;
        if(NULL == llEntryNext) { llEntryNext = root->edges;}
        edge = traversalGraphEdgeAdd(
            ((struct traversalGraphEdge *)llEntryCurrent->data)->end,
            ((struct traversalGraphEdge *)llEntryNext->data)->end,
            TRAVERSAL_GRAPH_EDGE_TYPE_INTERREGION_EXPLORATION,
            questGraphDungeonGetItemDependencies(questGraph, ((struct traversalGraphEdge *)llEntryCurrent->data)->end->dungeon)^questGraphDungeonGetItemDependencies(questGraph, ((struct traversalGraphEdge *)llEntryNext->data)->end->dungeon) // Don't you just love long lines?
        );
        if(NULL == edge) { goto failure;}
        if(!priorityQueuePush(queue, TRAVERSAL_GRAPH_PRIORITY_QUEUE_EDGE, edge, 0)) {
            goto failure;
        }
        llEntryCurrent = llEntryNext;
    }
    // Apply transformation rules
    while(priorityQueuePop(queue, &queueEntry)) {
        /* This is where the individual edge and node transformation rules
            would be applied on a per game basis. Though some rules, such
            as item gated backtracking, could be applied to most any game,
            for tailored results the individual games should write their
            own transformation rules specific to their intended gameplay.
        */
    }
    // Handle Success
    free(queue);
    return root;
    // Handle Failure
    failure:
    if(NULL != queue) { free(queue);}
    if(NULL != start) { free(start);}
    for(dungeonIndex = 0; dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT; dungeonIndex++) {
        if(NULL != dungeonNode[dungeonIndex]) { free(dungeonNode[dungeonIndex]);}
    }
    traversalGraphDestroy(root);
    return NULL;
}
void traversalGraphDestroy(struct traversalGraphNode *root) {
    /*
    Algorithm for freeing graph with cycles:
    While the root node has edges:
        Select the first edge, label it edgeRoot.
        If the edgeRoot's start and end nodes are the same:
            remove and free edgeRoot.
            Then continue.
        Label the other node "branch".
        For every edge in branch's edges list, label the edge edgeBranch:
            if either start or end point to branch, change to point to root.
            Add edgeBranch to root's edges list.
            (note that edges with the same start and end are allowed)
            (note that the linked list implementation does not add to list if the data is already contained)
        Free branch.
        (Do not free edgeRoot, allow it to become circular and freed by above case. Bugs otherwise.)
        Then continue.
    Free root.
    */
    // State: Unmanaged
    struct traversalGraphEdge *edgeRoot = NULL;
    struct traversalGraphEdge *edgeBranch = NULL;
    struct traversalGraphNode *branch = NULL;
    // Cancel out if graph is already empty
    if(NULL == root) { return;}
    // Collapse graph by iterating over the edges
    while(!listIsEmpty(&root->edges)) {
        edgeRoot = root->edges->data;
        // Simply remove root-loop edges
        if(edgeRoot->start == root && edgeRoot->end == root) {
            traversalGraphEdgeRemove(edgeRoot);
            continue;
        }
        // Merge destination node into root
        branch = edgeRoot->end;
        if(branch == root) {
            branch = edgeRoot->start;
        }
        while(NULL != branch->edges) {
            edgeBranch = branch->edges->data;
            if(edgeBranch->start == branch) {
                edgeBranch->start = root;
            }
            if(edgeBranch->end == branch) {
                edgeBranch->end = root;
            }
            listAdd(&root->edges, edgeBranch);
            listRemove(&branch->edges, edgeBranch);
        }
        free(branch);
    }
    // Free the root
    free(root);
}

//-- Public Implementation -----------------------
void traversalGraphPrint(struct traversalGraphNode *root) {
    // State
    struct listNode *nodes = NULL;
    struct listNode *queue = NULL;
    struct listNode *llNode = NULL;
    struct listNode *llEdge = NULL;
    struct traversalGraphNode *node = NULL;
    struct traversalGraphNode *neighbor = NULL;
    struct traversalGraphEdge *edge = NULL;
    uint32_t nodeIndex = 0;
    uint32_t neighborIndex = 0;
    // Initialize
    if(NULL == root) {
        printf("Traversal Graph: NULL\n");
        return;
    }
    listAdd(&nodes, root);
    listAdd(&queue, root);
    // Print Graph
    printf("\nTraversal Graph\n");
    printf("==============================\n");
    while(!listIsEmpty(&queue)) {
        node = queue->data;
        listRemove(&queue, node);
        // Find node index
        nodeIndex = 0;
        llNode = nodes;
        while(llNode->data != node) {
            llNode = llNode->next;
            nodeIndex++;
        }
        // Print node
        printf("\nNode N%u\n", nodeIndex);
        printf("  Type:         %u\n", (unsigned)node->nodeType);
        printf("  Dungeon:      ");
        if(node->dungeon == TRAVERSAL_GRAPH_DUNGEON_NONE) {
            printf("NONE\n");
        } else {
            printf("%u\n", (unsigned)node->dungeon);
        }
        printf("  Dependencies: %u\n", (unsigned)node->dungeonDependencies);
        printf("  Connections:\n");
        // Print edges
        llEdge = node->edges;
        while(NULL != llEdge) {
            edge = llEdge->data;
            neighbor = edge->start == node ? edge->end : edge->start;
            // Find or assign neighbor index
            neighborIndex = 0;
            llNode = nodes;
            while(NULL != llNode && llNode->data != neighbor) {
                llNode = llNode->next;
                neighborIndex++;
            }
            if(NULL == llNode) {
                if(NULL == listAdd(&nodes, neighbor)) { goto cleanup;}
                if(NULL == listAdd(&queue, neighbor)) { goto cleanup;}
            }
            // Print connection
            printf("    N%u -- Type: %u, Directed: %s, Dependencies: %u\n",
                neighborIndex,
                (unsigned)edge->edgeType,
                edge->directed ? "true" : "false",
                (unsigned)edge->dependencies
            );
            llEdge = llEdge->next;
        }
    }
    //-- Cleanup ----------------------------------
    cleanup:
    listEmpty(&nodes);
    listEmpty(&queue);
}


//== Priority Queue ============================================================

//-- Interface -----------------------------------
static void priorityQueueInit(struct priorityQueue *queue) {
    queue->size = 0;
}
static void priorityQueueSiftUp(struct priorityQueue *queue, uint8_t index) {
    while(0 < index) {
        uint8_t parent = (index - 1) / 2;
        if(queue->entries[index].priority <= queue->entries[parent].priority) {
            break;
        }
        struct priorityQueueEntry swap = queue->entries[index];
        queue->entries[index] = queue->entries[parent];
        queue->entries[parent] = swap;
        index = parent;
    }
}
static void priorityQueueSiftDown(struct priorityQueue *queue, uint8_t index) {
    while(true) {
        uint8_t left = index * 2 + 1;
        uint8_t right = index * 2 + 2;
        uint8_t highest = index;
        if(
            left < queue->size
            && queue->entries[left].priority > queue->entries[highest].priority
        ) { highest = left;}
        if(
            right < queue->size
            && queue->entries[right].priority > queue->entries[highest].priority
        ) { highest = right;}
        if(highest == index) { break;}
        struct priorityQueueEntry swap = queue->entries[index];
        queue->entries[index] = queue->entries[highest];
        queue->entries[highest] = swap;
        index = highest;
    }
}
static bool priorityQueuePush(
    struct priorityQueue *queue,
    enum priorityQueueObjectType type,
    void *object,
    uint8_t priority
) {
    if(NULL == queue || NULL == object) { return false;}
    if(TRAVERSAL_GRAPH_PRIORITY_QUEUE_CAPACITY <= queue->size) { return false;}
    struct priorityQueueEntry entry = {
        .priority = priority,
        .type = type
    };
    switch(type) {
        case TRAVERSAL_GRAPH_PRIORITY_QUEUE_NODE:
            entry.object.node = object;
            break;
        case TRAVERSAL_GRAPH_PRIORITY_QUEUE_EDGE:
            entry.object.edge = object;
            break;
        default:
            return false;
    }
    uint8_t index = queue->size++;
    queue->entries[index] = entry;
    priorityQueueSiftUp(queue, index);
    return true;
}
static bool priorityQueuePop(
    struct priorityQueue *queue,
    struct priorityQueueEntry *entry
) {
    if(0 == queue->size) { return false;}
    *entry = queue->entries[0];
    queue->size--;
    if(0 < queue->size) {
        queue->entries[0] = queue->entries[queue->size];
        priorityQueueSiftDown(queue, 0);
    }
    return true;
}
