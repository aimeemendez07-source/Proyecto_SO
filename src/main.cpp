//Simulador de colocacion de memoria y Round Robin
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include "raylib.h"
#include "Procesos.h"
#include "PrimerAjuste.h"
#include "Buddy_system.h"
#include "RoundRobin.h"
#include "VistaSimulador.h"
using namespace std;

vector<int> llegadas(1, 0);   // llegadas[id] = instante en que el proceso entro a memoria

//configuracion predeterminada
struct Config {
    int alg = 1;
    int memMB = 4;
    int quantum = 5;
    int maxMem = 1024;
    int maxCuanto = 100;
};

//colores para los procesos
Color paleta[10] = {
    { 255, 138, 128, 255 }, { 129, 212, 250, 255 }, { 174, 213, 129, 255 }, 
    { 255, 204, 128, 255 }, { 179, 157, 219, 255 }, { 255, 245, 157, 255 }, 
    { 128, 222, 234, 255 }, { 244, 143, 177, 255 }, { 197, 202, 233, 255 }, 
    { 215, 204, 200, 255 }
};

int inputActivo=0;
string textoInput="";

//botones
bool boton(Rectangle r, const char* txt, bool sel = false) {
    Vector2 m = GetMousePosition();
    //hover significa pasar el cursos por encima o flotar
    bool hover = CheckCollisionPointRec(m, r);
    Color fondo = sel ? SKYBLUE : (hover ? Color{230, 230, 250, 255} : RAYWHITE);
    DrawRectangleRounded(r, 0.3f, 10, fondo);
    DrawRectangleRoundedLines(r, 0.3f, 10, sel ? DARKBLUE : GRAY);
    int w = MeasureText(txt, 16);
    DrawText(txt, (int)(r.x + (r.width - w) / 2), (int)(r.y + (r.height - 16) / 2), 16, sel ? DARKBLUE : BLACK);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void dibujarInput(int id, const char* txt, int& valor, int min, int max, int y) {
    DrawText(txt, 60, y + 5, 18, DARKGRAY);
    Rectangle caja = { 650, (float)y - 4, 120, 34 };
    bool hover = CheckCollisionPointRec(GetMousePosition(), caja);
    // Detectar clic del mouse para activar o desactivar la caja
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (hover) {
            if (inputActivo != id) {
                inputActivo = id;
                textoInput = ""; // Limpiar la caja al entrar para escribir un valor nuevo
            }
        } else {
            if (inputActivo == id) {
                // Guardar el valor si se hace clic fuera de la caja
                if (!textoInput.empty()) {
                    int nuevoValor = stoi(textoInput);
                    if (nuevoValor >= min && nuevoValor <= max) valor = nuevoValor;
                    else valor = (nuevoValor < min) ? min : max; 
                }
                inputActivo = 0;
            }
        }
    }
    // Captura de teclado mientras la caja esté activa
    if (inputActivo == id) {
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= '0' && key <= '9' && textoInput.length() < 5) textoInput += (char)key;
            key = GetCharPressed();
        }
        // Borrar caracteres con Backspace
        if (IsKeyPressed(KEY_BACKSPACE) && !textoInput.empty()) textoInput.pop_back();
        // Guardar y cerrar la caja al presionar Enter
        if (IsKeyPressed(KEY_ENTER)) {
            if (!textoInput.empty()) {
                int nuevoValor = stoi(textoInput);
                if (nuevoValor >= min && nuevoValor <= max) valor = nuevoValor;
                else valor = (nuevoValor < min) ? min : max;
            }
            inputActivo = 0;
        }
    }

    //Dibujo visual de la caja
    Color colorCaja = (inputActivo == id) ? LIGHTGRAY : (hover ? Color{240, 240, 240, 255} : RAYWHITE);
    DrawRectangleRounded(caja, 0.2f, 8, colorCaja);
    DrawRectangleRoundedLines(caja, 0.2f, 8, (inputActivo == id) ? DARKBLUE : GRAY);
    
    string mostrar = "";
    if (inputActivo == id) {
        mostrar = textoInput;
        if ((int)(GetTime() * 2) % 2 == 0) mostrar += "|"; 
    } else {
        mostrar = to_string(valor);
    }
    
    int anchoTexto = MeasureText(mostrar.c_str(), 20);
    DrawText(mostrar.c_str(), caja.x + (caja.width - anchoTexto) / 2, caja.y + 7, 20, DARKBLUE);
}

//Pantalla de configuracion de parametros
//devuelve 'true' cuando el usuari presiona "INICIAR SIMULACION"
bool pantallaConfig(Config &c) {
    DrawText("SIMULADOR DE MEMORIA Y ROUND ROBIN", 60, 40, 30, DARKBLUE);
    DrawText("Configuración de parámetros", 60, 85, 20, GRAY);
    // Selección de algoritmo
    DrawText("Algoritmo de colocación", 60, 150, 18, DARKGRAY);
    if (boton({ 500, 145, 150, 34 }, "Primer ajuste", c.alg == 1)) { c.alg = 1; inputActivo = 0; }
    if (boton({ 670, 145, 150, 34 }, "Buddy System", c.alg == 2)) { c.alg = 2; inputActivo = 0; }
    // Selección de tamaño de memoria
    DrawText("Tamaño de la memoria", 60, 210, 18, DARKGRAY);
    if (boton({ 500, 205, 80, 34 }, "1 MB", c.memMB == 1)) { c.memMB = 1; inputActivo = 0; }
    if (boton({ 590, 205, 80, 34 }, "4 MB", c.memMB == 4)) { c.memMB = 4; inputActivo = 0; }
    if (boton({ 680, 205, 80, 34 }, "8 MB", c.memMB == 8)) { c.memMB = 8; inputActivo = 0; }
    //el tamaño máximo de proceso no puede superar el tamaño total de la memoria
    if (c.maxMem > c.memMB * 1024) c.maxMem = c.memMB * 1024;
    // Cajas de texto para los parámetros numéricos
    dibujarInput(1, "Quantum del sistema", c.quantum, 1, 100, 270);
    dibujarInput(2, "Tamaño máximo de memoria de proceso (KB)", c.maxMem, 32, c.memMB * 1024, 330);
    dibujarInput(3, "Tamaño máximo del quantum por proceso", c.maxCuanto, 1, 100, 390);

    Rectangle btnIniciar = { 300, 480, 300, 50 };
    bool click = CheckCollisionPointRec(GetMousePosition(), btnIniciar) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    if (click) {
        if (inputActivo == 1 && !textoInput.empty()) {
            int v = stoi(textoInput); c.quantum = (v < 1) ? 1 : (v > 100 ? 100 : v);
        }
        if (inputActivo == 2 && !textoInput.empty()) {
            int v = stoi(textoInput); c.maxMem = (v < 32) ? 32 : (v > c.memMB * 1024 ? c.memMB * 1024 : v);
        }
        if (inputActivo == 3 && !textoInput.empty()) {
            int v = stoi(textoInput); c.maxCuanto = (v < 1) ? 1 : (v > 100 ? 100 : v);
        }
        inputActivo = 0; 

        //validacion final de maxMem
        if (c.maxMem > c.memMB * 1024) c.maxMem = c.memMB * 1024;
    }

    boton(btnIniciar, "INICIAR SIMULACIÓN");
    return click;
}

// Genera un proceso aleatorio con base en los parametros
Proceso* nuevoProceso(int id, int maxMem, int maxCuanto){
    llegadas.push_back(0);
    //tamaño será aleatorio entre 32 y maxMen
    int tam = (rand() % (maxMem - 32 + 1))+ 32;
    //quantum también será aleatorio (mínimo 1)
    int tiempo = (rand() % (maxCuanto) + 1);
    return new Proceso(id, tam, tiempo);
}

int main(){
    srand(time(0));
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(900,620, "Simulador SO");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    int estado = 0;//0 = Configuración, 1 = Simulación
    Config cfg;
    // Punteros a los componentes de la simulación (se crean al iniciar)
    PrimerAjuste* ajuste = nullptr;
    BuddySystem* buddy = nullptr;
    RoundRobin* rr = nullptr;
    VistaSimulador vista;
    // Variables de estado de la simulación
    int idSig = 1;
    Proceso* pendiente = nullptr;
    Proceso* terminado = nullptr;
    int reloj = 0, ciclo = 0, atendidos = 0, sumaAtencion = 0;
    bool pausado = false;
    float timer = 0.0f;
    float velocidad = 1.0f;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{245, 247, 250, 255});
        //Estado 0 = Pantalla de configuracion
        if (estado == 0) {
            if (pantallaConfig(cfg)) {
                // Si por alguna razón ya había una simulación, se limpia
                if (ajuste) delete ajuste;
                if (buddy) delete buddy;
                if (rr) delete rr;
                if (pendiente) delete pendiente;
                if (terminado) delete terminado;
                // Inicialización de los algoritmos con los parámetros elegidos
                ajuste = new PrimerAjuste(cfg.memMB * 1024);
                buddy = new BuddySystem(cfg.memMB * 1024);
                rr = new RoundRobin(cfg.quantum);
                
                idSig = 1;
                llegadas.clear();
                llegadas.push_back(0);
                pendiente = nuevoProceso(idSig++, cfg.maxMem, cfg.maxCuanto);
                ciclo = atendidos = sumaAtencion = reloj = 0;
                estado = 1; //cambio a la pantalla de simulacion
            }
        } else {
            //Estado 1 = Simulacion
            // ESC para volver a configuración
            if (IsKeyPressed(KEY_ESCAPE)) {
                estado = 0;
                pausado = false;
                // Se limpiará al iniciar la nueva simulación
            }

            // Flechitas Izquierda/Derecha para velocidad
            if (IsKeyDown(KEY_RIGHT)) velocidad += 0.05f;
            if (IsKeyDown(KEY_LEFT)) velocidad -= 0.05f;
            if (velocidad < 0.1f) velocidad = 0.1f;
            if (velocidad > 5.0f) velocidad = 5.0f;
            //Pausar/Reanudar con la barra espaciadora
            if (IsKeyPressed(KEY_SPACE)) pausado = !pausado;
            
            if (!pausado && estado == 1) {
                timer += GetFrameTime();
                // Se ejecuta un "ciclo" cada cierto tiempo (dependiendo de la velocidad)
                if (timer >= (1.0f / velocidad)) {
                    timer = 0.0f;
                    ciclo++;
                    //liberar el proceso que terminó en el ciclo anterior
                    if (terminado) {
                        rr->setEnEjecucion(nullptr);
                        if (cfg.alg == 2) buddy->liberar(terminado->getID());
                        else {
                            ajuste->liberar(terminado->getID());
                            ajuste->juntarHuecos();
                        }
                        rr->setEnEjecucion(nullptr);
                        delete terminado;
                        terminado = nullptr;
                    }
                    // Intentar ingresar el proceso pendiente a la memoria
                    bool entro = (cfg.alg == 2) ? buddy->asignar(pendiente) : ajuste->asignar(pendiente);
                    if (entro) {
                        llegadas[pendiente->getID()] = reloj;
                        rr->agregar(pendiente);
                        pendiente = nuevoProceso(idSig++, cfg.maxMem, cfg.maxCuanto);
                    }
                    // Ejecutar un proceso de la cola de Round Robin
                    if (!rr->vacio()) {
                        int usado = 0;
                        Proceso* p = rr->ejecutar(usado);
                        reloj += usado;
                        //Si el proceso terminó, se actualizan las estadisticas y en el siguiente ciclo se libera
                        if (p->terminado()) {
                            atendidos++;
                            sumaAtencion += (reloj - llegadas[p->getID()]);
                            terminado = p;
                        }
                    } else reloj++; // Si no hay procesos, el reloj sigue avanzando
                }
            }
            // Dibujar la interfaz de simulación
            if (estado == 1) {
                float tMedio = atendidos > 0 ? (float)sumaAtencion / atendidos : 0.0f;
                vista.dibujar(cfg.memMB * 1024, *ajuste, *buddy, cfg.alg, *rr, ciclo, atendidos, tMedio, velocidad);
            }
        }
        EndDrawing();
    }
    //Limpieza final para evitar fuga de memoria
    if(terminado){ delete terminado; terminado = nullptr; } 
    if (pendiente) { delete pendiente; pendiente = nullptr; }
    if (ajuste){ delete ajuste; ajuste = nullptr; }
    if (buddy) { delete buddy; buddy = nullptr; }
    if (rr) { delete rr; rr = nullptr; }
    CloseWindow();
    return 0;
}
