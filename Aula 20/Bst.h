#ifndef BST_H
#define BST_H
#include <iostream>

// Implementa uma Binary Search Tree (BST)
class BST {
private:
    struct Node {
        int key;
        Node *left;
        Node *right;

        Node(int k, Node* l, Node *r) {
            key = k;
            left = l;
            right = r;
        }
    };
    // Atributo privado da classe
    Node *m_root;

public:
    // construtor default: cria um árvore vazia
    BST(){
        m_root = nullptr;
    }
    void insert(int key) {
        m_root = insert_rec(m_root, key);
    }
    bool search(int key) {
        return search_rec(m_root, key) != nullptr;
    }
    void preorder() {
        preorder(m_root);
    }
    void bshow(){
        _bshow(m_root, "");
    }
    int minimo() {
        Node *res = minimo(m_root);
        if(res != nullptr) {
            return res->key;
        } else {
            throw std::runtime_error("não tem mínimo nesta árvore");
        }
    }

    void _bshow(Node *node, std::string heranca) {
        if(node != nullptr && (node->left != nullptr || node->right != nullptr))
            _bshow(node->right , heranca + "r");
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
            _bshow(node->left, heranca + "l");
    }
private:
    // Função recursiva que insere uma nova chave na 
    // árvore se ela não for repetida
    Node* insert_rec(Node* node, int key) {
        if(node == nullptr) 
            return new Node(key, nullptr, nullptr);
        if(key == node->key) 
            return node;
        if(key < node->key)
            node->left = insert_rec(node->left, key);
        else 
            node->right = insert_rec(node->right, key);

        return node;
    }
    // Procura por uma chave na árvore.
    // Devolve nullptr se não achar a chave ou retorna o ponteiro 
    // para o nó contendo a chave se achar ela.
    Node* search_rec(Node *node, int key) {
        if(node == nullptr) 
            return nullptr;
        if(key == node->key) 
            return node;
        if(key < node->key) 
            return search_rec(node->left, key);
        else 
            return search_rec(node->right, key);
    }
    // Percorre a árvore em pré-ordem imprimindo os nós na tela
    void preorder(Node *node) {
        if(node != nullptr) {
            std::cout << node->key << " "; // visita
            preorder(node->left);
            preorder(node->right);
        }
    }
    Node* minimo(Node* node){
        if(node == nullptr){
            return nullptr;
        }
        if(node->left == nullptr){
            return node;
        }
        else{
            return minimo(node->left);
        }
    }
};

#endif