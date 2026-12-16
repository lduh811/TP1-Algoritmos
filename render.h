#ifndef RENDER_H
#define RENDER_H

#include <SDL2/SDL.h>
#include "simulacion.h"

#define VENTANA_ANCHO 800
#define VENTANA_ALTO 600

vector_t pantalla_a_mundo(int u, int v, vector_t centro, float escala, int ancho, int alto);

void arrastrar_pantalla(int u, int v, vector_t *centro, float escala, int du);

void dibujar_objeto(SDL_Renderer *renderer, objeto_t *objeto, vector_t centro, float e);

void dibujar_contacto(SDL_Renderer *r, vector_t p, vector_t centro, float e);
#endif