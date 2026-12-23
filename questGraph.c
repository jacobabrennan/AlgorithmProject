


//== Quest DAG (Directed Acyclic Graph) ========================================

//-- Dependencies --------------------------------
#include "questGraph.h"
#include "seedManager.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

//-- Private Graph Operations --------------------
static inline void questGraphEdgeAdd(struct questGraph *graph, enum questGraphNode nodeRequirement, enum questGraphNode nodeTarget) {
    graph->edge[nodeTarget][nodeRequirement] = true;
}

//-- Public Graph Operations ---------------------
struct questGraph *questGraphGenerate() {
    struct questGraph *graph;
    enum questGraphNode dungeons[] = {
        QUEST_GRAPH_DUNGEON_1,
        QUEST_GRAPH_DUNGEON_2,
        QUEST_GRAPH_DUNGEON_3,
        QUEST_GRAPH_DUNGEON_4,
    };
    enum questGraphNode items[] = {
        QUEST_GRAPH_ITEM_1,
        QUEST_GRAPH_ITEM_2,
        QUEST_GRAPH_ITEM_3,
        QUEST_GRAPH_ITEM_4,
    };
    // Allocate Memory
    graph = malloc(sizeof(struct questGraph));
    if(NULL == graph) { return NULL;}
    // Initialize all edges in graph (to no connection)
    for(uint8_t location = 0; location < QUEST_GRAPH_NODE_COUNT; ++location) {
        for(uint8_t destination = 0; destination < QUEST_GRAPH_NODE_COUNT; ++destination) {
            graph->edge[destination][location] = false;
        }
    }
    // QUEST_GRAPH_END requires FINAL BOSS.
    questGraphEdgeAdd(graph, QUEST_GRAPH_BOSS_FINAL, QUEST_GRAPH_END);
    // FINAL BOSS requires FINAL DUNGEON.
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_FINAL, QUEST_GRAPH_BOSS_FINAL);
    // FINAL DUNGEON requires all four bosses.
    questGraphEdgeAdd(graph, QUEST_GRAPH_BOSS_1, QUEST_GRAPH_DUNGEON_FINAL);
    questGraphEdgeAdd(graph, QUEST_GRAPH_BOSS_2, QUEST_GRAPH_DUNGEON_FINAL);
    questGraphEdgeAdd(graph, QUEST_GRAPH_BOSS_3, QUEST_GRAPH_DUNGEON_FINAL);
    questGraphEdgeAdd(graph, QUEST_GRAPH_BOSS_4, QUEST_GRAPH_DUNGEON_FINAL);
    // Each boss requires its corresponding dungeon.
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_1, QUEST_GRAPH_BOSS_1);
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_2, QUEST_GRAPH_BOSS_2);
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_3, QUEST_GRAPH_BOSS_3);
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_4, QUEST_GRAPH_BOSS_4);
    // Each dungeon contains exactly one item.
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_1, QUEST_GRAPH_ITEM_1);
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_2, QUEST_GRAPH_ITEM_2);
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_3, QUEST_GRAPH_ITEM_3);
    questGraphEdgeAdd(graph, QUEST_GRAPH_DUNGEON_4, QUEST_GRAPH_ITEM_4);
    // Generate dependencies for each ordinary dungeon.
    for(uint8_t indexDungeon = 0; indexDungeon < QUEST_GRAPH_DUNGEON_COUNT; ++indexDungeon) {
        // A dungeon may require zero or more items available in lower indexed dungeons.
        bool hasDependency = false;
        for(uint8_t indexItem = 0; indexItem < indexDungeon; ++indexItem) {
            // Prefer more recent items.
            uint8_t oddsOfRequirement = (indexDungeon - indexItem) + 1;
            if(0 == randomNext()%oddsOfRequirement) {
                questGraphEdgeAdd(graph, items[indexItem], dungeons[indexDungeon]);
                hasDependency = true;
            }
        }
        // A dungeon with no item requirements depends on QUEST_GRAPH_START.
        // Note that DUNGEON_1 will never have item requirements, and thus will always depend on QUEST_GRAPH_START.
        if(!hasDependency) {
            questGraphEdgeAdd(graph, QUEST_GRAPH_START, dungeons[indexDungeon]);
        }
    }
    // Signal Success
    return graph;
}
void questGraphDestroy(struct questGraph *graph) {
    if(NULL != graph) { free(graph);}
}
uint8_t questGraphDungeonGetItemDependencies(
    const struct questGraph *graph,
    uint8_t dungeonIndex
) {
    assert(dungeonIndex < QUEST_GRAPH_DUNGEON_COUNT);
    enum questGraphNode node;
    switch(dungeonIndex) {
        case 0: node = QUEST_GRAPH_DUNGEON_1; break;
        case 1: node = QUEST_GRAPH_DUNGEON_2; break;
        case 2: node = QUEST_GRAPH_DUNGEON_3; break;
        case 3: node = QUEST_GRAPH_DUNGEON_4; break;
    }
    uint8_t itemDependencies = 0;
    if(graph->edge[node][QUEST_GRAPH_ITEM_1]) { itemDependencies |= QUEST_GRAPH_DEPEND_ITEM_1;}
    if(graph->edge[node][QUEST_GRAPH_ITEM_2]) { itemDependencies |= QUEST_GRAPH_DEPEND_ITEM_2;}
    if(graph->edge[node][QUEST_GRAPH_ITEM_3]) { itemDependencies |= QUEST_GRAPH_DEPEND_ITEM_3;}
    if(graph->edge[node][QUEST_GRAPH_ITEM_4]) { itemDependencies |= QUEST_GRAPH_DEPEND_ITEM_4;}
    return itemDependencies;
}
//
void questGraphPrint(const struct questGraph *questGraph) {
    const char *nodeName[QUEST_GRAPH_NODE_COUNT] = {
        "QUEST_GRAPH_END",
        "BOSS_FINAL",
        "DUNGEON_FINAL",
        "BOSS_4",
        "BOSS_3",
        "BOSS_2",
        "BOSS_1",
        "DUNGEON_4",
        "DUNGEON_3",
        "DUNGEON_2",
        "DUNGEON_1",
        "ITEM_4",
        "ITEM_3",
        "ITEM_2",
        "ITEM_1",
        "QUEST_GRAPH_START"
    };
    printf("Quest Graph:\n\n");
    for(uint8_t from = 0; from < QUEST_GRAPH_NODE_COUNT; ++from) {
        for(uint8_t to = 0; to < QUEST_GRAPH_NODE_COUNT; ++to) {
            if(questGraph->edge[to][from]) {
                printf("  %-14s -> %s\n", nodeName[to], nodeName[from]);
            }
        }
    }
}
