#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "headers.h"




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
