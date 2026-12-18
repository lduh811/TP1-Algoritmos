#ifndef RENDER_H
#define RENDER_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "simulacion.h"

#define VENTANA_ANCHO 800
#define VENTANA_ALTO 600

/*Representa que parte del mundo se ve en la pantalla.
    Invariante de representacion:
    - e > 0
    - CX_MIN <= c.x <= CX_MAX
*/
struct render {
    SDL_Renderer *renderer; //dibujo""
    const asset_t *assets; //tabla que dice que imagen 
    geometria_t *geometrias; // de aca salen los tamaños
    size_t n_geom; //cant geometrias
    SDL_Texture **texturas; // texturas[i] es la de assets[i] (se comparten por archivo)
    size_t n;  //cantidad de assets
    bool usar_texturas; // false: poligonos, true:texturas
};
typedef struct render render_t;

// capas del fondo: es cuanto acompañan a la camara
struct capa {
    const char *nombre; 
    float ancho, alto, y, paralaje; 
    int desde, hasta; 
};

typedef struct {
    vector_t c; // punto del mundo que queda en el centro de la ventana
    float e;    // escala (en pixeles)
} camara_t;

//las dos conversiones entre mundo y pantalla. Son las únicas que hacen esta cuenta
SDL_Point mundo_a_pantalla(const camara_t *cam, vector_t p);
vector_t pantalla_a_mundo(const camara_t *cam, int u, int v);

//recibe cuantos pixeles en horizontal se movió el mouse y desplaza la camara
void camara_arrastrar(camara_t *cam, int du);


//carga una textura por cada archivo distinto de assets[]. dir termina en '/'. Devuelve NULL si falla
render_t *render_crear(SDL_Renderer *renderer, const asset_t *assets, size_t n,
                       geometria_t *geometrias, size_t n_geom, const char *dir);

void render_destruir(render_t *r);

//cambia entre poligonos y texturas (tecla g)
void render_alternar_modo(render_t *r);

//dibuja un cuadro completo (no llama a SDL_RenderPresent)
void render_dibujar(const render_t *r, const camara_t *cam, const mundo_t *m, const gomera_t *g);

void arrastrar_pantalla(int u, int v, vector_t *centro, float escala, int du);

void dibujar_objeto(SDL_Renderer *renderer, objeto_t *objeto, vector_t centro, float e);

void dibujar_contacto(SDL_Renderer *r, vector_t p, vector_t centro, float e);
#endif
