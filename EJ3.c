#include "EJ3.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static bool leer_geometria(FILE *f, geometria_t *geom) {
    if (fread(geom->nombre, sizeof(char), 15, f) != 15) return false;
    if (fread(&geom->ancho, sizeof(int16_t), 1, f) != 1) return false;
    if (fread(&geom->alto, sizeof(int16_t), 1, f) != 1) return false;
    if (fread(&geom->n_coords, sizeof(int16_t), 1, f) != 1) return false;

    geom->cs = malloc(sizeof(vector_t) * geom->n_coords);
    if (geom->cs == NULL) return false;

    if(fread(geom->cs, sizeof(vector_t), geom->n_coords, f) != (size_t)geom->n_coords) {
        free(geom->cs);
        return false;
    }

    return true;
}

struct geometria *leer_geometrias(FILE *f, size_t *n) {
    if (f == NULL) {
        fprintf(stderr, "Error: archivo corrupto o incompleto.\n");
        return NULL;
    }

    int16_t n_geom_leido = 0;
    if (fread(&n_geom_leido, sizeof(int16_t), 1, f) != 1 || n_geom_leido < 0) {
        fprintf(stderr, "Error: archivo corrupto o incompleto.\n");
        return NULL;
    }
    *n = (size_t)n_geom_leido;

    geometria_t *geoms = malloc(sizeof(geometria_t) * (*n));
    if (geoms == NULL) return NULL;

    for (size_t i = 0; i < *n; i++) {
        if (!leer_geometria(f, &geoms[i])) {
            fprintf(stderr, "Error: archivo corrupto o incompleto.\n");
            destruir_geometrias(geoms, i);
            return NULL;
        }
    }

    return geoms;
}

static bool leer_asset(FILE *f, asset_t *asset) {
    if(fread(asset->geometria, sizeof(char), 15, f) != 15) return false;
    if(fread(&asset->material, sizeof(int8_t), 1, f) != 1) return false;
    if(fread(&asset->version, sizeof(int8_t), 1, f) != 1) return false;
    if(fread(asset->archivo, sizeof(char), 50, f) != 50) return false;
    if(fread(asset->posicion, sizeof(int16_t), 2, f) != 2) return false;
    if(fread(asset->tamano, sizeof(int16_t), 2, f) != 2) return false;

    return true;
}


struct asset *leer_assets(FILE *f, size_t *n) {
    if (f == NULL) {
        fprintf(stderr, "Error: archivo corrupto o incompleto.\n");
        return NULL;
    }

    int16_t n_assets = 0;
    if (fread(&n_assets, sizeof(int16_t), 1, f) != 1) {
        fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
        return NULL;
    }
    *n = (size_t)n_assets;

    asset_t *assets = malloc(sizeof(asset_t) * (*n));
    if(assets == NULL) return NULL;

    for(size_t i = 0; i < *n; i++) {
        if (!leer_asset(f, &assets[i])) {
            fprintf(stderr, "Error: archivo corrupto o incompleto.\n");
            destruir_assets(assets, i);
            return NULL;
        }
    }
    return assets;
}

static bool leer_bloque(FILE *f, bloque_t *bloque) {
    if(fread(bloque->geometria, sizeof(char), 15, f) != 15) return false;
    if(fread(&bloque->material, sizeof(int8_t), 1, f) != 1) return false;
    if(fread(&bloque->cm, sizeof(vector_t), 1, f) != 1) return false;
    if(fread(&bloque->angulo, sizeof(double), 1, f) != 1) return false;

    return true;
}

struct nivel *leer_nivel(FILE *f) {
    if (f == NULL) {
        fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
        return NULL;
    }

    int16_t n_bloques = 0;
    if(fread(&n_bloques, sizeof(int16_t), 1, f) != 1) {
        return NULL;
    }

    struct nivel *nivel = malloc(sizeof(nivel_t));
    if(nivel == NULL) return NULL;
    nivel->bloques = malloc(sizeof(bloque_t) * n_bloques);
    if(nivel->bloques == NULL) {free(nivel); return NULL;};
    nivel->n_bloques = n_bloques;

    for(size_t i = 0; i < n_bloques; i++) {
        if (!leer_bloque(f, &nivel->bloques[i])) {
            fprintf(stderr, "Error: archivo corrupto o incompleto.\n");
            destruir_nivel(nivel);
            return NULL;
        }
    }
    return nivel;
}


void destruir_geometrias(geometria_t *geometrias, size_t n) {
    for (size_t i = 0; i < n; i++)
        free(geometrias[i].cs);

    free(geometrias);
}

void destruir_assets(asset_t *assets, size_t n) {
    free(assets);
}

void destruir_nivel(nivel_t *nivel) {
    if (nivel == NULL) return;
    free(nivel->bloques);
    free(nivel);
}

geometria_t *cargar_geometria(geometria_t *geometrias, bloque_t *bloque, size_t n_geom) {
    geometria_t *geom = NULL;
    for (size_t j = 0; j < n_geom; j++) {
        if (strcmp(geometrias[j].nombre, bloque->geometria) == 0) {
            geom = &geometrias[j];
            break;
        }
    }
    return geom;
}

cuerpo_rigido_t *cargar_cr(geometria_t *geometrias, bloque_t *bloque, size_t n_geom) {
    cuerpo_rigido_t *cr = crear_cr_vacio();

    geometria_t *geometria = cargar_geometria(geometrias, bloque, n_geom);
    poligono_t *coordenadas = poligono_crear(geometria->cs, geometria->n_coords);
    poligono_transformar(coordenadas, bloque->cm, bloque->angulo);

    vector_t quieto = {0,0};
    if(!inicializar_cr(cr, coordenadas, quieto, 0, 10)) return NULL;
    return cr;
}

cuerpo_rigido_t *cargar_crs(geometria_t *geometrias, bloque_t *bloque, size_t n_geom) {
    cuerpo_rigido_t *crs = malloc(sizeof(cuerpo_rigido_t) * nivel->n_bloques); //guardo los bloques en la lista cr[]
    for(size_t k = 0; k < nivel->n_bloques; k++) {
        bloque_t bloque = nivel_bloques[k];
        
        &crs[k] = cargar_cr(geometrias, bloque, n_geom);
    }
    return crs;
}

void *dibujar_cr(SDL_Renderer *renderer, cuerpo_rigido_t *cr, int cam_x, int cam_y, float e, enum materiales_t material) {
    switch(material) {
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
    }
    
    poligono_t geom = cr->geometria;
    for(size_t i = 0; i < geom.n; i++) {
        vector_t v_1 = geom.cs[i];
        vector_t v_2 = geom.cs[(i + 1) % geom.n];
        
        int u1 = ((VENTANA_ANCHO / 2) + (v_1.x - x) * e);
        int v1 = ((VENTANA_ALTO / 2) - (v_1.y - y) * e);

        int u2 = ((VENTANA_ANCHO / 2) + (v_2.x - x) * e);
        int v2 = ((VENTANA_ALTO / 2) - (v_2.y - y) * e);

        SDL_SetRenderDrawColor(renderer, color[0], color[1], color[2], 0x00);
        SDL_RenderDrawLine(renderer, u1, v1, u2, v2);
    }
}
