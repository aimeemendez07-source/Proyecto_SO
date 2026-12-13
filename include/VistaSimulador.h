#pragma once
#include "raylib.h"
#include "PrimerAjuste.h"
#include "Buddy_system.h"
#include "RoundRobin.h"

class VistaSimulador {
public:
    VistaSimulador();
    void dibujar(int memoriaTotal, PrimerAjuste& ajuste, BuddySystem& buddy, int algElegido,
                 RoundRobin& rr, int ciclos, int atendidos, float tiempoMedio, float velocidad);
private:
    void dibujarMemoria(int x, int y, int ancho, int total, PrimerAjuste& ajuste, BuddySystem& buddy, int alg);
    void dibujarCola(int x, int y, RoundRobin& rr);
    void dibujarTarjetaProceso(int x, int y, Proceso* p);
    float velocidadActual;
};