#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct Elmedge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrNode next;
    adrEdge firstEdge;
};

struct Elmedge {
    adrNode Node;
    adrEdge next;
};

struct Graph {
    adrNode First;
};

void createGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void insertNode(Graph &G, infoGraph data);
adrNode findNode(Graph G, infoGraph data);
void ConnectNodes(Graph &G, infoGraph info1, infoGraph info2);
void PrintInfoGraph(Graph G);

void DisconnectNodes(adrNode node1, adrNode node2);
void DeleteNode(Graph &G, infoGraph X);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph startInfo);
void PrintDFS(Graph G, infoGraph startInfo);

#endif