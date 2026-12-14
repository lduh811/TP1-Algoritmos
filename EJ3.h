/*En esta biblioteca vamos a guardar todo lo referido al procesamiento de ARCHIVOS!*/

#ifndef EJ3_H
#define EJ3_H

#include "poligonos.h"
#include "cuerpo_rigido.h"
#include <stdint.h>
#include <stdbool.h> 
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

enum materiales_t {MADERA, VIDRIO, PIEDRA, FIJO, PERSONAJE, LETRA, FONDO};

struct geometria {
    char nombre[15];
    float ancho;
    float alto;
    int16_t n_coords;
    vector_t *cs;
};

typedef struct geometria geometria_t;

struct asset {
    char geometria[15];
    int8_t material;
    int8_t version;
    char archivo[50];
    int16_t posicion[2];
    int16_t tamano[2];
};
typedef struct asset asset_t;

struct bloque {
    char geometria[15];
    int8_t material;
    vector_t cm;
    double angulo;
};
typedef struct bloque bloque_t;

struct nivel {
    int16_t n_bloques;
    bloque_t *bloques;
};
typedef struct nivel nivel_t;


struct geometria *leer_geometrias(FILE *f, size_t *n);
char *geometria_get_nombre(geometria_t *geometria);
vector_t *geometria_get_cs(geometria_t *geometria);
size_t geometria_get_ncords(geometria_t *geometria);

struct asset *leer_assets(FILE *f, size_t *n);

struct nivel *leer_nivel(FILE *f);
bloque_t nivel_get_bloque(nivel_t *nivel, size_t i);
size_t nivel_get_n(nivel_t *n);


vector_t bloque_get_cm(bloque_t *bloque);
enum materiales_t bloque_get_material(bloque_t *bloque);
double bloque_get_a(bloque_t *bloque);
char *bloque_get_geometria(bloque_t *bloque);

void destruir_geometrias(geometria_t *geometrias, size_t n);
void destruir_assets(asset_t *assets, size_t n);
void destruir_nivel(nivel_t *nivel);

bloque_t *cargar_bloque(bloque_t *bloques, char *nombre, size_t n_bloques);
geometria_t *cargar_geometria(geometria_t *geometrias, char *nombre, size_t n_geom);
#endif
