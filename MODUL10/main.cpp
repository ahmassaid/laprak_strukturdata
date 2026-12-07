#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;

    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "=== PROGRAM BINARY SEARCH TREE ===" << endl;

    cout << "\nInorder   : ";
    printInorder(root);

    cout << "\nPreorder  : ";
    printPreorder(root);

    cout << "\nPostorder : ";
    printPostorder(root);

    cout << "\n\nJumlah Node : " << hitungJumlahNode(root);
    cout << "\nTotal Nilai : " << hitungTotalInfo(root, 0);
    cout << "\nKedalaman   : " << hitungKedalaman(root, 0);

    cout << endl;
    return 0;
}
