#ifndef HEADERS_H
#define HEADERS_H

typedef struct netNode{
    float value;
    struct netNode *next;
} netNode;

typedef struct edgeNode{
    float value;
    struct edgeNode *next;
    netNode* from;
    netNode* to;
} edgeNode;

typedef struct {
    netNode* first;
} HeadNodes;

typedef struct {
    edgeNode *first;
} HeadEdges;

typedef struct {
    int inputDim;
    int outputDim;
    HeadNodes* Nodes;
    HeadNodes* Inputs;
    HeadNodes* Outputs;
    HeadEdges* Edges;
} neuroNet;

HeadNodes* initNodes();
HeadEdges* initEdges();
void addNode(HeadNodes* Nodes, float value);
void addEdge(HeadEdges* Edges, netNode* from, netNode* to);
void addEdgeValue(HeadEdges* Edges, netNode* from, netNode* to, float value);
neuroNet* initNetRandom(int inputDim, int outputDim, int layers, int layerDim);
void netEdgePrinter(neuroNet* net);
void killHeadNodes(HeadNodes* head);
void killHeadEdges(HeadEdges* head);
void netKill(neuroNet* net);
HeadEdges* invertEdgeHead(HeadEdges* Head);
HeadNodes* netCalc(HeadNodes* Input, neuroNet *net);
void printHeadNodes(HeadNodes* Outputs);
void netNodePrinter(neuroNet* net);


#endif
