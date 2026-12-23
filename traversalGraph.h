

//== Traversal Graph ===========================================================

/*-- Notes ---------------------------------------
The traversal graph describes how the player will move through the game world to accomplish game goals.
The graph begins as a description of a possibility space, and proceeds by transformations to a concrete possibility.
Nodes represent locations, and edges represent the player experience of travelling between those locations.
Edges contain zero or more item requirements, and may be one way or bidirectional.
Nodes and edges have types, and each type is associated with a transformation.
Transformations can take several forms (this list leaves open the possibility of future additions):
    Refinement: A general type may become a more specific type chosen randomly from a weighted list.
    Complication: A singular object may be broken down into further nodes and edges.
    Finalization: An object may become finalized when there are no remaining legal transformations.
Transformations must be designed such that they preserve the dependencies described by the Quest DAG.
    Edge Refinement must maintain exact item requirements.
    Edge Complication cannot introduce new paths with weaker item requirements than the original path.    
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
The initial graph is then expanded by iteratively applying transformations to the edges and to the locations.
The expansions are done in a hierarchical and priority driven process of iteration.
    This process is neither strictly breadth nor depth first.
Once no further transformations are possible the traversal graph is in its finalized state.
*/

//-- Include Guard -------------------------------
#pragma once

//-- Dependencies --------------------------------
#include <stdbool.h>
#include <stdint.h>
struct questGraph;

//-- Constants -----------------------------------
#define TRAVERSAL_GRAPH_DEPENDENCIES_NONE 0
#define TRAVERSAL_GRAPH_DUNGEON_NONE QUEST_GRAPH_DUNGEON_COUNT
    // See note on traversalGraphNode.dungeon

//-- Data ----------------------------------------
enum traversalGraphNodeType {
    TRAVERSAL_GRAPH_NODE_TYPE_START_REGION,
    TRAVERSAL_GRAPH_NODE_TYPE_DUNGEON_REGION,
    TRAVERSAL_GRAPH_NODE_TYPE_EXPLORATION
};
enum traversalGraphEdgeType {
    TRAVERSAL_GRAPH_EDGE_TYPE_EXPLORATION,
    TRAVERSAL_GRAPH_EDGE_TYPE_INTERREGION_EXPLORATION,
};
struct traversalGraphNode {
    enum traversalGraphNodeType nodeType;
    uint8_t dungeon; // Note that storage size must be able to hold QUEST_GRAPH_DUNGEON_COUNT+1
    uint8_t dungeonDependencies;
    struct listNode *edges;
};
struct traversalGraphEdge {
    enum traversalGraphEdgeType edgeType;
    uint8_t dependencies;
    bool directed; // A directed edge has dependencies in the direction of start -> end.
    struct traversalGraphNode *start;
    struct traversalGraphNode *end;
};

//-- Implementation ------------------------------
struct traversalGraphNode *traversalGraphGenerate(struct questGraph *questGraph);
void traversalGraphDestroy(struct traversalGraphNode *self);
void traversalGraphTransform(struct traversalGraphNode *self);
void traversalGraphNodeTransform(struct traversalGraphNode *self);
    // Note: Without a separate graph object, node transformation MUST NOT destroy root node.
void traversalGraphEdgeTransform(struct traversalGraphEdge *self);
void traversalGraphPrint(struct traversalGraphNode *root);
