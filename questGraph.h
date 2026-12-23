

//== Quest DAG (Directed Acyclic Graph) ========================================

//-- Include Guard -------------------------------
#pragma once

//-- Dependencies --------------------------------
#include <stdbool.h>
#include <stdint.h>

//-- Constants (nonconfigurable) -----------------
#define QUEST_GRAPH_NODE_COUNT 16
#define QUEST_GRAPH_DUNGEON_COUNT 4
    // The current implementation is tightly coupled to a value of 4
#define QUEST_GRAPH_DEPEND_ITEM_1 0b0001
#define QUEST_GRAPH_DEPEND_ITEM_2 0b0010
#define QUEST_GRAPH_DEPEND_ITEM_3 0b0100
#define QUEST_GRAPH_DEPEND_ITEM_4 0b1000

//-- Data ----------------------------------------
enum questGraphNode {
    QUEST_GRAPH_END,
    QUEST_GRAPH_BOSS_FINAL,
    QUEST_GRAPH_DUNGEON_FINAL,
    QUEST_GRAPH_BOSS_4,
    QUEST_GRAPH_BOSS_3,
    QUEST_GRAPH_BOSS_2,
    QUEST_GRAPH_BOSS_1,
    QUEST_GRAPH_DUNGEON_4,
    QUEST_GRAPH_DUNGEON_3,
    QUEST_GRAPH_DUNGEON_2,
    QUEST_GRAPH_DUNGEON_1,
    QUEST_GRAPH_ITEM_4,
    QUEST_GRAPH_ITEM_3,
    QUEST_GRAPH_ITEM_2,
    QUEST_GRAPH_ITEM_1,
    QUEST_GRAPH_START,
};
struct questGraph {
    bool edge[QUEST_GRAPH_NODE_COUNT][QUEST_GRAPH_NODE_COUNT]; // edge[destination][dependency]
};

//-- Graph Operations ----------------------------
struct questGraph *questGraphGenerate();
void questGraphDestroy(struct questGraph *graph);
uint8_t questGraphDungeonGetItemDependencies(
    const struct questGraph *graph,
    uint8_t dungeonIndex
);
//
void questGraphPrint(const struct questGraph *questGraph);
