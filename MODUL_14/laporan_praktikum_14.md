# <h1 align="center">Laporan Praktikum Modul 1 - Codeblocks IDE & Pengenalan Bahas C++ (Bagian Pertama)</h1>

<p align="center">Akhsan Sabili - 109082500062</p>

## Dasar Teori

isi dengan penjelasan dasar teori disertai referensi jurnal (gunakan kurung siku [] untuk pernyataan yang mengambil refernsi dari jurnal).
contoh :
Linked list atau yang disebut juga senarai berantai adalah Salah satu bentuk struktur data yang berisi kumpulan data yang tersusun secara sekuensial, saling bersambungan, dinamis, dan terbatas[1]. Linked list terdiri dari sejumlah node atau simpul yang dihubungkan secara linier dengan bantuan pointer.

### A. ...<br/>

...

#### 1. ...

#### 2. ...

#### 3. ...

### B. ...<br/>

...

#### 1. ...

#### 2. ...

#### 3. ...

## Guided

### 1. graph.h

```C++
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
```

### 2. graph.cpp

```C++
#include "graph.h"
#include <iostream>

using namespace std;

void CreateGraph(Graph &G)
{
    G.first = NULL;
}

adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new elmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new elmEdge;
    edgeBaru->node = nodeTujuan;
    edgeBaru->next = NULL;
    return edgeBaru;
}

void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.first == NULL)
    {
        G.first = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.first;
        while (nodeBantu->next != NULL)
        {
            nodeBantu = nodeBantu->next;
        }
        nodeBantu->next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.first;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->next;
    }
    return NULL;
}

void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->next = node1->firstEdge;
        node1->firstEdge = Edge1;

        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->next = node2->firstEdge;
        node2->firstEdge = Edge2;

    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }

    void PrintinfoGraph(Graph G)
    {
        adrNode nodeBantu = G.first;
        while (nodeBantu != NULL)
        {
            cout << "Node: " << nodeBantu->info << " terhubung ke: ";
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                cout << edgeBantu->node->info << " ";
                edgeBantu = edgeBantu->next;
            }
            cout << endl;
            nodeBantu = nodeBantu->next;
        }
    }
}
```

### 3. main.cpp

```C++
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
```

Program ini mengimplementasikan graph menggunakan adjacency list. Program terdiri dari tiga file, yaitu graph.h untuk mendefinisikan struktur data dan deklarasi fungsi, graph.cpp untuk mengimplementasikan fungsi pengelolaan graph, serta main.cpp sebagai program utama. Pada program ini, terdapat enam node, yaitu A, B, C, D, E, dan F, yang dihubungkan melalui delapan edge. Fungsi InsertNode digunakan untuk menambahkan node, ConnectNodes untuk menghubungkan dua node, dan PrintInfoGraph untuk menampilkan hubungan antar-node dalam bentuk adjacency list.

## Unguided

### 1. (Buatlah ADT Graph tidak berarah file “graph.h”:)

#### graph.h

```C++
#ifndef GRAPH_H
#define GRAPH_H

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

adrNode FindNode(Graph G, infoGraph X);
void ResetVisited(Graph &G);

void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```

#### graph.cpp

```C++
#include <iostream>
#include <queue>
#include "graph.h"
using namespace std;

void CreateGraph(Graph &G) {
    G.first = NULL;
}

void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != NULL) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != NULL) {
        if (P->info == X) return P;
        P = P->Next;
    }
    return NULL;
}

void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) return;

    adrEdge E1 = new ElmEdge;
    E1->Node = N2;
    E1->Next = N1->firstEdge;
    N1->firstEdge = E1;

    adrEdge E2 = new ElmEdge;
    E2->Node = N1;
    E2->Next = N2->firstEdge;
    N2->firstEdge = E2;
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != NULL) {
        cout << P->info << " -> ";
        adrEdge E = P->firstEdge;
        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

static void DFS(adrNode N) {
    if (N == NULL) return;
    N->visited = 1;
    cout << N->info << " ";
    adrEdge E = N->firstEdge;
    while (E != NULL) {
        if (E->Node->visited == 0) {
            DFS(E->Node);
        }
        E = E->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    ResetVisited(G);
    DFS(N);
    cout << endl;
}

void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) return;
    ResetVisited(G);

    queue<adrNode> Q;
    N->visited = 1;
    Q.push(N);

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}
```

#### main.cpp

```C++
#include <iostream>
#include "graph.h"
using namespace std;

int main() {
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');
    InsertNode(G, 'G');
    InsertNode(G, 'H');

    adrNode A = FindNode(G, 'A');
    adrNode B = FindNode(G, 'B');
    adrNode C = FindNode(G, 'C');
    adrNode D = FindNode(G, 'D');
    adrNode E = FindNode(G, 'E');
    adrNode F = FindNode(G, 'F');
    adrNode Gn = FindNode(G, 'G');
    adrNode H = FindNode(G, 'H');

    ConnectNode(A, B);
    ConnectNode(A, C);
    ConnectNode(B, D);
    ConnectNode(B, E);
    ConnectNode(C, F);
    ConnectNode(C, Gn);
    ConnectNode(D, H);
    ConnectNode(E, H);
    ConnectNode(F, H);
    ConnectNode(Gn, H);

    cout << "=== Isi Graph (Adjacency List) ===" << endl;
    PrintInfoGraph(G);

    cout << endl << "=== Penelusuran DFS (mulai dari A) ===" << endl;
    PrintDFS(G, A);

    cout << endl << "=== Penelusuran BFS (mulai dari A) ===" << endl;
    PrintBFS(G, A);

    return 0;
}
```

### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided 1_1](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/(path folder menyimpan screenshot output)/(nama file screenshot output).png)

contoh :
![Screenshot Output Unguided 1_1](https://github.com/DhimazHafizh/2311102151_Muhammad-Dhimas-Hafizh-Fathurrahman/blob/main/Pertemuan1_Modul1/Output-Unguided1-1.png)

##### Output 2

![Screenshot Output Unguided 1_2](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/(path folder menyimpan screenshot output)/(nama file screenshot output).png)

Program diatas membuat graph tidak berarah dengan adjacency list berbasis linked list: tiap simpul menyimpan karakter, penanda visited, dan daftar tetangganya. InsertNode menambah simpul, ConnectNode menghubungkan dua simpul dengan sisi dua arah, dan PrintInfoGraph mencetak tiap simpul beserta tetangganya. PrintDFS menelusuri sedalam mungkin lewat rekursi, sedangkan PrintBFS menelusuri per lapis memakai queue. Di main, simpul A–H dibuat dan dihubungkan sesuai Gambar 14-14, lalu hasil DFS dan BFS dari A dicetak.


## Kesimpulan

...

## Referensi

[1] Triase. (2020). Diktat Edisi Revisi : STRUKTUR DATA. Medan: UNIVERSTAS ISLAM NEGERI SUMATERA UTARA MEDAN.
<br>[2] Indahyati, Uce., Rahmawati Yunianita. (2020). "BUKU AJAR ALGORITMA DAN PEMROGRAMAN DALAM BAHASA C++". Sidoarjo: Umsida Press. Diakses pada 10 Maret 2024 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>...