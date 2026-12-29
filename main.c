#include <stdio.h>
#include <stdlib.h>
#include <time.h>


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

void addNode(HeadNodes* Nodes, float value) {
    netNode* tmp = (netNode*) malloc(sizeof(netNode));
    tmp->next = Nodes->first;
    tmp->value = value; 
    Nodes->first = tmp;
}
void addEdge(HeadEdges* Edges, netNode* from, netNode* to) {
    edgeNode* tmp = (edgeNode*) malloc(sizeof(edgeNode));
    tmp->value = ((double)rand() / RAND_MAX) / 50;  // vai ser random!!! 
    tmp->next = Edges->first;
    Edges->first = tmp;
    tmp->from = from;
    tmp->to = to;
}

void addEdgeValue(HeadEdges* Edges, netNode* from, netNode* to, float value) {
    edgeNode* tmp = (edgeNode*) malloc(sizeof(edgeNode));
    tmp->value = value; 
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
        addNode(Inputs,0.0);
    }

    for (int i=0;i<outputDim;i++) {
        addNode(Outputs,0.0);
    }


    for (int j=0;j<layerDim;j++) {
        netNode* tmpInput = Inputs->first;
        addNode(Nodes,0.0);
        for (int i=0;i<inputDim;i++) {
            addEdge(Edges,tmpInput,Nodes->first);
            tmpInput = tmpInput->next;
        }
    }

    netNode* tmpPreviousLayer = Nodes->first;
    for (int i=0;i<layers - 1;i++) {
        tmpPreviousLayer = Nodes->first;
        netNode* tmpPreviousLayer2 = Nodes->first;
        for (int k=0;k<layerDim;k++) {
            addNode(Nodes,0.0);
            for (int j=0;j<layerDim;j++) {
                addEdge(Edges,tmpPreviousLayer,Nodes->first);
                tmpPreviousLayer = tmpPreviousLayer->next;
            }
            tmpPreviousLayer = tmpPreviousLayer2;
        }
    }
    netNode* tmpOutput = Outputs->first;
    for (int j=0;j<layerDim;j++) {
        for (int i=0;i<outputDim;i++) {
            addEdge(Edges,tmpPreviousLayer,tmpOutput);
            tmpOutput = tmpOutput->next;
        }
        tmpPreviousLayer = tmpPreviousLayer->next; 
        tmpOutput = Outputs->first;
    }
    return tmpNet;
}

void netEdgePrinter(neuroNet* net) {
    edgeNode* first = net->Edges->first;    
    printf("Edges:\n");
    while(first) {
        printf("%f\n",first->value);
        first = first->next;
    }
}

void killHeadNodes(HeadNodes* head) {
    netNode* tmp = head->first;
    netNode* tmp2;
    while (tmp) {
        tmp2 = tmp->next;
        free(tmp);
        tmp = tmp2;
    }
    free(head);
}
void killHeadEdges(HeadEdges* head) {
    edgeNode* tmp = head->first;
    edgeNode* tmp2;
    while (tmp) {
        tmp2 = tmp->next;
        free(tmp);
        tmp = tmp2;
    }
    free(head);
}
void netKill(neuroNet* net) {
    killHeadNodes(net->Nodes);
    killHeadNodes(net->Inputs);
    killHeadNodes(net->Outputs);
    killHeadEdges(net->Edges);
    free(net);
}


// allocates memory!
HeadEdges* invertEdgeHead(HeadEdges* Head) {
    HeadEdges* ret = initEdges(); 
    edgeNode* tmp = Head->first;
    while (tmp) {
        addEdgeValue(ret, tmp->from, tmp->to, tmp->value);
        tmp = tmp->next;
    }
    return ret;
}

//----------------------------------------------------
// Given a vector input, process it through the network
// returns the output list
// neuroNet-> inputDim must be equal to input length
//
// This approach will be withouth matrices
//
// Does'nt allocate new memory.
HeadNodes* netCalc(HeadNodes* Input, neuroNet *net) {
    netNode* tmpNode = Input->first;
    netNode* tmpNetInputNode = net->Inputs->first;
    for (int i=0;i<net->inputDim;i++) {
        tmpNetInputNode->value = tmpNode->value;
        tmpNetInputNode = tmpNetInputNode->next;
        tmpNode = tmpNode->next;
    }
    HeadEdges* Inverted = invertEdgeHead(net->Edges);
    edgeNode* tmpEdge = Inverted->first;
    while (tmpEdge) {
        tmpEdge->to->value = tmpEdge->to->value + (tmpEdge->from->value * tmpEdge->value);
        tmpEdge = tmpEdge->next;
    }
    killHeadEdges(Inverted);
    return net->Outputs;
}

void printHeadNodes(HeadNodes* Outputs) {
    netNode* tmp = Outputs->first;
    while (tmp) {
        printf("%f\n",tmp->value);
        tmp = tmp->next;
    }
}

void netNodePrinter(neuroNet* net) {
    printf("Input values:\n");
    printHeadNodes(net->Inputs);
    printf("\nNode values:\n");
    printHeadNodes(net->Nodes);
    printf("\nOutput values:\n");
    printHeadNodes(net->Outputs);
}




//--------------------------------------------------------------------------------

int main() {
    srand(time(NULL));
    neuroNet* this = initNetRandom(2,2,100,100);
    //netEdgePrinter(this);
    
    HeadNodes *inputs = initNodes();
    addNode(inputs,1.0);
    addNode(inputs,3.0);

    HeadNodes *output = netCalc(inputs,this);

    printf("\n Inputs:\n");
    printHeadNodes(inputs);
    printf("\n Outputs:\n");
    printHeadNodes(output);

  //printf("\n\n");
  //netNodePrinter(this);

    killHeadNodes(inputs);
    netKill(this);
    return 0;
}
