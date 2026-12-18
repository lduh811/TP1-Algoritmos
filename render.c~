#include "render.h"
//ESTA FUE UNA FUNCION QUE PENSE HACE UN TIEMPO PERO NO SE PUEDE USAR ASÍ, DIRECTO CON UN CR. TENDRIA QUE SER CON UN OBJETO, MEJOR.
//ES DECIR, LA FIRMA NO VALE, PERO ES UNA REFERENCIA
vector_t pantalla_a_mundo(int u, int v, vector_t centro, float escala, int ancho, int alto) {
    vector_t p;
    p.x = centro.x + (u - ancho / 2.0f) / escala;
    p.y = centro.y - (v - alto / 2.0f) / escala;
    return p;
}

void arrastrar_pantalla(int u, int v, vector_t *centro, float escala, int du) {
    centro->x -= du / escala;
    if (centro->x < 20) centro->x = 20;   // límites del enunciado
    if (centro->x > 65) centro->x = 65;
}

void dibujar_objeto(SDL_Renderer *renderer, objeto_t *objeto, vector_t centro, float e) {
    unsigned char color[3] = {0xff, 0, 0};
    switch(objeto->material) { //elijo el color en base al material
        case MADERA:
            color[0] = 255; color[1] = 255; color[2] = 0;
            break;
        case VIDRIO:
            color[0] = 128; color[1] = 128; color[2] = 255;
            break;
        case PIEDRA:
            color[0] = 128; color[1] = 128; color[2] = 128;
            break;
        case FIJO:
            color[0] = 255; color[1] = 255; color[2] = 0;
            break;
        case PERSONAJE:
            color[0] = 255; color[1] = 128; color[2] = 128;
            break;
        default:
            color[0] = 255; color[1] = 255; color[2] = 255;
            break;
    }
    
    poligono_t *geom = objeto->cr->geometria;
    for(size_t i = 0; i < geom->n; i++) {
        vector_t v_1 = geom->cs[i];
        vector_t v_2 = geom->cs[(i + 1) % geom->n];

        //transformo coordenadas de mundo a pantalla
        int u1 = ((VENTANA_ANCHO / 2) + (v_1.x - centro.x) * e);
        int v1 = ((VENTANA_ALTO / 2) - (v_1.y - centro.y) * e);

        int u2 = ((VENTANA_ANCHO / 2) + (v_2.x - centro.x) * e);
        int v2 = ((VENTANA_ALTO / 2) - (v_2.y - centro.y) * e);

        //dibujo
        SDL_SetRenderDrawColor(renderer, color[0], color[1], color[2], 0x00);
        SDL_RenderDrawLine(renderer, u1, v1, u2, v2);
    }
}

void dibujar_contacto(SDL_Renderer *r, vector_t p, vector_t centro, float e) {
    int u = (int)(VENTANA_ANCHO / 2.0f + (p.x - centro.x) * e);
    int v = (int)(VENTANA_ALTO  / 2.0f - (p.y - centro.y) * e);
    SDL_Rect rect = { u - 2, v - 2, 4, 4 };
    SDL_SetRenderDrawColor(r, 0xFF, 0xFF, 0x00, 0xFF);   // amarillo
    SDL_RenderFillRect(r, &rect);
}