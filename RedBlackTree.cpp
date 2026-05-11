/**
 * @file RedBlackTree.cpp
 * @author Milena de Sousa Mesquita (milenadsmesquita@alu.ufc.br)
 * @brief Implementação de uma árvore Rubro-Negra (Red-Black Tree).
    Estrutura balanceada que garante operações em O(log n): insersão, remoção e busca.
    Propriedades:
    1. Todo nó e vermelho ou preto.
    2. A raiz e sempre preta.
    3. Nos vermelhos não possuem filhos vermelhos.
    4. Todo caminho da raiz ate NIL possui o mesmo número de nos pretos.
 * @version 0.1
 * @date 2026-05-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <iostream>
#include <algorithm>
#include <stack>
#include <queue>
#include <vector>
#include "RedBlackTree.hpp"
#include "Node.hpp"

/* Funcoes publicas */

// RedBlackTree(): construtor da arvore rubro-negra.
// Inicializa o no NIL e cria uma arvore vazia.
// Complexidade: O(1)
RedBlackTree::RedBlackTree() {
    NIL = new Node();
    NIL->color = Color::BLACK;
    NIL->left = NIL;
    NIL->right = NIL;
    NIL->parent = NIL;
    root = NIL;
    size = 0;
}

// ~RedBlackTree(): destrutor da arvore.
// Libera todos os nos alocados dinamicamente, incluindo o NIL.
// Complexidade: O(n)
RedBlackTree::~RedBlackTree() {
    clear();
    delete NIL;
}

// clear(): remove todos os elementos da arvore.
// Deixa a arvore vazia e redefine raiz e tamanho.
// Complexidade: O(n)
void RedBlackTree::clear() {
    clear(root);
    root = NIL;
    size = 0;
}

// insert(k): insere a chave k na arvore.
// Nao permite duplicatas e mantem as propriedades da RBTree.
// Complexidade: O(log n)
void RedBlackTree::insert(int k) {
    Node *novo = new Node();
    novo->key = k;
    novo->color = Color::RED;
    novo->parent = NIL;
    novo->left = NIL;
    novo->right = NIL;
    insert(novo);
}

// remove(k): remove a chave k da arvore, se existir.
// Busca o no e aplica remocao com balanceamento.
// Complexidade: O(log n)
void RedBlackTree::remove(int k) {
    if(root == NIL) return;
    Node *p = root;
    while(p != NIL && p->key != k) {
        if(k < p->key)
            p = p->left;
        else
            p = p->right;
    }
    if(p != NIL)
        remove_aux(p);
}

// get_size(): retorna a quantidade de elementos na arvore.
// Complexidade: O(1)
int RedBlackTree::get_size() const {
    return size;
}

// contains(k): verifica se a chave k esta presente.
// Complexidade: O(log n)
bool RedBlackTree::contains(int k) const {
    Node *node = root;
    while(node != NIL && node->key != k) {
        if(k < node->key)
            node = node->left;
        else
            node = node->right;
    }
    return node != NIL;
}

// height(): retorna a altura da arvore.
// Calcula o maior caminho da raiz ate uma folha.
// Complexidade: O(n)
int RedBlackTree::height() const {
    return height(root);
}

// black_height(): retorna a altura negra da arvore.
// Conta nos pretos em um caminho da raiz ate NIL.
// Complexidade: O(h)
int RedBlackTree::black_height() const {
    return black_height(root);
}

// minimum(): retorna o menor valor da arvore.
// Lanca excecao se estiver vazia.
// Complexidade: O(log n)
int RedBlackTree::minimum() const {
    return minimum(root)->key;
}

// maximum(): retorna o maior valor da arvore.
// Lanca excecao se estiver vazia.
// Complexidade: O(log n)
int RedBlackTree::maximum() const {
    return maximum(root)->key;
}

// to_vector(): retorna os elementos em ordem crescente.
// Realiza percurso in-order sem modificar a arvore.
// Complexidade: O(n)
std::vector<int> RedBlackTree::to_vector() const {
    std::vector<int> v;
    in_order(root, v);
    return v;
}

// successor(k): retorna o sucessor da chave k.
// Lanca excecao se nao existir.
// Complexidade: O(log n)
int RedBlackTree::successor(int k) const {
    return successor_node(k)->key;
}

// predecessor(k): retorna o antecessor da chave k.
// Lanca excecao se nao existir.
// Complexidade: O(log n)
int RedBlackTree::predecessor(int k) const {
    return predecessor_node(k)->key;
}

// swap(other): troca o conteudo com outra arvore.
// Troca ponteiros e tamanho sem percorrer elementos.
// Complexidade: O(1)
void RedBlackTree::swap(RedBlackTree &other) {
    std::swap(root, other.root);
    std::swap(NIL, other.NIL);
    std::swap(size, other.size);
}

/* Funcoes privadas */

// clear(node): remove todos os nos da subarvore.
// Percurso iterativo em pos-ordem.
// Complexidade: O(n)
void RedBlackTree::clear(Node *node) {
    if(node != NIL) {
        std::stack<Node*> s1, s2;
        s1.push(node);
        while(!s1.empty()) {
            node = s1.top();
            s1.pop();
            s2.push(node);
            if(node->left != NIL)
                s1.push(node->left);
            if(node->right != NIL)
                s1.push(node->right);
        }
        while(!s2.empty()) {
            node = s2.top();
            s2.pop();
            delete node;
        }
    }
}

// height(node): calcula a altura da subarvore.
// Utiliza busca em largura (BFS).
// Complexidade: O(n)
int RedBlackTree::height(Node *node) const {
    if(node == NIL) return 0;
    std::queue<Node*> q;
    q.push(node);
    int h = 0;
    while(!q.empty()) {
        int level_size = q.size();
        h++;
        for(int i = 0; i < level_size; i++) {
            Node* curr = q.front();
            q.pop();
            if(curr->left != NIL)
                q.push(curr->left);
            if(curr->right != NIL)
                q.push(curr->right);
        }
    }
    return h;
}

// black_height(node): calcula a altura negra.
// Percorre um caminho ate NIL.
// Complexidade: O(h)
int RedBlackTree::black_height(Node *node) const {
    int bh = 0;
    while(node != NIL) {
        if(node->color == Color::BLACK)
            bh++;
        node = node->left; // Qualquer caminho serve
    }

    return bh;
}

// right_rotation(x): realiza rotacao à direita.
// Usada no balanceamento da arvore.
// Complexidade: O(1)
Node* RedBlackTree::right_rotation(Node *x) {
    Node *y = x->left;
    x->left = y->right;
    if(y->right != NIL)
        y->right->parent = x;
    y->right = x;
    if(x->parent == NIL)
        root = y;
    else
        if(x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;
    y->parent = x->parent;
    x->parent = y;
    return y;
}

// left_rotation(x): realiza rotacao à esquerda.
// Usada no balanceamento da arvore.
// Complexidade: O(1)
Node* RedBlackTree::left_rotation(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    if(y->left != NIL)
        y->left->parent = x;
    y->left = x;
    if(x->parent == NIL)
        root = y;
    else if(x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->parent = x->parent;
    x->parent = y;
    return y;
}

// insert(z): insere um no na arvore como em BST.
// Depois chama o fixup para balanceamento.
// Complexidade: O(log n)
void RedBlackTree::insert(Node *z) {
    Node *x = root;
    Node *y = NIL;
    while(x != NIL) {
        y = x;
        if(z->key == x->key) {
            delete z;
            return;
        }
        else if(z->key < x->key)
            x = x->left;
        else
            x = x->right;
    }
    z->parent = y;
    // Caso arvore vazia  
    if(y == NIL)
        root = z;
    // z eh o filho esquerdo
    else if(z->key < y->key)
        y->left = z;
    // z eh o filho direito
    else
        y->right = z;
    insert_fixup(z);
    size++; // Atualiza o tamanhoo
}

// insert_fixup(z): corrige a arvore apos insercao.
// Restaura propriedades da RBTree.
// Complexidade: O(log n)
void RedBlackTree::insert_fixup(Node *z) {
    while(z->parent->color == Color::RED) {
        if(z->parent == z->parent->parent->left) {
            Node *t = z->parent->parent->right; // tio

            if(t->color == Color::RED) { // Caso 1
                t->color = Color::BLACK;
                z->parent->color = Color::BLACK;
                z->parent->parent->color = Color::RED;
                z = z->parent->parent;
            } else {
                if(z == z->parent->right) { // Caso 2(a): DIR-ESQ
                    z = z->parent;
                    left_rotation(z);
                }
                // Caso 3(a): ESQ-ESQ
                z->parent->color = Color::BLACK;
                z->parent->parent->color = Color::RED;
                right_rotation(z->parent->parent);
            }
        } else {
            Node *t = z->parent->parent->left; // tio

            if(t->color == Color::RED) { // Caso 1
                t->color = Color::BLACK;
                z->parent->color = Color::BLACK;
                z->parent->parent->color = Color::RED;
                z = z->parent->parent;
            } else {
                if(z == z->parent->left) { // Caso 2(b): ESQ-DIR
                    z = z->parent;
                    right_rotation(z);
                }
                // Caso 3(b): DIR-DIR
                z->parent->color = Color::BLACK;
                z->parent->parent->color = Color::RED;
                left_rotation(z->parent->parent);
            }
        }
    }
    root->color = Color::BLACK;
}

// remove_aux(z): remove fisicamente o no z.
// Trata casos de 0, 1 ou 2 filhos.
// Complexidade: O(log n)
void RedBlackTree::remove_aux(Node* z) {
    Node *y, *x;
    if(z->left == NIL || z->right == NIL)
        y = z;
    else
        y = minimum(z->right);
    if(y->left != NIL)
        x = y->left;
    else
        x = y->right;
    x->parent = y->parent;
    if(y->parent == NIL)
        root = x;
    else
        if(y == y->parent->left)
            y->parent->left = x;
        else
            y->parent->right = x;
    if(y != z)
        z->key = y->key;
    if(y->color == Color::BLACK)
        remove_fixup(x);
    delete y;
    size--; // Atualiza o tamanho
}

// remove_fixup(x): corrige a arvore apos remocao.
// Restaura propriedades da RBTree.
// Complexidade: O(log n)
void RedBlackTree::remove_fixup(Node *x) {
    Node *w = NIL;
    while(x != root && x->color == Color::BLACK) {
        if(x == x->parent->left) { // x eh filho esquerdo?
            w = x->parent->right; // w eh irmao de x e filhho direito

            if(w->color == Color::RED) { // Caso 1
                x->parent->color = Color::RED;
                w->color = Color::BLACK;
                left_rotation(x->parent);
                w = x->parent->right;
            }
            if(w->left->color == Color::BLACK && w->right->color == Color::BLACK) { // Caso 2
                w->color = Color::RED;
                x = x->parent;
            }
            else {
                if(w->right->color == Color::BLACK) { // Caso 3
                    w->left->color = Color::BLACK;
                    w->color = Color::RED;
                    right_rotation(w);
                    w = x->parent->right;
                }
                // Caso 4
                w->color = x->parent->color;
                x->parent->color = Color::BLACK;
                w->right->color = Color::BLACK;
                left_rotation(x->parent);
                x = root;
            }
        } else { // x eh filho direito
            w = x->parent->left; // w eh irmao de x e filho esquerdo

            if(w->color == Color::RED) { // Caso 1
                x->parent->color = Color::RED;
                w->color = Color::BLACK;
                right_rotation(x->parent);
                w = x->parent->left;
            }
            if(w->left->color == Color::BLACK && w->right->color == Color::BLACK) { // Caso 2
                w->color = Color::RED;
                x = x->parent;
            } else {
                if(w->left->color == Color::BLACK) { // Caso 3
                    w->right->color = Color::BLACK;
                    w->color = Color::RED;
                    left_rotation(w);
                    w = x->parent->left;
                }
                // Caso 4
                w->color = x->parent->color;
                x->parent->color = Color::BLACK;
                w->left->color = Color::BLACK;
                right_rotation(x->parent);
                x = root;
            }
        }
    }
    x->color = Color::BLACK;
}

// minimum(node): retorna o menor no da subarvore.
// Complexidade: O(log n)
Node* RedBlackTree::minimum(Node *node) const {
    if(node == NIL)
        throw std::runtime_error("Arvore vazia");
    while(node->left != NIL)
        node = node->left;
    return node;
}

// maximum(node): retorna o maior no da subarvore.
// Complexidade: O(log n)
Node* RedBlackTree::maximum(Node *node) const {
    if(node == NIL)
        throw std::runtime_error("Arvore vazia");
    while(node->right != NIL)
        node = node->right;
    return node;
}

// in_order(node, v): percurso em ordem.
// Armazena elementos em vetor ordenado.
// Complexidade: O(n)
void RedBlackTree::in_order(Node *node, std::vector<int> &v) const {
    if (node == NIL) return;
    std::stack<Node*> s;
    Node* curr = node;
    while(!s.empty() || curr != NIL) {
        while (curr != NIL) {
            s.push(curr);
            curr = curr->left;
        }
        curr = s.top();
        s.pop();
        v.push_back(curr->key);
        curr = curr->right;
    }
}

// search(k): busca o no com chave k.
// Lanca excecao se nao encontrado.
// Complexidade: O(log n)
Node* RedBlackTree::search(int k) const {
    Node* x = root;
    while(x != NIL && x->key != k) {
        if(k < x->key)
            x = x->left;
        else
            x = x->right;
    }
    if(x == NIL)
        throw std::runtime_error("Elemento nao encontrado");

    return x;
}

// successor_node(k): retorna o no sucessor de k.
// Lanca excecao se nao existir ou se nao houver sucessor.
// Complexidade: O(log n)
Node* RedBlackTree::successor_node(int k) const {
    Node* x = search(k);
    // Caso 1: tem subarvore direita
    if(x->right != NIL)
        return minimum(x->right);
    // Caso 2: subir
    Node* y = x->parent;
    while(y != NIL && x == y->right) {
        x = y;
        y = y->parent;
    }
    if(y == NIL)
        throw std::runtime_error("Elemento sem sucessor");
    return y;
}

// predecessor_node(k): retorna o no antecessor de k.
// Lanca excecao se nao existir ou se nao houver predecessor.
// Complexidade: O(log n)
Node* RedBlackTree::predecessor_node(int k) const {
    Node* x = search(k);
    if(x->left != NIL)
        return maximum(x->left);
    Node* y = x->parent;
    while(y != NIL && x == y->left) {
        x = y;
        y = y->parent;
    }
    if(y == NIL)
        throw std::runtime_error("Elemento sem antecessor");
    return y;
}