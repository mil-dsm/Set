/**
 * @file Set.cpp
 * @author Milena de Sousa Mesquita (milenadsmesquita@alu.ufc.br)
 * @brief Implementação do código da classe Set da Avaliação Continuada 05.
 * @version 0.1
 * @date 2026-05-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <iostream>
#include <stdexcept>
#include "RedBlackTree.hpp"
#include "Set.hpp"

/* Funcoes publicas */

// Construtor: cria um conjunto vazio.
// Como a arvore gerencia sua propria memoria, nao ha acao explícita aqui.
// Complexidade: O(1)
Set::Set() {}

// Destrutor: metodo especial que eh automaticamente invocado pelo objeto
// quando ele esta prestes a ser destruído. Esse metodo deve liberar qualquer
// recurso que tenha sido alocado dinamicamente durante o uso da estrutura de
// dados.
// Como a arvore gerencia sua propria memoria, nao ha acao explícita aqui.
// Complexidade: O(1)
Set::~Set() {}

// Insert(x): insere o inteiro x no conjunto S.
// Complexidade de tempo O(lg n) no pior caso.
// Nao permite elementos duplicados (garantido pela arvore).
void Set::Insert(int x) {
    tree.insert(x);
}
    
// Erase(x): remove o inteiro x do conjunto S, se ele estiver presente.
// Caso x nao esteja no conjunto, nenhuma alteracao e feita.
// Complexidade de tempo O(lg n) no pior caso.
void Set::Erase(int x) {
    tree.remove(x);
}
    
// Contains(x): devolve true ou false indicando se x esta ou nao no conjunto
// S, respectivamente.
// Complexidade de tempo O(lg n) no pior caso.
bool Set::Contains(int x) const {
    return tree.contains(x);
}
    
// Clear(): remove todos os elementos do conjunto, deixando-o vazio.
// Complexidade: O(n)
void Set::Clear() {
    tree.clear();
}
    
// Swap(T): recebe como entrada um conjunto T e troca o conteudo de T com o
// de S.
// Nao ha copia de elementos, apenas troca de estruturas internas.
// Complexidade: O(1)
void Set::Swap(Set& T) {
    std::swap(tree, T.tree);
}

// Minimum(): devolve o valor do menor elemento contido no conjunto S. Caso
// nao haja elementos no conjunto, uma excecao deve ser lancada.
// Complexidade de tempo O(lg n) no pior caso.
int Set::Minimum() const {
    return tree.minimum();
}
    
// Maximum(): devolve o valor do maior elemento contido no conjunto S. Caso
// nao haja elementos no conjunto, uma excecao deve ser lancada.
// Complexidade de tempo O(lg n) no pior caso.
int Set::Maximum() const {
    return tree.maximum();
}
    
// Successor(x): essa operacao deve retornar o valor do sucessor de x no conjunto
// S ou pode lancar uma excecao caso x nao tenha sucessor ou caso x nao esteja
// no conjunto.
// Complexidade de tempo O(lg n) no pior caso.
int Set::Successor(int x) const {
    return tree.successor(x);
}

// Predecessor(x): essa operacao deve retornar o valor do antecessor de x no
// conjunto S ou pode lancar uma excecao caso x nao tenha predecessor ou caso x
// nao esteja no conjunto.
// Complexidade de tempo O(lg n) no pior caso.
int Set::Predecessor(int x) const {
    return tree.predecessor(x);
}

// Empty(): retorna true se, e somente se, o conjunto for vazio.
// Complexidade: O(1)
bool Set::Empty() const {
    return tree.get_size() == 0;
}
// Size(): retorna o tamanho do conjunto.
// Complexidade: O(1)
int Set::Size() const {
    return tree.get_size();
}

// ToVector(): retorna um vetor contendo os elementos do conjunto em ordem crescente.
// Utiliza percurso em ordem (in-order) da arvore.
// Complexidade: O(n)
std::vector<int> Set::ToVector() const {
    return tree.to_vector();
}

/* Funcoes fora da classe */

// Union(S, R): dados conjuntos S e R, essa operacao devolve o conjunto uniao
// S u R.
// Elementos duplicados sao automaticamente ignorados.
// Estrategia: insere todos os elementos de S e depois de R.
// Complexidade: O((n + m) log (n + m))
Set Union(const Set &S, const Set &R) {
    Set result;
    std::vector<int> vecS = S.ToVector();
    std::vector<int> vecR = R.ToVector();
    for(int x : vecS)
        result.Insert(x);
    for(int x : vecR)
        result.Insert(x);
    return result;
}

// Intersection(S, R): dados conjuntos S e R, essa operacao devolve o conjunto
// intersecao S n R.
// Estrategia: percorre S e verifica pertencimento em R.
// Complexidade: O(n log m)
Set Intersection(const Set &S, const Set &R) {
    Set result;
    std::vector<int> vecS = S.ToVector();
    for(int x : vecS)
        if(R.Contains(x))
            result.Insert(x);
    return result;
}

// Difference(S, R): dados conjuntos S e R, essa operacao devolve o conjunto
// diferenca S - R. Lembre que S - R eh o conjunto de elementos de S que nao
// estao em R.
// Estrategia: percorre S e insere apenas os que nao estao em R.
// Complexidade: O(n log m)
Set Difference(const Set &S, const Set &R) {
    Set result;
    std::vector<int> vecS = S.ToVector();
    for(int x : vecS)
        if(!R.Contains(x))
            result.Insert(x);
    return result;
}