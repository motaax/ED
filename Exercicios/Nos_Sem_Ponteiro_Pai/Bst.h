#ifndef BST_H
#define BST_H
#include <stdexcept>
#include <iostream>

struct Node {
    int key;
    Node *left;
    Node *right;

    Node(int k, Node *l, Node *r)
        : key(k), left(l), right(r) 
        { }

    ~Node() {
        std::cout << "Node removed: " << this->key << std::endl;
    }
};

class BST { 
public:
    BST();
    ~BST();
    void bshow();
    void add(int key);       // Adicionar chave 
    bool contains(int key);  // contem chave key?
    int minimum();           // Devolve chave minima
    int maximum();           // Devolve chave maxima
    int successor(int k);    // Devolve chave sucessora de k
    int predecessor(int k);  // Devolve chave antecessora de k
private:
    Node *root;
    void bshow(Node *node, std::string heranca);
    Node *add(Node *node, int key);
    Node *search(Node *node, int key);
    Node *clear(Node *node);
    Node *minimum(Node *node);                          
    Node *maximum(Node *node);                          
    Node *sucessor(Node *x, Node *raiz);                
    Node *predecessor(Node *x, Node* raiz);             
    Node *ancestral_sucessor(Node *x, Node *raiz);     
    Node *ancestral_predecessor(Node *x, Node* raiz);  
};

BST::BST() {
    root = nullptr; 
} 
    
BST::~BST() {
    root = clear(root);
} 

Node *BST::clear(Node *node) {  
    if(node != nullptr) {
        node->left = clear(node->left);
        node->right = clear(node->right);
        delete node;
    }
    return nullptr;
}

Node *BST::search(Node *node, int key) {
    if(node == nullptr || node->key == key)
        return node;
    if(key > node->key)
        return search(node->right, key);
    else 
        return search(node->left, key);
} 

bool BST::contains(int key) {
    return search(root, key) != nullptr;
}
 
Node *BST::add(Node *node, int key) {
    if(node == nullptr) {
        node = new Node(key, nullptr, nullptr);
        return node;
    }
    if(key > node->key)
        node->right = add(node->right, key);
    else if(key < node->key)
        node->left = add(node->left, key);
    return node;
} 

void BST::add(int key) {
    root = add(root, key);
}

Node *BST::minimum(Node *node) {
    if (node == nullptr) {
        return nullptr;
    }
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

int BST::minimum() {
    Node *minNode = minimum(root);
    if (minNode == nullptr) {
        throw std::runtime_error("Arvore vazia: nao ha minimo.");
    }
    return minNode->key;
}

Node *BST::maximum(Node *node) {
    if (node == nullptr) {
        return nullptr;
    }
    while (node->right != nullptr) {
        node = node->right;
    }
    return node;
}

int BST::maximum() {
    Node *maxNode = maximum(root);
    if (maxNode == nullptr) {
        throw std::runtime_error("Arvore vazia: nao ha maximo.");
    }
    return maxNode->key;
}

Node *BST::sucessor(Node *x, Node *raiz) {
    if (x == nullptr) {
        return nullptr;
    }
    if (x->right != nullptr) {
        return minimum(x->right);
    }
    return ancestral_sucessor(x, raiz);
}

Node *BST::ancestral_sucessor(Node *x, Node *raiz) {
    Node *suc = nullptr;
    Node *atual = raiz;

    while (atual != nullptr && atual != x) {
        if (x->key < atual->key) {
            suc = atual;
            atual = atual->left;
        } else {
            atual = atual->right;
        }
    }
    return suc;
}

int BST::successor(int k) {
    Node *no = search(root, k);
    if (no == nullptr) {
        throw std::runtime_error("Chave nao encontrada na arvore.");
    }
    Node *suc = sucessor(no, root);
    if (suc == nullptr) {
        throw std::runtime_error("A chave nao possui sucessor.");
    }
    return suc->key;
}

Node* BST::predecessor(Node *x, Node* raiz) {
    if (x == nullptr) {
        return nullptr;
    }
    if (x->left != nullptr) {
        return maximum(x->left);
    }
    return ancestral_predecessor(x, raiz);
}

Node *BST::ancestral_predecessor(Node *x, Node* raiz) {
    Node *pred = nullptr;
    Node *atual = raiz;

    while (atual != nullptr && atual != x) {
        if (x->key > atual->key) {
            pred = atual; 
            atual = atual->right;
        } else {
            atual = atual->left;
        }
    }
    return pred;
}

int BST::predecessor(int k) {
    Node *no = search(root, k);
    if (no == nullptr) {
        throw std::runtime_error("Chave nao encontrada na arvore.");
    }
    Node *pred = predecessor(no, root);
    if (pred == nullptr) {
        throw std::runtime_error("A chave nao possui antecessor.");
    }
    return pred->key;
}

#endif