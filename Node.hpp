/**
 * @file Node.hpp
 * @author Milena de Sousa Mesquita (milenadsmesquita@alu.ufc.br)
 * @brief Interface com o nó da árvore rubro-negra e seus atributos.
 * @version 0.1
 * @date 2026-05-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef NODE_HPP
#define NODE_HPP

enum class Color { RED, BLACK };

struct Node {
    int key;
    Color color;
    Node *left;
    Node *right;
    Node *parent;
};

#endif