# **Laporan Praktikum MODUL 13 - MULTI LINKED LIST**

# 

Zhafif Yusuf Al Amin \- 109082500137
## Dasar Teori

### A. Konsep Dasar Graph
#### 1. Definisi Graph
Graph adalah struktur data non-linier yang terdiri dari kumpulan node (vertex) dan kumpulan edge (sisi) yang menghubungkan node-node tersebut. Berbeda dengan tree yang bersifat hierarkis dan tidak boleh membentuk siklus, pada graph setiap node boleh terhubung ke node mana pun sehingga cocok untuk menggambarkan relasi yang kompleks, misalnya jaringan jalan, jaringan komputer, atau hubungan antar teman.

#### 2. Graph Berarah dan Tidak Berarah
Pada graph berarah (directed graph), edge memiliki arah sehingga hubungan A ke B tidak otomatis berarti B ke A. Pada graph tidak berarah (undirected graph), edge berlaku dua arah sehingga jika A terhubung ke B maka B juga terhubung ke A. Pada praktikum ini, Guided memakai graph berarah, sedangkan Unguided memakai graph tidak berarah.

#### 3. Representasi Graph dengan Adjacency List
Graph dapat direpresentasikan dengan adjacency matrix (matriks) atau adjacency list (daftar ketetanggaan). Pada praktikum ini dipakai adjacency list berbasis linked list, yaitu graph menyimpan list node, dan setiap node menyimpan list edge yang berisi node-node tujuannya. Node (ElmNode) berisi info, penanda visited, pointer firstEdge, dan pointer Next. Edge (ElmEdge) berisi pointer ke node tujuan dan pointer Next. Representasi ini hemat memori karena hanya menyimpan hubungan yang benar-benar ada.

### B. Operasi Dasar pada Graph
#### 1.  Inisialisasi dan Alokasi
Fungsi CreateGraph membuat graph kosong dengan mengisi pointer first dengan NULL. Node dan edge dibuat secara dinamis dengan operator new pada fungsi alokasi (AlokasiNode atau AllocateNode, dan AlokasiEdge atau AllocateEdge).

#### 2. Penambahan Node dan Edge
InsertNode menambahkan node baru di akhir list node. FindNode menelusuri list node untuk mencari node berdasarkan info. ConnectNode menghubungkan dua node dengan menambahkan edge dari node asal ke node tujuan. Pada graph tidak berarah, edge ditambahkan dua kali, yaitu dari N1 ke N2 dan dari N2 ke N1.

#### 3. Penghapusan Node dan Edge
DisconnectNode menghapus edge antara dua node. DeleteNode menghapus sebuah node dari graph, dan sebelum node dihapus, semua edge dari node lain yang menuju ke node tersebut harus dihapus terlebih dahulu agar tidak ada pointer yang menunjuk ke memori yang sudah dibebaskan.

#### 4. Penelusuran Graph (Traversal)
Traversal mengunjungi seluruh node yang dapat dijangkau dari node awal. Karena graph boleh memiliki siklus, setiap node diberi penanda visited agar tidak dikunjungi berulang, dan ResetVisited dipanggil sebelum traversal untuk mengosongkan penanda tersebut. Ada dua jenis traversal:
• BFS (Breadth First Search): menelusuri node level demi level, mulai dari tetangga terdekat. Memakai struktur data queue (antrian).
• DFS (Depth First Search): menelusuri satu cabang sedalam mungkin sebelum kembali dan mencoba cabang lain. Memakai struktur data stack atau rekursi.

## Guided 1

### 1. Queue

source code Guided 1
graph.h
```
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmNode *adrEdge;

struct ElmNode
{
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge
{
    adrNode Node;
    adrEdge Next;
};

struct Graph
{
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void PrintInfoGraph(Graph G);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph x);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph Startinfo);
void PrintDFS(Graph G, infoGraph Startinfo);

#endif
```
graph.cpp
```
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>

using namespace std;

void CreateGraph(Graph &G)
{
    G.First = NULL;
}

adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0;
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    ElmEdge *edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return reinterpret_cast<adrEdge>(edgeBaru);
}

void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;    
}

void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(nodeBantu->firstEdge);
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " ";
            edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

void ConnectNode(Graph &G, infoGraph data1, infoGraph data2)
{
    adrNode node1 = FindNode(G, data1);
    adrNode node2 = FindNode(G, data2);
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBaru = AlokasiEdge(node2);
        if (node1->firstEdge == NULL)
        {
            node1->firstEdge = reinterpret_cast<adrEdge>(edgeBaru);
        }
        else
        {
            ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(node1->firstEdge);
            while (edgeBantu->Next != NULL)
            {
                edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
            }
            edgeBantu->Next = reinterpret_cast<adrEdge>(edgeBaru);
        }
    }
}

void ResetVisited(Graph &G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        nodeBantu->visited = 0;
        nodeBantu = nodeBantu->Next;
    }
}

void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(node1->firstEdge);
        ElmEdge *prevEdge = NULL;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node == node2)
            {
                if (prevEdge == NULL)
                {
                    node1->firstEdge = edgeBantu->Next;
                }
                else
                {
                    prevEdge->Next = edgeBantu->Next;
                }
                delete edgeBantu;
                break;
            }
            prevEdge = edgeBantu;
            edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
        }
    }
}

void DeleteNode(Graph &G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    adrNode prevNode = NULL;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            if (prevNode == NULL)
            {
            G.First = nodeBantu->Next;
            }
            else
            {
            prevNode->Next = nodeBantu->Next;
            }
            adrNode nodeToDisconnect = G.First;
            while (nodeToDisconnect != NULL)
            {
            DisconnectNode(nodeToDisconnect, nodeBantu);
            nodeToDisconnect = nodeToDisconnect->Next;
            }
            delete nodeBantu;
            break;
        }
        prevNode = nodeBantu;
        nodeBantu = nodeBantu->Next;
    }
}

void PrintBFS(Graph G, infoGraph startData)
{
    adrNode startNode = FindNode(G, startData);
    if (startNode == NULL)
    {
        cout << "Node " << startData << " tidak ditemukan dalam graf." << endl;
        return;
    }

    ResetVisited(G);

    cout << "BFS Traversal mulai dari node " << startData << ": ";
    queue<adrNode> q;
    q.push(startNode);
    startNode->visited = 1;

    while (!q.empty())
    {
        adrNode currentNode = q.front();
        q.pop();
        cout << currentNode->info << " ";

        ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(currentNode->firstEdge);
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                q.push(edgeBantu->Node);
            }
            edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
        }
    }
    cout << endl;
}

void PrintDFS(Graph G, infoGraph Startinfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, Startinfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;
    Stak.push(StartNode);
    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            ElmEdge *edgeBantu = reinterpret_cast<ElmEdge *>(nodeBantu->firstEdge);
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = reinterpret_cast<ElmEdge *>(edgeBantu->Next);
            }
        }
    }
    cout << endl;
}

```
main.cpp
```
#include "graph.h"
#include <iostream>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus: " << endl;
    }
    else
    {
        cout << "Node E tidak berhasil dihapus: " << endl;
    }
    cout << endl;

    cout << "=== REEPRESENTASI ADJAENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}


```
Sebuah program yang dimana graph berarah dibuat dengan representasi adjacency list, yaitu enam node (A sampai F) yang dihubungkan dengan ConnectNode, di mana A ke B berarti hanya A yang menunjuk ke B. Setelah representasi ditampilkan dengan PrintInfoGraph, program menjalankan dua traversal dari node A. BFS memakai queue sehingga node dikunjungi level demi level (A B D C E F), sedangkan DFS memakai stack sehingga node yang terakhir dimasukkan ke stack dikunjungi lebih dulu (A - D - C - F - E - B). Setelah itu node E dihapus dengan DeleteNode, yang juga menghapus semua edge yang menuju E, sehingga pada tampilan akhir E tidak lagi muncul dan hasil traversal menjadi A B D C F untuk BFS dan A - D - C - F - B untuk DFS.


## Unguided

### 1\.

source code unguided 1
graph.h
```
// Zhafif Yusuf Al Amin // 109082500137
#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>

typedef char infoGraph;
typedef struct ElmNode* adrNode;
typedef struct ElmEdge* adrEdge;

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
adrNode AllocateNode(infoGraph X);
adrEdge AllocateEdge(adrNode N);
void InsertNode(Graph &G, infoGraph X);
adrNode FindNode(Graph G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintDFS(Graph G, adrNode N);
void PrintBFS(Graph G, adrNode N);

#endif
```
graph.cpp
```
// Zhafif Yusuf Al Amin // 109082500137
#include "graph.h"
#include <queue>

using namespace std;

void CreateGraph(Graph &G) {
    G.first = nullptr;
}

adrNode AllocateNode(infoGraph X) {
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = nullptr;
    P->Next = nullptr;
    return P;
}

adrEdge AllocateEdge(adrNode N) {
    adrEdge E = new ElmEdge;
    E->Node = N;
    E->Next = nullptr;
    return E;
}

void InsertNode(Graph &G, infoGraph X) {
    if (FindNode(G, X) != nullptr) return; 

    adrNode P = AllocateNode(X);
    if (G.first == nullptr) {
        G.first = P;
    } else {
        adrNode Q = G.first;
        while (Q->Next != nullptr) {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;
    while (P != nullptr) {
        if (P->info == X) return P;
        P = P->Next;
    }
    return nullptr;
}

static bool HasEdge(adrNode From, adrNode To) {
    adrEdge E = From->firstEdge;
    while (E != nullptr) {
        if (E->Node == To) return true;
        E = E->Next;
    }
    return false;
}
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == nullptr || N2 == nullptr) return;

    if (!HasEdge(N1, N2)) {
        adrEdge E1 = AllocateEdge(N2);
        E1->Next = N1->firstEdge;
        N1->firstEdge = E1;
    }

    if (!HasEdge(N2, N1)) {
        adrEdge E2 = AllocateEdge(N1);
        E2->Next = N2->firstEdge;
        N2->firstEdge = E2;
    }
}

void PrintInfoGraph(Graph G) {
    adrNode P = G.first;
    while (P != nullptr) {
        cout << P->info << " -> ";
        adrEdge E = P->firstEdge;
        while (E != nullptr) {
            cout << E->Node->info;
            if (E->Next != nullptr) cout << ", ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}

void ResetVisited(Graph &G) {
    adrNode P = G.first;
    while (P != nullptr) {
        P->visited = 0;
        P = P->Next;
    }
}

void PrintDFS(Graph G, adrNode N) {
    (void)G;
    if (N == nullptr) return;

    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != nullptr) {
        if (E->Node->visited == 0) {
            PrintDFS(G, E->Node);
        }
        E = E->Next;
    }
}

void PrintBFS(Graph G, adrNode N) {
    (void)G;
    if (N == nullptr) return;

    queue<adrNode> q;
    N->visited = 1;
    q.push(N);

    while (!q.empty()) {
        adrNode curr = q.front();
        q.pop();

        cout << curr->info << " ";

        adrEdge E = curr->firstEdge;
        while (E != nullptr) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                q.push(E->Node);
            }
            E = E->Next;
        }
    }
}
```
main.cpp
```
// Zhafif Yusuf Al Amin // 109082500137
#include "graph.h"
#include <iostream>

using namespace std;

int main() {
    cout << "Zhafif Yusuf Al Amin" << endl;
    cout << "109082500137" << endl;

    Graph G;
    CreateGraph(G);

    char nodes[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (char c : nodes) {
        InsertNode(G, c);
    }
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "\nAdjacency List Graph:" << endl;
    PrintInfoGraph(G);

    adrNode start = FindNode(G, 'A');

    ResetVisited(G);
    cout << "\nDFS mulai dari A: ";
    PrintDFS(G, start);
    cout << endl;

    ResetVisited(G);
    cout << "BFS mulai dari A: ";
    PrintBFS(G, start);
    cout << endl;

    return 0;
}
```
### Output Unguided 1 :

##### Output 1

![Screenshot Output Unguided 1_1](https://raw.githubusercontent.com/Zhafif-Yusuf/Stuktur-Data_109082500137_Zhafif-Yusuf-Al-Amin/main/Modul%2014/output/OutputSoal1.png)

Program ini membuat graph tidak berarah dengan delapan node (A sampai H) dan sepuluh edge. ConnectNode menambahkan edge dua arah dan mengecek dengan HasEdge agar tidak ada edge ganda. Karena edge baru disisipkan di depan list edge, tetangga tiap node tampil dalam urutan terbalik dari urutan penyambungannya (misalnya A -> C, B). PrintDFS memakai rekursi, sehingga dari A program masuk ke C, lalu G, H, F, E, B, dan terakhir D (A C G H F E B D). PrintBFS memakai queue sehingga node dikunjungi level demi level, yaitu A, lalu tetangganya C dan B, lalu G, F, E, D, dan terakhir H (A C B G F E D H).


## Kesimpulan 
Dari praktikum Modul 14, dipahami bahwa graph adalah struktur data non-linier yang terdiri dari node dan edge, dan dapat berupa graph berarah maupun tidak berarah. Lewat representasi adjacency list berbasis linked list, dipelajari cara menambah node, menghubungkan node dengan edge, mencari node, serta menghapus node beserta edge yang menuju ke node tersebut. Dipelajari juga dua cara menelusuri graph, yaitu BFS yang memakai queue dan menelusuri level demi level, serta DFS yang memakai stack atau rekursi dan menelusuri satu cabang sedalam mungkin. Yang paling penting, penanda visited harus di-reset sebelum setiap traversal agar node tidak dikunjungi berulang dan tidak terjadi perulangan tak terbatas pada graph yang memiliki siklus.

## Referensi 
Laboratorium Informatika Telkom University. (2026). Modul 14 Praktikum Struktur Data: Graph. Bandung: Fakultas Informatika Telkom University.

Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). Introduction to Algorithms (3rd ed.). MIT Press.

Stroustrup, B. (2013). The C++ Programming Language (4th ed.). Addison-Wesley.