// Lista duplamente encadeada circular com node sentinela
#ifndef LIST_H
#define LIST_H
#include "Node.h"

class List {
private:
    Node *m_head {nullptr}; // ponteiro para o node sentinela
    int m_size {0}; // numero de elementos na lista atualmente

public:
    // Construtor default: cria uma lista vazia, ou seja, 
    // com o ponteiro m_head apontando para o node sentinela
    List() { 
        m_head = new Node(0, nullptr, nullptr);
        m_head->prev = m_head->next = m_head;
    }

    // insere um elemento no final da lista
    void push_back(const int& val) { 
        Node *aux = new Node(val, m_head->prev, m_head);
        aux->prev->next = aux;
        m_head->prev = aux;
        m_size++;
    }

    // retorna o numero de elementos na lista
    int size() const { 
        return m_size;
    }

    // retorna true se e somente se lista eh vazia
    bool empty() const { 
        return m_size == 0;
    }

    // deixa a lista vazia novamente, liberando memoria
    void clear() { 
        Node *aux = m_head->prev;
        while(aux != m_head) {
            Node *temp = aux;
            aux = aux->prev;
            delete temp;
        }
        m_head->prev = m_head->next = m_head;
        m_size = 0;
    }

    // Destrutor
    ~List() { 
        clear();
        delete m_head;
    }

    // iterador para a lista
    class iterator {
    private:
        Node *pointer {nullptr};
    public:
        iterator(Node *ptr) {
            pointer = ptr;
        }
        iterator& operator++() {
            pointer = pointer->next;
            return *this;
        }
        bool operator!=(const iterator& it) {
            return this->pointer != it.pointer;
        }
        int& operator*() {
            return pointer->value;
        }
    };

    // retorna um iterador para o primeiro elemento da lista
    iterator begin() {
        return iterator(m_head->next);
    }

    // retorna um iterador para uma posicao apos o ultimo elemento
    iterator end() {
        return iterator(m_head);
    }

    void insertionsort() {
        if (m_size <= 1) {
        return;
    }

    Node *curr = m_head->next->next;

    while (curr != m_head) {
        Node *nextNode = curr->next; // Salva o próximo nó antes de mover 'curr'
        Node *pos = curr->prev;

        // Busca para onde 'curr' deve ser inserido
        while (pos != m_head && pos->value > curr->value) {
            pos = pos->prev;
        }

        // Só religa os ponteiros se 'curr' precisar
        if (pos->next != curr) {
            //Remove 'curr' da posição atual
            curr->prev->next = curr->next;
            curr->next->prev = curr->prev;

            //Insere 'curr' imediatamente após 'pos'
            curr->next = pos->next;
            curr->prev = pos;
            pos->next->prev = curr;
            pos->next = curr;
        }

        curr = nextNode;
    }
    }
};

#endif