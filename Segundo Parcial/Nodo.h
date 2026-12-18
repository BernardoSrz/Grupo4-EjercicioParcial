#ifndef NODO_H
#define NODO_H

struct Nodo {
    int valor; // dato que guarda el nodo
    Nodo* izq; // puntero al hijo izquierdo (valores menores)
    Nodo* der; // puntero al hijo derecho  (valores mayores)

    Nodo(int v) { // constructor: nodo nuevo nace como hoja, sus dos punteros empiezan en nullptr
        valor = v;
        izq = nullptr;
        der = nullptr;
    }
};

#endif
