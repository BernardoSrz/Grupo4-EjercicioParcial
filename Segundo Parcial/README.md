# Programa Segundo Parcial
# Árbol ABB con balanceo manual a AVL

Programa de **Estructura de Datos** en C++ con interfaz 100% visual (**raylib**), desarrollado en **Code::Blocks** (Windows).

**Integrantes:**
- Suárez Bernardo: estructura del nodo `Nodo.h`, parte de `Arbol.h`: inserción, eliminación, altura, FE.
- Ñacato Angie: recorridos y ancho, rotaciones y balanceo AVL (`Arbol.h`).
- Yánez José: interfaz (`main.cpp`), guía de instalación.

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
1. Instalar Code::Blocks 25.03 (mingw) y raylib 5.5 en `C:\raylib`:

Para compilar y ejecutar el proyecto de forma visual sin errores:

a. **Descargar raylib:** [github.com/raysan5/raylib/releases](https://github.com/raysan5/raylib/releases), buscar la versión **5.5** y descargar el archivo **`raylib-5.5_win64_mingw-w64.zip`**.
b. **Ubicar la carpeta en `C:\`:** Descomprime el archivo, renombrar la carpeta principal a `raylib` y moverla directamente al disco `C:\`.
   * *Importante (evitar carpetas duplicadas):* Debe quedar así:
     * `C:\raylib\include\raylib.h`
     * `C:\raylib\lib\libraylib.a`
c. **Compilador actualizado:** se requiere un compilador MinGW moderno (GCC 11 o superior). Se puede usar **Code::Blocks 25.03 (mingw)**, o en versiones anteriores, ir a *Settings → Compiler… → Toolchain executables* y cambiar la ruta a un MinGW más reciente (por ejemplo, `C:\msys64\mingw64` sin `\bin`).

*(No es necesario copiar ningún archivo `.dll`; la librería queda enlazada dentro del ejecutable `.exe`).*

2. Abrir `ArbolAVL.cbp` y presionar **F9**.