/**
 * @file RedBlackTree.hpp
 * @author Milena de Sousa Mesquita (milenadsmesquita@alu.ufc.br)
 * @brief Interface de uma Árvore Rubro-Negra (Red-Black Tree).
 * @version 0.1
 * @date 2026-05-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef RED_BLACK_TREE
#define RED_BLACK_TREE

#include <vector>
#include "Node.hpp"

class RedBlackTree {
public:
    // RedBlackTree(): construtor da arvore rubro-negra.
    // Inicializa o no NIL e cria uma arvore vazia.
    // Complexidade: O(1)
    RedBlackTree();

    // ~RedBlackTree(): destrutor da arvore.
    // Libera todos os nos alocados dinamicamente, incluindo o NIL.
    // Complexidade: O(n)
    ~RedBlackTree();

    // clear(): remove todos os elementos da arvore.
    // Deixa a arvore vazia e redefine raiz e tamanho.
    // Complexidade: O(n)
    void clear();

    // insert(k): insere a chave k na arvore.
    // Nao permite duplicatas e mantem as propriedades da RBTree.
    // Complexidade: O(log n)
    void insert(int k);

    // remove(k): remove a chave k da arvore, se existir.
    // Busca o no e aplica remocao com balanceamento.
    // Complexidade: O(log n)
    void remove(int k);

    // get_size(): retorna a quantidade de elementos na arvore.
    // Complexidade: O(1)
    int get_size() const;

    // contains(k): verifica se a chave k esta presente.
    // Complexidade: O(log n)
    bool contains(int k) const;

    // height(): retorna a altura da arvore.
    // Calcula o maior caminho da raiz ate uma folha.
    // Complexidade: O(n)
    int height() const;

    // black_height(): retorna a altura negra da arvore.
    // Conta nos pretos em um caminho da raiz ate NIL.
    // Complexidade: O(h)
    int black_height() const;

    // minimum(): retorna o menor valor da arvore.
    // Lanca excecao se estiver vazia.
    // Complexidade: O(log n)
    int minimum() const;

    // maximum(): retorna o maior valor da arvore.
    // Lanca excecao se estiver vazia.
    // Complexidade: O(log n)
    int maximum() const;

    // to_vector(): retorna os elementos em ordem crescente.
    // Realiza percurso in-order sem modificar a arvore.
    // Complexidade: O(n)
    std::vector<int> to_vector() const;

    // successor(k): retorna o sucessor da chave k.
    // Lanca excecao se nao existir.
    // Complexidade: O(log n)
    int successor(int k) const;

    // predecessor(k): retorna o antecessor da chave k.
    // Lanca excecao se nao existir.
    // Complexidade: O(log n)
    int predecessor(int k) const;

    // swap(other): troca o conteudo com outra arvore.
    // Troca ponteiros e tamanho sem percorrer elementos.
    // Complexidade: O(1)
    void swap(RedBlackTree &other);
    
private:
    Node *root;
    Node *NIL;
    int size; // Quantidade de nos de uma arvore

    // clear(node): remove todos os nos da subarvore.
    // Percurso iterativo em pos-ordem.
    // Complexidade: O(n)
    void clear(Node *node);

    // height(node): calcula a altura da subarvore.
    // Utiliza busca em largura (BFS).
    // Complexidade: O(n)
    int height(Node *node) const;

    // black_height(node): calcula a altura negra.
    // Percorre um caminho ate NIL.
    // Complexidade: O(h)
    int black_height(Node *node) const;

    // right_rotation(x): realiza rotacao à direita.
    // Usada no balanceamento da arvore.
    // Complexidade: O(1)
    Node* right_rotation(Node *x);

    // left_rotation(x): realiza rotacao à esquerda.
    // Usada no balanceamento da arvore.
    // Complexidade: O(1)
    Node* left_rotation(Node *x);

    // insert(z): insere um no na arvore como em BST.
    // Depois chama o fixup para balanceamento.
    // Complexidade: O(log n)
    void insert(Node *z);

    // insert_fixup(z): corrige a arvore apos insercao.
    // Restaura propriedades da RBTree.
    // Complexidade: O(log n)
    void insert_fixup(Node *z);

    // remove_aux(z): remove fisicamente o no z.
    // Trata casos de 0, 1 ou 2 filhos.
    // Complexidade: O(log n)
    void remove_aux(Node* z);

    // remove_fixup(x): corrige a arvore apos remocao.
    // Restaura propriedades da RBTree.
    // Complexidade: O(log n)
    void remove_fixup(Node *x);

    // minimum(node): retorna o menor no da subarvore.
    // Complexidade: O(log n)
    Node* minimum(Node *node) const;

    // maximum(node): retorna o maior no da subarvore.
    // Complexidade: O(log n)
    Node* maximum(Node *node) const;

    // in_order(node, v): percurso em ordem.
    // Armazena elementos em vetor ordenado.
    // Complexidade: O(n)
    void in_order(Node *node, std::vector<int> &v) const;

    // search(k): busca o no com chave k.
    // Lanca excecao se nao encontrado.
    // Complexidade: O(log n)
    Node* search(int k) const;

    // successor_node(k): retorna o no sucessor de k.
    // Lanca excecao se nao existir ou se nao houver sucessor.
    // Complexidade: O(log n)
    Node* successor_node(int k) const;

    // predecessor_node(k): retorna o no antecessor de k.
    // Lanca excecao se nao existir ou se nao houver predecessor.
    // Complexidade: O(log n)
    Node* predecessor_node(int k) const;
};

#endif