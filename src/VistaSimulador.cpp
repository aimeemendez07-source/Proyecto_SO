#include "VistaSimulador.h"

extern Color paleta[10];

void dibujarTarjeta(Rectangle r, const char* titulo, Color colorBorde) {
    DrawRectangleRounded(r, 0.08f, 12, RAYWHITE);
    DrawRectangleRoundedLines(r, 0.08f, 12, colorBorde);
    DrawText(titulo, (int)r.x + 15, (int)r.y + 10, 18, DARKGRAY);
}

VistaSimulador::VistaSimulador() : velocidadActual(1.0f) {}

void VistaSimulador::dibujar(int memoriaTotal, PrimerAjuste& ajuste, BuddySystem& buddy, int alg,
                             RoundRobin& rr, int ciclos, int atendidos, float tMedio, float velocidad) {
    velocidadActual = velocidad;

    DrawRectangleGradientV(0, 0, 900, 620, Color{245, 247, 250, 255}, Color{220, 230, 245, 255});

    DrawText("SIMULADOR DE MEMORIA", 30, 20, 26, DARKBLUE);
    DrawText("Round Robin + Colocación", 30, 48, 16, GRAY);

    Rectangle cardMem = { 25, 80, 850, 130 };
    dibujarTarjeta(cardMem, "Memoria", GRAY);
    dibujarMemoria(40, 115, 820, memoriaTotal, ajuste, buddy, alg);

    Rectangle cardCpu = { 25, 225, 410, 110 };
    dibujarTarjeta(cardCpu, "CPU - Proceso en ejecución", GRAY);
    Proceso* enEj = rr.getEnEjecucion();
    if (enEj) {
        Color c = paleta[enEj->getID() % 10];
        DrawRectangleRounded({40, 260, 380, 55}, 0.2f, 10, c);
        DrawText(TextFormat("P%d  |  %d KB  |  Restante: %d", enEj->getID(), enEj->getTam(), enEj->gettiempoRestante()),
                 55, 278, 18, BLACK);
    } else {
        DrawText("CPU inactiva", 50, 275, 18, GRAY);
    }

    Rectangle cardCola = { 450, 225, 425, 110 };
    dibujarTarjeta(cardCola, "Cola de listos", GRAY);
    dibujarCola(465, 260, rr);

    Rectangle cardStats = { 25, 350, 850, 90 };
    dibujarTarjeta(cardStats, "Estadísticas", GRAY);
    DrawText(TextFormat("Ciclos: %d", ciclos), 50, 385, 20, DARKGRAY);
    DrawText(TextFormat("Atendidos: %d", atendidos), 250, 385, 20, DARKGRAY);
    DrawText(TextFormat("Tiempo medio: %.2f", tMedio), 500, 385, 20, DARKGRAY);

    Rectangle cardCtrl = { 25, 455, 850, 140 };
    dibujarTarjeta(cardCtrl, "Controles", GRAY);

    DrawText("Velocidad", 50, 490, 18, DARKGRAY);
    DrawRectangleRounded({ 50, 520, 300, 12 }, 0.5f, 8, LIGHTGRAY);
    float pct = (velocidadActual - 0.1f) / 4.9f;
    if (pct < 0) pct = 0; 
    if (pct > 1) pct = 1;
    DrawRectangleRounded({ 50, 520, pct * 300, 12 }, 0.5f, 8, DARKBLUE);
    DrawCircle(50 + (int)(pct * 300), 526, 10, DARKBLUE);
    DrawText(TextFormat("%.1fx", velocidadActual), 370, 515, 20, DARKBLUE);

    // Textos corregidos para flechas Izq/Der
    DrawText("FLECHAS IZQ / DER : Velocidad", 50, 555, 16, GRAY);
    DrawText("ESPACIO : Pausa  |  ESC : Salir", 400, 555, 16, GRAY);
}

void VistaSimulador::dibujarMemoria(int x, int y, int ancho, int total, PrimerAjuste& ajuste, BuddySystem& buddy, int alg) {
    int posX = x;
    int alto = 60;
    if (alg == 1) {
        for (const auto& b : ajuste.getBloques()) {
            int w = (b.tam * ancho) / total;
            if (w < 1) w = 1;
            Rectangle r = { (float)posX, (float)y, (float)w, (float)alto };
            if (b.p) {
                DrawRectangleRounded(r, 0.1f, 6, paleta[b.p->getID() % 10]);
                DrawRectangleRoundedLines(r, 0.1f, 6, BLACK);
                if (w > 28) DrawText(TextFormat("P%d", b.p->getID()), posX + 6, y + 20, 16, BLACK);
            } else {
                DrawRectangleRounded(r, 0.1f, 6, Color{235, 235, 235, 255});
                DrawRectangleRoundedLines(r, 0.1f, 6, GRAY);
            }
            posX += w;
        }
    } else {
        for (const auto& b : buddy.getBloques()) {
            int wBloque = (b.tam * ancho) / total;
            if (wBloque < 1) wBloque = 1;
            Rectangle r = { (float)posX, (float)y, (float)wBloque, (float)alto };
            // Etiqueta con el tamaño del bloque (en M si es múltiplo de 1024)
            const char* etiqueta = (b.tam >= 1024 && b.tam % 1024 == 0) ? TextFormat("%dM", b.tam / 1024) : TextFormat("%dK", b.tam);
            int wEtiqueta = MeasureText(etiqueta, 14);
            if (b.p) {
                Color c = paleta[b.p->getID() % 10];
                // Dibujamos el fondo del bloque completo con el color apagado
                DrawRectangleRounded(r, 0.1f, 6, Fade(c, 0.3f));
                
                // Dibujamos la parte que ocupa el proceso con el color vivo
                int wProceso = (b.p->getTam() * ancho) / total;
                if (wProceso < 1) wProceso = 1;
                Rectangle rProceso = { (float)posX, (float)y, (float)wProceso, (float)alto };
                
                // DrawRectangleRounded para el proceso (evitamos que se salga del bloque)
                DrawRectangleRounded(rProceso, 0.1f, 6, c);
                
                // Borde de todo el bloque
                DrawRectangleRoundedLines(r, 0.1f, 6, BLACK);
                
                if (wBloque > 28) {
                    DrawText(TextFormat("P%d", b.p->getID()), posX + 6, y + 10, 16, BLACK);
                }
                // Tamaño del bloque que ocupa el proceso
                if (wEtiqueta + 8 <= wBloque) {
                    DrawText(etiqueta, posX + 6, y + 36, 14, BLACK);
                }
            } else {
                DrawRectangleRounded(r, 0.1f, 6, Color{235, 235, 235, 255});
                DrawRectangleRoundedLines(r, 0.1f, 6, GRAY);
                // Tamaño del hueco, centrado
                if (wEtiqueta + 8 <= wBloque) {
                    DrawText(etiqueta, posX + (wBloque - wEtiqueta) / 2, y + 23, 14, DARKGRAY);
                }
            }
            posX += wBloque;
        }
    }
}

void VistaSimulador::dibujarCola(int x, int y, RoundRobin& rr) {
    int posX = x;
    int cont = 0;
    for (Proceso* p : rr.getCola()) {
        if (cont >= 3) { DrawText("...", posX + 10, y + 10, 18, GRAY); break; }
        Color c = paleta[p->getID() % 10];
        DrawRectangleRounded({(float)posX, (float)y, 115, 45}, 0.3f, 8, c);
        //Mostramos ID, tamaño y quantum restante
        DrawText(TextFormat("P%d [%dK]", p->getID(), p->getTam()), posX + 8, y + 6, 14, BLACK);
        DrawText(TextFormat("Q: %d", p->gettiempoRestante()),posX + 8, y +24, 14, DARKGRAY);
        posX += 125;
        cont++;
    }
    if (cont == 0) DrawText("Vacía", x + 10, y + 10, 16, GRAY);
}
