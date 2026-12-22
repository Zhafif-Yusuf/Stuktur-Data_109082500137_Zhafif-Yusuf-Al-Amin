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
