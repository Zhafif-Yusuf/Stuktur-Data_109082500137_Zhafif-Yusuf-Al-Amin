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