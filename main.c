#include <stdio.h>
#include <stdlib.h>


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


HeadNodes* initNodes() {
    HeadNodes* Nodes = (HeadNodes*) malloc(sizeof(HeadNodes));
    Nodes->first = NULL;
    return Nodes;
}
HeadEdges* initEdges() {
    HeadEdges* Edges = (HeadEdges*) malloc(sizeof(HeadEdges));
    Edges->first = NULL;
    return Edges;
}

void addNode(HeadNodes* Nodes) {
    netNode* tmp = (netNode*) malloc(sizeof(netNode));
    tmp->next = Nodes->first;
    tmp->value = 0.0; 
    Nodes->first = tmp;
}
void addEdge(HeadEdges* Edges, netNode* from, netNode* to) {
    edgeNode* tmp = (edgeNode*) malloc(sizeof(edgeNode));
    tmp->value = 0.0;  // vai ser random!!! 
    tmp->next = Edges->first;
    Edges->first = tmp;
    tmp->from = from;
    tmp->to = to;
}

neuroNet* initNetRandom(int inputDim, int outputDim, int layers, int layerDim) {
    neuroNet* tmpNet = (neuroNet*) malloc(sizeof(neuroNet));
    tmpNet->inputDim = inputDim;
    tmpNet->outputDim = outputDim;

    HeadNodes* Nodes = initNodes();
    HeadNodes* Inputs = initNodes();
    HeadNodes* Outputs = initNodes();
    HeadEdges* Edges = initEdges();
    tmpNet->Nodes = Nodes;
    tmpNet->Inputs = Inputs;
    tmpNet->Outputs = Outputs;
    tmpNet->Edges = Edges;

    for (int i=0;i<inputDim;i++) {
        addNode(Inputs);
    }

    for (int i=0;i<outputDim;i++) {
        addNode(Outputs);
    }

    netNode* tmpInput = Inputs->first;

    for (int j=0;j<layerDim;j++) {
        addNode(Nodes);
        for (int i=0;i<inputDim;i++) {
            addEdge(Edges,tmpInput,Nodes->first);
            tmpInput = tmpInput->next;
        }
    }

    netNode* tmpPreviousLayer = Nodes->first;

    for (int i=0;i<layers - 1;i++) {
        addNode(Nodes);
        for (int j=0;j<layerDim;j++) {
            addEdge(Edges,tmpPreviousLayer,Nodes->first);
            tmpPreviousLayer = tmpPreviousLayer->next;
        }
    }
    netNode* tmpOutput = Outputs->first;
    for (int j=0;j<layerDim;j++) {
        for (int i=0;i<inputDim;i++) {
            addEdge(Edges,tmpPreviousLayer,tmpOutput);
            tmpOutput = tmpOutput->next;
        }
    }
    return tmpNet;
}


//--------------------------------------------------------------------------------
int netCalc(headFloats input, neuroNet net); // Given a vector input, process it through the network gives the result
int netCalc(headFloats input, neuroNet net) {
    return 0;
}   

//--------------------------------------------------------------------------------

int main() {
    return 0;
}
