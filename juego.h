#ifndef JUEGO_H
#define JUEGO_H
#include "simulacion.h"


/*Este TDA guarda toda la información importante para ejecutar el juego a partir de un archivo.
Invariante de representación:
    - geometrias == NULL si n_geom = 0. Lo mismo con assets y n_assets.
    - geometrias, assets y gomera son todos NULL o todos no NULL.
    - mundo != NULL implica nivel != NULL
*/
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

//Carga todos los parámetros de juego a partir del archivo f. Devuelve false si falla.
bool juego_cargar(juego_t *juego, FILE *f);

//Devuelve un juego_t con todo vacío o en NULL.
juego_t *juego_crear();

//Libera la memoria asociada al juego.
void juego_destruir(juego_t *j);

//Libera la memoria del nivel actual y avanza al siguiente en el archivo f.
bool juego_avanzar_nivel(juego_t *j, FILE *F);

//Recibe las coordenadas del mouse, y si se cumplen las reglas de tiro de la gomera dispara
//PRECONDICION: La gomera está tomada.
void juego_disparar(juego_t *j, vector_t mouse);

//Devuelve el mundo_t mundo del juego.
mundo_t *juego_get_mundo(juego_t *j);

//Devuelve la gomera del juego.
gomera_t *juego_get_gomera(juego_t *j);

//Devuelve los assets del juego.
asset_t *juego_get_assets(juego_t *j);

//Devuelve la cantidad de assets del juego.
size_t juego_get_n_assets(juego_t *j);

//Devuelve las geometrias del juego.
geometria_t *juego_get_geometrias(juego_t *j);

//Devuelve la cantidad de geometrias del juego.
size_t juego_get_n_geom(juego_t *j);

//Devuelve el nivel actual del juego
nivel_t *juego_get_nivel(juego_t *j);

#endif