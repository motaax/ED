#ifndef BST_H
#define BST_H
#include <iostream>
#include <stack>
#include <string>
using namespace std;

struct Node {
    int key;
    Node *left;
    Node *right;
    Node *parent;

    Node(int k, Node* l = nullptr, Node* r = nullptr, Node* p = nullptr) {
        this->key = k;
        this->left = l;
        this->right = r;
        this->parent = p;
    }

    ~Node() {
        cout << "Node removed: " << this->key << endl;
    }
};

class BST {
public:
    BST();
    BST(int k);
    void bshow();
    bool add(int k);
    bool contains(int k);
    void inorderParent();
    ~BST();
private:
    Node *root;
    void bshow(Node *node, std::string heranca);
    Node *clear(Node *node); 
    Node *search(int k);
};

BST::BST() {
    root = nullptr;
}

BST::BST(int k) {
    root = new Node(k);
}

void BST::bshow(){
    bshow(root, "");
}

void BST::bshow(Node *node, std::string heranca) {
    if(node != nullptr && (node->left != nullptr || node->right != nullptr))
        bshow(node->right , heranca + "r");
    for(int i = 0; i < (int) heranca.size() - 1; i++)
        std::cout << (heranca[i] != heranca[i + 1] ? "│   " : "    ");
    if(heranca != "")
        std::cout << (heranca.back() == 'r' ? "┌───" : "└───");
    if(node == nullptr){
        std::cout << "#" << std::endl;
        return;
    }
    std::cout << node->key << std::endl;
    if(node != nullptr && (node->left != nullptr || node->right != nullptr))
        bshow(node->left, heranca + "l");
}

Node *BST::clear(Node *node) {
    if(node != nullptr) {
        node->left = clear(node->left);
        node->right = clear(node->right);
        delete node;
    }
    return nullptr;
}

BST::~BST() {
    root = clear(root);
}

void BST::inorderParent() {
    stack<Node*> p;
    if(root != nullptr)
        p.push(root);
    while(!p.empty()) {
        Node *no = p.top();
        p.pop();
        if(no->parent != nullptr) cout << no->parent->key << " ";
        if(no->right != nullptr) p.push(no->right);
        if(no->left != nullptr) p.push(no->left);
    }
}

bool BST::add(int k) {
    if (root == nullptr) {
        root = new Node(k, nullptr, nullptr, nullptr);
        return true;
    }

    Node *atual = root;
    Node *pai = nullptr;

    while (atual != nullptr) {
        pai = atual;
        if (k == atual->key) {
            return false; // Chave repetida
        } else if (k < atual->key) {
            atual = atual->left;
        } else {
            atual = atual->right;
        }
    }

    Node *novo = new Node(k, nullptr, nullptr, pai);
    if (k < pai->key) {
        pai->left = novo;
    } else {
        pai->right = novo;
    }
    return true;
}

Node *BST::search(int k) {
    Node *atual = root;
    while (atual != nullptr) {
        if (k == atual->key) {
            return atual;
        } else if (k < atual->key) {
            atual = atual->left;
        } else {
            atual = atual->right;
        }
    }
    return nullptr;
}

bool BST::contains(int k) {
    return search(k) != nullptr;
}

#endif