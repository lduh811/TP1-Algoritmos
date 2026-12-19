#ifndef JUEGO_H
#define JUEGO_H
#include "simulacion.h"

struct juego {
    geometria_t *geometrias;  
    size_t n_geom;
    asset_t *assets;          
    size_t n_assets;
    nivel_t *nivel;
    mundo_t *mundo;
    gomera_t *gomera;
};
typedef struct juego juego_t;

bool juego_cargar(juego_t *juego, FILE *f);

juego_t *juego_crear();

void juego_destruir(juego_t *juego);

void juego_destruir(juego_t *j);

bool juego_avanzar_nivel(juego_t *j, FILE *F);

mundo_t *juego_get_mundo(juego_t *j);


gomera_t *juego_get_gomera(juego_t *j);

asset_t *juego_get_assets(juego_t *j);

size_t juego_get_n_assets(juego_t *j);

geometria_t *juego_get_geometrias(juego_t *j);

size_t juego_get_n_geom(juego_t *j);

nivel_t *juego_get_nivel(juego_t *j);

#endif