#include <iostream>
#include "bstree.h"

using namespace std;

int main()
{
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    

    
    cout << "\n=== Soal 3 ===" << endl;
    address tree = Nil;
    insertNode(tree, 6);
    insertNode(tree, 4);
    insertNode(tree, 7);
    insertNode(tree, 2);
    insertNode(tree, 5);
    insertNode(tree, 1);
    insertNode(tree, 3);

    cout << "Pre-order  : ";
    printPreorder(tree);
    cout << endl;
    cout << "Post-order : ";
    printPostorder(tree);
    cout << endl;

    return 0;
}