# <h1 align="center">Laporan Praktikum Modul 14 - GRAPH</h1>

<p align="center">Akhsan Sabili - 109082500062</p>

## Dasar Teori

### A. Graph<br/>

Graph merupakan salah satu struktur data nonlinier yang digunakan untuk menggambarkan hubungan antara sejumlah objek. Graph terdiri dari kumpulan simpul atau vertex dan sisi atau edge yang menghubungkan antarsimpul. Struktur data graph banyak digunakan untuk merepresentasikan jaringan komputer, sistem transportasi, dan hubungan antardata [1].

#### 1. Graph Tidak Berarah (Undirected Graph)

Graph tidak berarah merupakan jenis graph yang memiliki sisi tanpa arah tertentu. Hubungan antara dua simpul bersifat dua arah sehingga apabila simpul A terhubung dengan simpul B, maka simpul B juga terhubung dengan simpul A. Graph jenis ini dapat digunakan untuk menggambarkan hubungan yang bersifat timbal balik [2].

#### 2. Vertex dan Edge

Vertex merupakan elemen dasar graph yang digunakan untuk menyimpan informasi, sedangkan edge merupakan penghubung antara dua vertex. Jumlah edge yang terhubung dengan suatu vertex disebut derajat atau degree. Kedua komponen ini berperan penting dalam membentuk struktur dan hubungan antarsimpul pada graph [1].

#### 3. Adjacency List

Adjacency list merupakan metode representasi graph dengan menyimpan daftar simpul yang terhubung dengan setiap vertex. Representasi ini dapat diimplementasikan menggunakan linked list sehingga hubungan antarsimpul dapat dikelola secara dinamis. Adjacency list membutuhkan ruang penyimpanan sebesar O(V + E), dengan V sebagai jumlah vertex dan E sebagai jumlah edge [2].

### B. Algoritma penelusuran graph<br/>

#### 1. Depth First Search (DFS)

Depth First Search merupakan algoritma penelusuran graph yang bekerja dengan mengunjungi simpul sedalam mungkin sebelum kembali ke simpul sebelumnya untuk mencari jalur lain. Algoritma ini dapat diimplementasikan menggunakan rekursi atau stack. DFS menggunakan penanda visited untuk menghindari kunjungan berulang pada simpul yang sudah diproses [1].

#### 2. Breadth First Search (BFS)

Breadth First Search merupakan algoritma penelusuran graph yang mengunjungi simpul berdasarkan tingkat atau jarak dari simpul awal. Algoritma ini menggunakan struktur data queue dengan prinsip First In First Out (FIFO) untuk mengatur urutan kunjungan. BFS dapat digunakan untuk menemukan jalur terpendek berdasarkan jumlah sisi pada graph tidak berbobot [2].

#### 3. Implementasi Graph Menggunakan C++

Implementasi graph dalam bahasa C++ dapat dilakukan dengan menggunakan struktur data struct, pointer, dan linked list untuk menyimpan hubungan antarsimpul. Penggunaan pointer memungkinkan setiap simpul terhubung secara dinamis, sedangkan fungsi digunakan untuk mengelola proses penambahan simpul, penghubungan simpul, serta penelusuran menggunakan DFS dan BFS. Pendekatan ini mempermudah pengelolaan graph dan penerapan algoritma penelusuran [2].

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

![Screenshot Output Unguided 1_1](https://github.com/akhsansabili3370-design/109082500062_Akhsan-Sabili-STRUKTUR_DATA/blob/main/MODUL_14/screenshot/ss_1.png)


Program diatas membuat graph tidak berarah dengan adjacency list berbasis linked list: tiap simpul menyimpan karakter, penanda visited, dan daftar tetangganya. InsertNode menambah simpul, ConnectNode menghubungkan dua simpul dengan sisi dua arah, dan PrintInfoGraph mencetak tiap simpul beserta tetangganya. PrintDFS menelusuri sedalam mungkin lewat rekursi, sedangkan PrintBFS menelusuri per lapis memakai queue. Di main, simpul A–H dibuat dan dihubungkan sesuai Gambar 14-14, lalu hasil DFS dan BFS dari A dicetak.


## Kesimpulan

Berdasarkan praktikum modul 14 ini, dapat disimpulkan bahwa struktur data graph dapat diimplementasikan menggunakan adjacency list berbasis linked list untuk merepresentasikan hubungan antarsimpul secara dinamis. Pada bagian guided, graph dibentuk menggunakan enam simpul dengan delapan sisi, sedangkan pada bagian unguided digunakan delapan simpul yang saling terhubung untuk menerapkan algoritma DFS dan BFS. Algoritma DFS melakukan penelusuran secara mendalam menggunakan rekursi, sementara BFS melakukan penelusuran berdasarkan tingkat menggunakan queue. Penggunaan penanda visited membantu mencegah kunjungan berulang pada simpul yang telah diproses.

## Referensi
[1] T. H. Cormen, C. E. Leiserson, R. L. Rivest, dan C. Stein, Introduction to Algorithms, 4th ed. Cambridge, MA: MIT Press, 2022.

<br>[2] R. Sedgewick dan K. Wayne, Algorithms, 4th ed. Boston, MA: Addison-Wesley Professional, 2011.
