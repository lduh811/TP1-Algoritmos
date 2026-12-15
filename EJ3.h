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

/*Representa a una geometría con un nombre específico, y una serie de coordenadas
    Invariante de representación:
    -n_coords debe coincidir con la cantidad de coordenadas en el arreglo *cs
*/
struct geometria {
    char nombre[15];
    float ancho;
    float alto;
    int16_t n_coords;
    vector_t *cs;
};
typedef struct geometria geometria_t;

/*Indica la información necesaria para graficar una geometría con un determinado material*/
struct asset {
    char geometria[15];
    int8_t material;
    int8_t version;
    char archivo[50];
    int16_t posicion[2];
    int16_t tamano[2];
};
typedef struct asset asset_t;

/*Representa una geometría con un material particular y una posición y angulo particular*/
struct bloque {
    char geometria[15];
    int8_t material;
    vector_t cm;
    double angulo;
};
typedef struct bloque bloque_t;

/*Representa una serie de bloques.
    Invariante de representación:
    -n_bloques coincide con la cantidad de bloques del nivel.
*/
struct nivel {
    int16_t n_bloques;
    bloque_t *bloques;
};
typedef struct nivel nivel_t;

//Recibe un archivo f con una sucesión de geometrías y las devuelve en un arreglo dinámico. Guarda en el puntero n la cantidad de geometrías leídas. Devuelve NULL si falla.
struct geometria *leer_geometrias(FILE *f, size_t *n);

//Devuelve un arreglo con el nombre de una geometría
char *geometria_get_nombre(geometria_t *geometria);

//Devuelve el arreglo de coordenadas de una geometría
vector_t *geometria_get_cs(geometria_t *geometria);

//Devuelve la cantidad de coordenadas de una geometría
size_t geometria_get_ncords(geometria_t *geometria);

//Recibe un archivo f con una sucesión de assets y los devuelve en un arreglo dinámico. Guarda en el puntero n la cantidad de assets leídas. Devuelve NULL si falla.
struct asset *leer_assets(FILE *f, size_t *n);

//Recibe un archivo f con una nivel y lo guarda en memoria dinámica.
struct nivel *leer_nivel(FILE *f);

//Devuelve el bloque en posición i del nivel.
bloque_t nivel_get_bloque(nivel_t *nivel, size_t i);

//Devuelve la cantidad de bloques en un nivel
size_t nivel_get_n(nivel_t *n);

//Devuelve el centro de masa de un bloque
vector_t bloque_get_cm(bloque_t *bloque);

//Devuelve el material de un bloque
enum materiales_t bloque_get_material(bloque_t *bloque);

//Devuelve el ángulo de un bloque
double bloque_get_a(bloque_t *bloque);

//Devuelve el nombre de la geometría de un bloque
char *bloque_get_geometria(bloque_t *bloque);

//Libera la memoria asociada a una cantidad n de geometrias
void destruir_geometrias(geometria_t *geometrias, size_t n);

//Libera la memoria asociada a una cantidad n de assets
void destruir_assets(asset_t *assets, size_t n);

//Libera la memoria asociada a un nivel
void destruir_nivel(nivel_t *nivel);

//Recibe el nombre de la geometría de un bloque, lo busca en el arreglo bloques[] de tamaño n_bloques, y lo devuelve por el nombre
bloque_t *cargar_bloque(bloque_t *bloques, char *nombre, size_t n_bloques);

//Recibe el nombre asociado a una geometría, la busca en el arreglo geometrias[] de tamaño n_geom, y la devuelve por el nombre
geometria_t *cargar_geometria(geometria_t *geometrias, char *nombre, size_t n_geom);
#endif
