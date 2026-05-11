/**
 * @file main.cpp
 * @author Milena de Sousa Mesquita (milenadsmesquita@alu.ufc.br)
 * @brief Programa principal com um menu de opções para que o usuário possa utilizar e testar
   todas as operacoes da estrutura de dados que implementadas. Há a possibilidade do 
   usuário criar quantos conjuntos quiser para que possa testar as três operações binárias 
   nesses conjuntos.
 * @version 0.1
 * @date 2026-05-10
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <iostream>
#include "Set.hpp"
#include <vector>
#include <limits>
#include <climits>

using namespace std;

int readInt(const string& mensagem, int min = INT_MIN, int max = INT_MAX) {
   int valor;
   while(true) {
      cout << mensagem;
      cin >> valor;
      if(!cin.fail() && valor >= min && valor <= max) {
         cin.ignore(numeric_limits<streamsize>::max(), '\n');
         return valor;
      }
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      if(min != INT_MIN || max != INT_MAX)
         cout << "Entrada invalida! Digite um valor entre " << min << " e " << max << ".\n";
      else
         cout << "Entrada invalida! Digite um numero inteiro.\n";
   }
}

bool indiceValido(const int idx, const vector<Set*>& conjuntos) {
   if(idx < 0 || idx >= (int)conjuntos.size()) {
      cout << "Indice invalido!\n";
      return false;
   }
   return true;
}

// Funcao auxiliar que imprime no terminal o conjunto passado como parametro.
void printSet(const Set& S) {
   vector<int> v = S.ToVector();
   cout << "{ ";
   for(int x : v)
      cout << x << " ";
   cout << "}" << endl;
}

// Mostra conjuntos disponíveis
void listSets(const vector<Set*>& conjuntos) {
   if(conjuntos.empty()) {
      cout << "Nenhum conjunto criado.\n";
      return;
   }
   cout << "\nConjuntos disponiveis:\n";
   for(size_t i = 0; i < conjuntos.size(); i++) {
      cout << i << ": ";
      printSet(*conjuntos[i]);
   }
}

int main() {
   vector<Set*> conjuntos;
   int choice, x;
   cout << "\n===== MENU =====\n";
   cout << "1. Criar conjunto\n";
   cout << "2. Inserir elemento\n";
   cout << "3. Remover elemento\n";
   cout << "4. Pertence?\n";
   cout << "5. Mostrar conjunto\n";
   cout << "6. Uniao\n";
   cout << "7. Intersecao\n";
   cout << "8. Diferenca\n";
   cout << "9. Minimo\n";
   cout << "10. Maximo\n";
   cout << "11. Sucessor\n";
   cout << "12. Antecessor\n";
   cout << "13. Tamanho\n";
   cout << "14. Limpar conjunto\n";
   cout << "0. Sair\n";

   do {
      choice = readInt("Escolha: ", 0, 14);

      try {
         int idx, jdx;
         
         switch(choice) {
            case 1: {
               conjuntos.push_back(new Set());
               cout << "Conjunto criado! ID = " << conjuntos.size() - 1 << endl;
               break;
            }
            case 2: {
               idx = readInt("Indice do conjunto: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               x = readInt("Valor: ");
               conjuntos.at(idx)->Insert(x);
               break;
            }
            case 3: {
               idx = readInt("Indice do conjunto: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               x = readInt("Valor: ");
               conjuntos.at(idx)->Erase(x);
               break;
            }
            case 4: {
               idx = readInt("Indice do conjunto: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               x = readInt("Valor: ");
               cout << (conjuntos.at(idx)->Contains(x) ? "Sim\n" : "Nao\n");
               break;
            }
            case 5: {
               listSets(conjuntos);
               break;
            }
            case 6: {
               idx = readInt("A (indice): ");
               jdx = readInt("B (indice): ");
               if(!indiceValido(idx, conjuntos) || !indiceValido(jdx, conjuntos)) 
                  break;
               Set r = Union(*conjuntos.at(idx), *conjuntos.at(jdx));
               cout << "Resultado: ";
               printSet(r);
               break;
            }
            case 7: {
               idx = readInt("A (indice): ");
               jdx = readInt("B (indice): ");
               if(!indiceValido(idx, conjuntos) || !indiceValido(jdx, conjuntos)) 
                  break;
               Set r = Intersection(*conjuntos.at(idx), *conjuntos.at(jdx));
               cout << "Resultado: ";
               printSet(r);
               break;
            }
            case 8: {
               idx = readInt("A (indice): ");
               jdx = readInt("B (indice): ");
               if(!indiceValido(idx, conjuntos) || !indiceValido(jdx, conjuntos)) 
                  break;
               Set r = Difference(*conjuntos.at(idx), *conjuntos.at(jdx));
               cout << "Resultado: ";
               printSet(r);
               break;
            }
            case 9: {
               idx = readInt("Indice: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               cout << "Min: " << conjuntos.at(idx)->Minimum() << endl;
               break;
            }
            case 10: {
               idx = readInt("Indice: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               cout << "Max: " << conjuntos.at(idx)->Maximum() << endl;
               break;
            }
            case 11: {
               idx = readInt("Indice: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               x = readInt("Valor: ");
               cout << "Sucessor: " << conjuntos.at(idx)->Successor(x) << endl;
               break;
            }
            case 12: {
               idx = readInt("Indice: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               x = readInt("Valor: ");
               cout << "Antecessor: " << conjuntos.at(idx)->Predecessor(x) << endl;
               break;
            }
            case 13: {
               idx = readInt("Indice: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               cout << "Tamanho: " << conjuntos.at(idx)->Size() << endl;
               break;
            }
            case 14: {
               idx = readInt("Indice: ");
               if(!indiceValido(idx, conjuntos))
                  break;
               conjuntos.at(idx)->Clear();
               cout << "Conjunto limpo.\n";
               break;
            }
            case 0: {
               cout << "Saindo...\n";
               break;
            }
            default:
               cout << "Opcao invalida!\n";
            }
         } catch(exception &e) {
            cout << "Erro: " << e.what() << endl;
         }
   } while(choice != 0);

   for(Set* s : conjuntos) {
      delete s;
   }

   return 0;
}