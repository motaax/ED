#include "Bst.h"
using namespace std;

int main() {
    BST tree;

    for(int i = 1; i <= 10; i++) {
        tree.insert(rand() % 100);
    }

    cout << "nos da árvore: ";
    tree.preorder();
    cout << endl;

    tree.bshow();
    cout << "minimo: " << tree.minimo() << endl;
}