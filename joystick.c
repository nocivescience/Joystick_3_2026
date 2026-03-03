#include <SDL2/SDL.h>
#include <math.h>
#include <stdbool.h>

// Configuración
#define SCREEN_WIDTH 600
#define SCREEN_HEIGHT 600
#define CENTRO_X 300
#define CENTRO_Y 300
#define RADIO_MAX 100
#define RADIO_PUNTO 15

void dibujar_circulo(SDL_Renderer *renderer, int cx, int cy, int radio) {
    for (int w = 0; w < radio * 2; w++) {
        for (int h = 0; h < radio * 2; h++) {
            int dx = radio - w; // distancia horizontal desde el centro
            int dy = radio - h; // distancia vertical desde el centro
            if ((dx*dx + dy*dy) <= (radio * radio)) {
                SDL_RenderDrawPoint(renderer, cx + dx, cy + dy);
            }
        }
    }
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *win = SDL_CreateWindow("Joystick C - Manjaro", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    bool running = true;
    bool click_presionado = false;
    int punto_x = CENTRO_X;
    int punto_y = CENTRO_Y;

    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
            if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) click_presionado = true;
            if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) click_presionado = false;
            
            if (click_presionado && e.type == SDL_MOUSEMOTION) {
                float dx = e.motion.x - CENTRO_X;
                float dy = e.motion.y - CENTRO_Y;
                float distancia = sqrt(dx*dx + dy*dy);

                if (distancia <= RADIO_MAX) {
                    punto_x = e.motion.x;
                    punto_y = e.motion.y;
                } else {
                    // Limitamos el punto al borde del círculo (Normalización)
                    punto_x = CENTRO_X + (int)((dx / distancia) * RADIO_MAX);
                    punto_y = CENTRO_Y + (int)((dy / distancia) * RADIO_MAX);
                }
            } else if (!click_presionado) {
                // El joystick vuelve al centro al soltar (opcional)
                punto_x = CENTRO_X;
                punto_y = CENTRO_Y;
            }
        }

        // Color de fondo (Gris claro)
        SDL_SetRenderDrawColor(ren, 220, 220, 220, 255);
        SDL_RenderClear(ren);

        // Dibujar círculo límite (Blanco con borde)
        SDL_SetRenderDrawColor(ren, 150, 150, 150, 255);
        dibujar_circulo(ren, CENTRO_X, CENTRO_Y, RADIO_MAX + 2); // Borde
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        dibujar_circulo(ren, CENTRO_X, CENTRO_Y, RADIO_MAX);

        // Dibujar el punto del joystick (Negro)
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
        dibujar_circulo(ren, punto_x, punto_y, RADIO_PUNTO);

        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}