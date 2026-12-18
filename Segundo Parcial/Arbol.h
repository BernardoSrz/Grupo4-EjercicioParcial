// FE > 0  -> nodo "cargado" a la IZQUIERDA
// FE < 0  -> nodo "cargado" a la DERECHA
// Un nodo esta balanceado (AVL) si FE es -1, 0 o +1.

#ifndef ARBOL_H
#define ARBOL_H

#include "Nodo.h"
#include <vector>
#include <queue>
#include <string>

// Codigos de respuesta de insertar()
const int INSERTADO = 0;
const int DUPLICADO = 1;
const int LIMITE_NIVELES = 2;

const int MAX_NIVELES = 5;

class Arbol {
private:
Nodo* raiz;
std::string registroRotaciones; // texto con las rotaciones aplicadas

/* INSERCION ABB (recursiva, sin auto-balanceo). Se pasa el puntero por (Nodo*&), al llegar a
un nullptr, se engancha el nodo nuevo directamente en el puntero del padre.*/

int insertar(Nodo*& nodo, int valor, int nivel) {
    if (nodo == nullptr) { // Caso base: hueco libre
        if (nivel > MAX_NIVELES) return LIMITE_NIVELES;
        nodo = new Nodo(valor); // Memoria dinamica
        return INSERTADO;
    }
    if (valor == nodo->valor) return DUPLICADO; // No se repiten

    if (valor < nodo->valor) // Menor -> izquierda
        return insertar(nodo->izq, valor, nivel + 1);
    else // Mayor -> derecha
        return insertar(nodo->der, valor, nivel + 1);
}

// MINIMO de un subarbol: el nodo mas a la izquierda. Se usa para encontrar el SUCESOR INORDEN.
Nodo* minimo(Nodo* nodo) {
    while (nodo->izq != nullptr)
        nodo = nodo->izq;
    return nodo;
}

/* ELIMINACION ABB (recursiva). Tres casos:
1) Hoja (0 hijos) -> se borra y el padre apunta a nullptr.
2) Un solo hijo -> el hijo "sube" y ocupa su lugar.
3) Dos hijos -> se copia el SUCESOR INORDEN (el menor del subarbol derecho) en el nodo, y luego se elimina ese
sucesor del subarbol derecho (el sucesor tiene a lo sumo un hijo derecho, asi que cae en el caso 1 o 2).
Devuelve true si el valor existia.*/

bool eliminar(Nodo*& nodo, int valor) {
    if (nodo == nullptr) return false; // No se encontro

    if (valor < nodo->valor) return eliminar(nodo->izq, valor);
    if (valor > nodo->valor) return eliminar(nodo->der, valor);

    if (nodo->izq == nullptr && nodo->der == nullptr) { // Caso 1
        delete nodo;
        nodo = nullptr; // El padre queda apuntando a nada
    }
    else if (nodo->izq == nullptr) { // Caso 2 (solo der)
        Nodo* temp = nodo;
        nodo = nodo->der; // El hijo derecho sube
        delete temp;
    }
    else if (nodo->der == nullptr) { // Caso 2 (solo izq)
        Nodo* temp = nodo;
        nodo = nodo->izq; // El hijo izquierdo sube
        delete temp;
    }
    else { // Caso 3
        Nodo* sucesor = minimo(nodo->der); // Menor del subarbol derecho
        nodo->valor = sucesor->valor; // Copiamos su valor
        eliminar(nodo->der, sucesor->valor); // Borramos el sucesor original
    }
    return true;
}

// ALTURA (recursiva): 1 + la mayor altura entre sus dos hijos.
int altura(Nodo* nodo) {
    if (nodo == nullptr) return 0;
    int hIzq = altura(nodo->izq);
    int hDer = altura(nodo->der);
    return 1 + (hIzq > hDer ? hIzq : hDer);
}

int contar(Nodo* nodo) {
    if (nodo == nullptr) return 0;
    return 1 + contar(nodo->izq) + contar(nodo->der);
}

/* ROTACIONES. Cada una recibe la raiz del subarbol desbalanceado y DEVUELVE la nueva raiz de ese subarbol.
Las rotaciones mantienen el orden del ABB (el inorden no cambia).

Rotacion SIMPLE a la DERECHA (caso LL: carga izquierda-izquierda)
          z                y
         /               /   \
        y       -->     x     z
       / \                   /
      x   T2               T2
*/
Nodo* rotarDerecha(Nodo* z) {
    Nodo* y  = z->izq;
    Nodo* T2 = y->der;
    y->der = z; // z baja a la derecha de y
    z->izq = T2; // el subarbol T2 pasa a ser hijo izquierdo de z
    return y; // y es la nueva raiz del subarbol
}

/* Rotacion SIMPLE a la IZQUIERDA (caso RR: carga derecha-derecha)
      z                    y
       \                 /   \
        y       -->     z     x
       / \               \
     T2   x               T2
*/
Nodo* rotarIzquierda(Nodo* z) {
    Nodo* y  = z->der;
    Nodo* T2 = y->izq;
    y->izq = z; // z baja a la izquierda de y
    z->der = T2; // T2 pasa a ser hijo derecho de z
    return y;
}

/* Corrige UN nodo con |FE| > 1 eligiendo la rotacion adecuada:
FE = +2 y FE(hijo izq) >= 0  -> LL -> rotacion simple derecha
FE = +2 y FE(hijo izq) <  0  -> LR -> doble izquierda-derecha
FE = -2 y FE(hijo der) <= 0  -> RR -> rotacion simple izquierda
FE = -2 y FE(hijo der) >  0  -> RL -> doble derecha-izquierda*/
Nodo* corregirNodo(Nodo* nodo) {
    int fe = factorEquilibrio(nodo);
    std::string v = std::to_string(nodo->valor);

    if (fe > 1) { // Pesado a la izquierda
        if (factorEquilibrio(nodo->izq) >= 0) {
            anotar("Simple Derecha (LL) en " + v);
            return rotarDerecha(nodo);
        } else {
            anotar("Doble Izq-Der (LR) en " + v);
            nodo->izq = rotarIzquierda(nodo->izq); // 1ro: convierte LR en LL
            return rotarDerecha(nodo); // 2do: resuelve LL
        }
    }
    if (fe < -1) { // Pesado a la derecha
        if (factorEquilibrio(nodo->der) <= 0) {
            anotar("Simple Izquierda (RR) en " + v);
            return rotarIzquierda(nodo);
        } else {
            anotar("Doble Der-Izq (RL) en " + v);
            nodo->der = rotarDerecha(nodo->der); // 1ro: convierte RL en RR
            return rotarIzquierda(nodo); // 2do: resuelve RR
        }
    }
    return nodo;
}

/* BALANCEO (recursivo, de ABAJO hacia ARRIBA = postorden): primero se balancean los hijos y despues el nodo actual.
Como el arbol NO se balanceo al insertar, un nodo puede tener |FE| mayor que 2; por eso se repite (while) hasta que quede bien,
re-balanceando los hijos tras cada rotacion.*/
Nodo* balancear(Nodo* nodo) {
    if (nodo == nullptr) return nullptr;
    nodo->izq = balancear(nodo->izq);
    nodo->der = balancear(nodo->der);

    int fe = factorEquilibrio(nodo);
    while (fe > 1 || fe < -1) {
        nodo = corregirNodo(nodo);
        nodo->izq = balancear(nodo->izq);
        nodo->der = balancear(nodo->der);
        fe = factorEquilibrio(nodo);
    }
    return nodo;
}

bool esAVL(Nodo* nodo) {
    if (nodo == nullptr) return true;
    int fe = factorEquilibrio(nodo);
    if (fe > 1 || fe < -1) return false;
    return esAVL(nodo->izq) && esAVL(nodo->der);
}

};

#endif
