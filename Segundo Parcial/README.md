# Programa Segundo Parcial
# Árbol ABB con balanceo manual a AVL

Programa de **Estructura de Datos** en C++ con interfaz 100% visual (**raylib**), desarrollado en **Code::Blocks** (Windows).

**Integrantes:**
- Suárez Bernardo: estructura del nodo y ABB (`Nodo.h`, `Arbol.h`): inserción, eliminación, altura, FE, recorridos y ancho.
- Yánez José: rotaciones y balanceo AVL (`Arbol.h`) e interfaz base (`main.cpp`)
- Ñacato Angie: interfaz (`main.cpp`), guía de instalación.

## Funcionalidades
- Inserción como ABB normal (sin auto-balanceo), sin duplicados.
- Eliminación; con dos hijos se usa el **sucesor inorden**.
- Dibujo del árbol con el **factor de equilibrio** de cada nodo (FE = h(izq) − h(der)).
- Botón **Balancear árbol (AVL)**: rotaciones simples (LL, RR) y dobles (LR, RL).
- Recorridos Preorden, Inorden, Postorden y Por niveles (`Nodo -> Nodo -> Nodo`).
- Métricas: altura y ancho máximo.
- **Límite: 5 niveles (máx. 31 nodos), valores de −999 a 999.**

## Estructura
| Archivo                       | Contenido 
| `Nodo.h`                      | Estructura del nodo
| `Arbol.h`                     | Lógica pura del árbol (sin gráficos)
| `main.cpp`                    | Interfaz visual con raylib
| `ArbolAVL.cbp`                | Proyecto de Code::Blocks ya configurado (raylib en `C:\raylib`)

## Cómo compilar
1. Instalar Code::Blocks 25.03 (mingw) y raylib 5.5 en `C:\raylib`.
2. Abrir `ArbolAVL.cbp` y presionar **F9**.