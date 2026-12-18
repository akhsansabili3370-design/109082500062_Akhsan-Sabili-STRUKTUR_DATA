#include "graph.h"
#include <iostream>
using namespace std;

int main(){
    Graph G;
    createGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    ConnectNodes(G, 'A', 'B');
    ConnectNodes(G, 'A', 'D');
    ConnectNodes(G, 'B', 'C');
    ConnectNodes(G, 'D', 'C');
    ConnectNodes(G, 'B', 'E');
    ConnectNodes(G, 'C', 'E');
    ConnectNodes(G, 'C', 'F');
    ConnectNodes(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;
    return 0;
}