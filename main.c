

//== Demonstration =============================================================

//-- Dependencies --------------------------------
#include <stdio.h>
#include <stdint.h>
#include "./seedManager.h"
#include "./questGraph.h"
#include "./traversalGraph.h"
void demonstratePRNG();
void demonstrateDAG();
void demonstrateTraversalGraph();

//-- Program Entry Point -------------------------
int main(void) {
    demonstrateDAG();
    printf("\n\n");
    demonstrateTraversalGraph();
}

//-- Demonstrations ------------------------------
void demonstratePRNG() {
    randomSeedTime();
    for(int i = 0; i < 20; ++i) {
        printf("%u\n", randomNext());
    }
}
void demonstrateDAG() {
    // Initialize random number generator
    uint32_t seed = 12345;
    randomSeed(seed);
    // Generate Quest DAG
    struct questGraph *questGraph = questGraphGenerate();
    // Display generated graph
    printf("Quest DAG Demonstration\n");
    printf("Seed: %u\n\n", seed);
    questGraphPrint(questGraph);
    // Display dungeon dependencies
    printf("\nDungeon Item Dependencies:\n");
    for(uint8_t dungeon = 0; dungeon < QUEST_GRAPH_DUNGEON_COUNT; ++dungeon) {
        printf("Dungeon %u: ", dungeon + 1);
        uint8_t dependencies = questGraphDungeonGetItemDependencies(questGraph, dungeon);
        if(0 == dependencies) {
            printf("None");
        } else {
            for(uint8_t item = 0; item < QUEST_GRAPH_DUNGEON_COUNT; ++item) {
                if(dependencies & (1 << item)) {
                    printf("Item %u ", item + 1);
                }
            }
        }
        printf("\n");
    }
}
void demonstrateTraversalGraph(void) {
    // Initialize random number generator
    uint32_t seed = 12345;
    randomSeed(seed);
    // Generate Quest DAG
    struct questGraph *questGraph = questGraphGenerate();
    // Generate Traversal Graph
    struct traversalGraphNode *traversalGraph = traversalGraphGenerate(questGraph);
    // Display generated graph
    printf("Traversal Graph Demonstration\n");
    printf("Seed: %u\n", seed);
    if(NULL == traversalGraph) {
        printf("Traversal graph generation failed.\n");
        return;
    }
    traversalGraphPrint(traversalGraph);
    // Clean up
    traversalGraphDestroy(traversalGraph);
}
