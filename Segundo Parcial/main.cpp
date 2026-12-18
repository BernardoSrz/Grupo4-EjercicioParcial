#include "raylib.h"
#include "Arbol.h"
#include <string>
#include <vector>
#include <cstdlib>   // atoi

// ---------------- Configuracion de la ventana ----------------
const int ANCHO_VENTANA = 1280;
const int ALTO_VENTANA  = 720;
const int ANCHO_PANEL   = 320;  // Panel izquierdo con el menu
const int RADIO_NODO    = 23;
const int SEPARACION_Y  = 100; // Distancia vertical entre niveles

// ---------------- Estado de la interfaz ----------------
Arbol arbol;
std::string entrada = "";  // Lo que el usuario escribe
std::string mensaje = "Escribe un numero y presiona Insertar.";
Color colorMensaje = DARKGRAY;

std::string nombreRecorrido = "";   // "Preorden", "Inorden", ...
std::vector<int> recorrido; // Orden de visita
int   pasoAnimacion = 0;  // Cuantos nodos ya se resaltaron
float temporizador  = 0.0f;

// Dibuja un boton y devuelve true si se le hizo clic en este frame
bool boton(Rectangle r, const char* texto, Color color) {
    Vector2 mouse = GetMousePosition();
    bool encima = CheckCollisionPointRec(mouse, r);

    DrawRectangleRec(r, encima ? Fade(color, 0.75f) : color);
    DrawRectangleLinesEx(r, 2, DARKGRAY);
    int anchoTexto = MeasureText(texto, 20);
    DrawText(texto, (int)(r.x + (r.width - anchoTexto) / 2),
             (int)(r.y + (r.height - 20) / 2), 20, WHITE);

    return encima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Dibuja texto largo partiendolo en varias lineas (por espacios)
void textoAjustado(const std::string& texto, int x, int y, int anchoMax,
                   int tam, Color color) {
    std::string linea = "", palabra = "";
    for (size_t i = 0; i <= texto.size(); i++) {
        if (i == texto.size() || texto[i] == ' ') {
            std::string prueba = linea.empty() ? palabra : linea + " " + palabra;
            if (MeasureText(prueba.c_str(), tam) > anchoMax && !linea.empty()) {
                DrawText(linea.c_str(), x, y, tam, color);
                y += tam + 4;
                linea = palabra;
            } else {
                linea = prueba;
            }
            palabra = "";
        } else {
            palabra += texto[i];
        }
    }
    if (!linea.empty()) DrawText(linea.c_str(), x, y, tam, color);
}

// Devuelve la posicion de "valor" dentro de lo ya visitado (o -1)
int indiceVisita(int valor) {
    for (int i = 0; i < pasoAnimacion && i < (int)recorrido.size(); i++)
        if (recorrido[i] == valor) return i;
    return -1;
}

// Dibujo RECURSIVO del arbol. Cada hijo se dibuja a la mitad de la
// separacion horizontal del padre, asi los subarboles no se cruzan.
void dibujarArbol(Nodo* nodo, int x, int y, int separacion) {
    if (nodo == nullptr) return;

    // 1) Lineas hacia los hijos (se dibujan primero para quedar detras)
    if (nodo->izq != nullptr) {
        DrawLineEx({(float)x, (float)y},
                   {(float)(x - separacion), (float)(y + SEPARACION_Y)}, 2, GRAY);
        dibujarArbol(nodo->izq, x - separacion, y + SEPARACION_Y, separacion / 2);
    }
    if (nodo->der != nullptr) {
        DrawLineEx({(float)x, (float)y},
                   {(float)(x + separacion), (float)(y + SEPARACION_Y)}, 2, GRAY);
        dibujarArbol(nodo->der, x + separacion, y + SEPARACION_Y, separacion / 2);
    }

    // 2) Circulo del nodo (color segun el recorrido animado)
    Color relleno = SKYBLUE;
    int visita = indiceVisita(nodo->valor);
    if (visita >= 0)                 relleno = ORANGE; // ya visitado
    if (visita >= 0 && visita == pasoAnimacion - 1) relleno = RED;  // visitado ahora

    DrawCircle(x, y, RADIO_NODO, relleno);
    DrawCircleLines(x, y, RADIO_NODO, DARKBLUE);

    std::string valor = std::to_string(nodo->valor);
    int ancho = MeasureText(valor.c_str(), 18);
    DrawText(valor.c_str(), x - ancho / 2, y - 9, 18, BLACK);

    // 3) Factor de equilibrio en tiempo real (rojo si |FE| > 1)
    int fe = arbol.factorEquilibrio(nodo);
    std::string textoFE = "FE:" + std::string(fe > 0 ? "+" : "") + std::to_string(fe);
    Color colorFE = (fe > 1 || fe < -1) ? RED : DARKGREEN;
    DrawText(textoFE.c_str(), x + RADIO_NODO - 6, y - RADIO_NODO - 15, 14, colorFE);
}

// Prepara un recorrido para mostrarlo y animarlo
void iniciarRecorrido(const std::string& nombre, std::vector<int> valores) {
    nombreRecorrido = nombre;
    recorrido = valores;
    pasoAnimacion = 0;
    temporizador = 0.0f;
    if (valores.empty()) {
        mensaje = "El arbol esta vacio.";
        colorMensaje = MAROON;
    }
}

// Al modificar el arbol, el recorrido mostrado deja de ser valido
void borrarRecorrido() {
    nombreRecorrido = "";
    recorrido.clear();
    pasoAnimacion = 0;
}

// Valida el campo de texto. Devuelve true y deja el numero en 'numero'
bool leerEntrada(int& numero) {
    if (entrada.empty() || entrada == "-") {
        mensaje = "Valor no valido: escribe un numero entero.";
        colorMensaje = RED;
        return false;
    }
    numero = atoi(entrada.c_str());
    return true;
}

int main() {
    InitWindow(ANCHO_VENTANA, ALTO_VENTANA, "Arbol ABB con balanceo manual a AVL");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // ================= ENTRADA DE TECLADO =================
        // Solo se aceptan digitos y un '-' inicial. Maximo 3 digitos
        // (rango -999 a 999) para que el numero quepa en el circulo.
        int tecla = GetCharPressed();
        while (tecla > 0) {
            int digitos = (int)entrada.size() - (entrada.size() > 0 && entrada[0] == '-' ? 1 : 0);
            if (tecla >= '0' && tecla <= '9' && digitos < 3) entrada += (char)tecla;
            if (tecla == '-' && entrada.empty())               entrada += '-';
            tecla = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !entrada.empty()) entrada.pop_back();
        bool enter = IsKeyPressed(KEY_ENTER);

        // ================= ANIMACION DEL RECORRIDO =================
        // Cada 0.6 segundos se resalta el siguiente nodo visitado.
        if (pasoAnimacion < (int)recorrido.size()) {
            temporizador += GetFrameTime();
            if (temporizador >= 0.6f) {
                temporizador = 0.0f;
                pasoAnimacion++;
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // ================= PANEL IZQUIERDO (MENU) =================
        DrawRectangle(0, 0, ANCHO_PANEL, ALTO_VENTANA, Fade(LIGHTGRAY, 0.5f));
        DrawText("ARBOL ABB -> AVL", 20, 15, 26, DARKBLUE);

        // Campo de texto
        DrawText("Valor (-999 a 999):", 20, 55, 18, DARKGRAY);
        Rectangle caja = {20, 78, 280, 38};
        DrawRectangleRec(caja, WHITE);
        DrawRectangleLinesEx(caja, 2, DARKBLUE);
        std::string mostrar = entrada;
        if (((int)(GetTime() * 2)) % 2 == 0) mostrar += "_";   // Cursor parpadeante
        DrawText(mostrar.c_str(), 30, 87, 22, BLACK);

        // Botones de insercion y eliminacion
        int numero;
        if (boton({20, 125, 135, 40}, "Insertar", DARKGREEN) || enter) {
            if (leerEntrada(numero)) {
                int r = arbol.insertar(numero);
                if (r == INSERTADO) {
                    mensaje = "Insertado " + std::to_string(numero) + " (como ABB, sin balancear).";
                    colorMensaje = DARKGREEN;
                } else if (r == DUPLICADO) {
                    mensaje = "El " + std::to_string(numero) + " ya existe: no se permiten duplicados.";
                    colorMensaje = RED;
                } else {
                    mensaje = "Limite de " + std::to_string(MAX_NIVELES) +
                              " niveles alcanzado. Balancea o elimina nodos.";
                    colorMensaje = RED;
                }
                entrada = "";
                borrarRecorrido();
            }
        }
        if (boton({165, 125, 135, 40}, "Eliminar", MAROON)) {
            if (leerEntrada(numero)) {
                if (arbol.eliminar(numero)) {
                    mensaje = "Eliminado " + std::to_string(numero) + ".";
                    colorMensaje = DARKGREEN;
                } else {
                    mensaje = "El " + std::to_string(numero) + " no existe en el arbol.";
                    colorMensaje = RED;
                }
                entrada = "";
                borrarRecorrido();
            }
        }

        // Balanceo manual
        if (boton({20, 175, 280, 44}, "Balancear arbol (AVL)", PURPLE)) {
            if (arbol.estaVacio()) {
                mensaje = "El arbol esta vacio.";
                colorMensaje = MAROON;
            } else {
                mensaje = arbol.balancearArbol();
                colorMensaje = DARKPURPLE;
            }
            borrarRecorrido();
        }

        // Recorridos
        DrawText("Recorridos:", 20, 232, 18, DARKGRAY);
        if (boton({20, 255, 135, 38}, "Preorden", DARKBLUE))
            iniciarRecorrido("Preorden", arbol.recorridoPreorden());
        if (boton({165, 255, 135, 38}, "Inorden", DARKBLUE))
            iniciarRecorrido("Inorden", arbol.recorridoInorden());
        if (boton({20, 300, 135, 38}, "Postorden", DARKBLUE))
            iniciarRecorrido("Postorden", arbol.recorridoPostorden());
        if (boton({165, 300, 135, 38}, "Por niveles", DARKBLUE))
            iniciarRecorrido("Por niveles", arbol.recorridoPorNiveles());

        // Limpiar
        if (boton({20, 350, 280, 40}, "Limpiar arbol", GRAY)) {
            arbol.limpiar();
            borrarRecorrido();
            mensaje = "Arbol vaciado y memoria liberada.";
            colorMensaje = DARKGRAY;
        }

        // ================= METRICAS EN TIEMPO REAL =================
        DrawText("Metricas:", 20, 410, 20, DARKBLUE);
        DrawText(TextFormat("Altura (niveles): %d", arbol.altura()), 20, 438, 18, BLACK);
        DrawText(TextFormat("Ancho maximo: %d", arbol.anchoMaximo()), 20, 462, 18, BLACK);
        DrawText(TextFormat("Cantidad de nodos: %d", arbol.cantidadNodos()), 20, 486, 18, BLACK);
        if (arbol.estaVacio())
            DrawText("Estado: vacio", 20, 510, 18, GRAY);
        else if (arbol.esAVL())
            DrawText("Estado: balanceado (AVL)", 20, 510, 18, DARKGREEN);
        else
            DrawText("Estado: DESBALANCEADO", 20, 510, 18, RED);

        DrawText("Convencion:", 20, 555, 18, DARKBLUE);
        DrawText("FE = h(izq) - h(der)", 20, 578, 18, BLACK);
        DrawText("Rojo = |FE| > 1 (desbalanceado)", 20, 600, 16, RED);
        DrawText(TextFormat("Limite: %d niveles (max 31 nodos)", MAX_NIVELES), 20, 640, 16, DARKGRAY);
        DrawText("Enter = Insertar", 20, 662, 16, DARKGRAY);

        // ================= AREA DEL ARBOL =================
        int centroX = ANCHO_PANEL + (ANCHO_VENTANA - ANCHO_PANEL) / 2;
        if (arbol.estaVacio())
            DrawText("(arbol vacio)", centroX - 70, 250, 24, LIGHTGRAY);
        else
            dibujarArbol(arbol.getRaiz(), centroX, 75, 220);

        // ================= RESULTADOS (parte inferior) =================
        DrawLine(ANCHO_PANEL, 545, ANCHO_VENTANA, 545, LIGHTGRAY);
        int xTexto = ANCHO_PANEL + 15;
        int anchoTexto = ANCHO_VENTANA - ANCHO_PANEL - 30;
        if (!nombreRecorrido.empty() && !recorrido.empty()) {
            DrawText(("Recorrido " + nombreRecorrido + ":").c_str(), xTexto, 555, 20, DARKBLUE);
            textoAjustado(Arbol::aTexto(recorrido), xTexto, 580, anchoTexto, 20, BLACK);
        }
        textoAjustado(mensaje, xTexto, 650, anchoTexto, 20, colorMensaje);

        EndDrawing();
    }

    CloseWindow();   // El destructor de 'arbol' libera los nodos al salir
    return 0;
}
