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