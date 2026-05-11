/**
 * @file Set.hpp
 * @author Milena de Sousa Mesquita (milenadsmesquita@alu.ufc.br)
 * @brief Abstração do código da classe Set da Avaliação Continuada 05.
 * @version 0.1
 * @date 2026-05-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef SET_HPP
#define SET_HPP

#include <vector>
#include "RedBlackTree.hpp"

class Set {
public:
    // Construtor: cria um conjunto vazio.
    // Complexidade: O(1)
    Set();

    // Destrutor: metodo especial que eh automaticamente invocado pelo objeto
    // quando ele esta prestes a ser destruído. Esse metodo deve liberar qualquer
    // recurso que tenha sido alocado dinamicamente durante o uso da estrutura de
    // dados.
    // Como a arvore gerencia sua propria memoria, nao ha acao explícita aqui.
    // Complexidade: O(1)
    ~Set();

    // Insert(x): insere o inteiro x no conjunto S.
    // Complexidade de tempo O(lg n) no pior caso.
    // Nao permite elementos duplicados (garantido pela arvore).
    void Insert(int x);
        
    // Erase(x): remove o inteiro x do conjunto S, se ele estiver presente.
    // Caso x nao esteja no conjunto, nenhuma alteracao e feita.
    // Complexidade de tempo O(lg n) no pior caso.
    void Erase(int x);
        
    // Contains(x): devolve true ou false indicando se x esta ou nao no conjunto
    // S, respectivamente.
    // Complexidade de tempo O(lg n) no pior caso.
    bool Contains(int x) const;
        
    // Clear(): remove todos os elementos do conjunto, deixando-o vazio.
    // Complexidade: O(n)
    void Clear();
        
    // Swap(T): recebe como entrada um conjunto T e troca o conteudo de T com o
    // de S.
    // Nao ha copia de elementos, apenas troca de estruturas internas.
    // Complexidade: O(1)
    void Swap(Set& T);

    // Minimum(): devolve o valor do menor elemento contido no conjunto S. Caso
    // nao haja elementos no conjunto, uma excecao deve ser lancada.
    // Complexidade de tempo O(lg n) no pior caso.
    int Minimum() const;
        
    // Maximum(): devolve o valor do maior elemento contido no conjunto S. Caso
    // nao haja elementos no conjunto, uma excecao deve ser lancada.
    // Complexidade de tempo O(lg n) no pior caso.
    int Maximum() const;
        
    // Successor(x): essa operacao deve retornar o valor do sucessor de x no conjunto
    // S ou pode lancar uma excecao caso x nao tenha sucessor ou caso x nao esteja
    // no conjunto.
    // Complexidade de tempo O(lg n) no pior caso.
    int Successor(int x) const;

    // Predecessor(x): essa operacao deve retornar o valor do antecessor de x no
    // conjunto S ou pode lancar uma excecao caso x nao tenha predecessor ou caso x
    // nao esteja no conjunto.
    // Complexidade de tempo O(lg n) no pior caso.
    int Predecessor(int x) const;

    // Empty(): retorna true se, e somente se, o conjunto for vazio.
    // Complexidade: O(1)
    bool Empty() const;

    // Size(): retorna o tamanho do conjunto.
    // Complexidade: O(1)
    int Size() const;

    // ToVector(): retorna um vetor contendo os elementos do conjunto em ordem crescente.
    // Utiliza percurso em ordem (in-order) da arvore.
    // Complexidade: O(n)
    std::vector<int> ToVector() const;
    
private:
    RedBlackTree tree;
};

// Union(S, R): dados conjuntos S e R, essa operacao devolve o conjunto uniao
// S u R.
// Elementos duplicados sao automaticamente ignorados.
// Estrategia: insere todos os elementos de S e depois de R.
// Complexidade: O((n + m) log (n + m))
Set Union(const Set &S, const Set &R);

// Intersection(S, R): dados conjuntos S e R, essa operacao devolve o conjunto
// intersecao S n R.
// Estrategia: percorre S e verifica pertencimento em R.
// Complexidade: O(n log m)
Set Intersection(const Set &S, const Set &R);

// Difference(S, R): dados conjuntos S e R, essa operacao devolve o conjunto
// diferenca S - R. Lembre que S - R eh o conjunto de elementos de S que nao
// estao em R.
// Estrategia: percorre S e insere apenas os que nao estao em R.
// Complexidade: O(n log m)
Set Difference(const Set &S, const Set &R);

#endif