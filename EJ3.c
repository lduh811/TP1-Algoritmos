#include "EJ3.h"
#include "cuerpo_rigido.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


struct geometria *leer_geometrias(FILE *f, size_t *n) {
    if (f == NULL) {
        fprintf(stderr, "Error: Archivo inválido en leer_geometrias.\n");
        return NULL;
    }

    int16_t n_geom_leido = 0;
    if (fread(&n_geom_leido, sizeof(int16_t), 1, f) != 1) {
        fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
        return NULL;
    }
    *n = (size_t)n_geom_leido;

    geometria_t *geoms = malloc(sizeof(geometria_t) * (*n));
    if (geoms == NULL) return NULL;

    for (size_t i = 0; i < *n; i++) {
        if (fread(geoms[i].nombre, sizeof(char), 15, f) != 15) {
            free(geoms); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
            }
        if (fread(&geoms[i].ancho, sizeof(float), 1, f) != 1) {
            free(geoms); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if (fread(&geoms[i].alto, sizeof(float), 1, f) != 1) {
            free(geoms); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if (fread(&geoms[i].n_coords, sizeof(int16_t), 1, f) != 1) {
            free(geoms); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }

        geoms[i].cs = malloc(sizeof(vector_t) * geoms[i].n_coords);
        if (geoms[i].cs == NULL) {
            for (size_t j = 0; j < i; j++) {
                free(geoms[j].cs);
            }
            free(geoms);
            return NULL;
        }

        if (fread(geoms[i].cs, sizeof(vector_t), geoms[i].n_coords, f) != geoms[i].n_coords) {
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            free(geoms[i].cs);
            for (size_t j = 0; j < i; j++) {
                free(geoms[j].cs);
            }
            free(geoms);
            return NULL;
        }
    }
    return geoms;
}

struct asset *leer_assets(FILE *f, size_t *n) {
    if (f == NULL) {
        fprintf(stderr, "Error: Archivo inválido en leer_assets.\n");
        return NULL;
    }

    int16_t n_assets = 0;
    if (fread(&n_assets, sizeof(int16_t), 1, f) != 1) {
        fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
        return NULL;
    }
    *n = (size_t)n_assets;

    asset_t *assets = malloc(sizeof(asset_t) * (*n));
    for(size_t i = 0; i < *n; i++) {
        if(fread(assets[i].geometria, sizeof(char), 15, f) != 15) {
            free(assets); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if(fread(&assets[i].material, sizeof(int8_t), 1, f) != 1) {
            free(assets); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if(fread(&assets[i].version, sizeof(int8_t), 1, f) != 1) {
            free(assets); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if(fread(assets[i].archivo, sizeof(char), 50, f) != 50) {
            free(assets); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if(fread(assets[i].posicion, sizeof(int16_t), 2, f) != 2){
            free(assets); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if(fread(assets[i].tamano, sizeof(int16_t), 2, f) != 2) {
            free(assets); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
    }
    return assets;
}

cuerpo_rigido_t *crear_cr_vacio(void) {
    return calloc(1, sizeof(cuerpo_rigido_t));
}

void destruir_cr(cuerpo_rigido_t *cr) {
    if (cr == NULL)
        return;
    poligono_destruir(&cr->geometria);
    free(cr);}

static float momento_inercia(const poligono_t *p, float masa) {
    size_t n = poligono_cantidad_vertices(p);
    float num = 0, den = 0;

    for (size_t i = 0; i < n; i++) {
        vector_t a = poligono_vertice(p, i);
        vector_t b = poligono_vertice(p, (i + 1) % n);  //el último se une con el primero

        float cruz = producto_vectorial_modulo(a, b);
        float q = producto_interno(a, a) + producto_interno(a, b) + producto_interno(b, b);

        num += q * cruz;
        den += cruz;
    }

    if (den == 0)
        return 0;  // polígono degenerado
    return masa / 6.0f * num / den;
}

bool inicializar_cr(cuerpo_rigido_t *cr, poligono_t geom, vector_t v, float w, float densidad) {
    if (cr == NULL)
        return false;

    float m_inv = 0, i_inv = 0; 

    if (densidad > 0) {
        float masa = densidad * poligono_area(&geom);
        float inercia = momento_inercia(&geom, masa);
        if (masa > 0 && inercia > 0) {
            m_inv = 1.0f / masa;
            i_inv = 1.0f / inercia;
        }
    }
    cuerpo_rigido_t tmp = {
        .geometria = geom,
        .v = v,
        .w = w,
        .m_inv = m_inv,
        .i_inv = i_inv,
    };
    memcpy(cr, &tmp, sizeof(tmp));
    return true;
}

void actualizar_cr(cuerpo_rigido_t *cr, float dt) {
    poligono_trasladar(&cr->geometria, cr->v.x * dt, cr->v.y * dt);  // cm' 
    poligono_rotar(&cr->geometria, cr->w * dt);                      // a' 
}

void relajar_crs(cuerpo_rigido_t *cr1, cuerpo_rigido_t *cr2, vector_t n, float d) {
    if(cr1->m_inv == 0 && cr2->m_inv == 0) return;

    if(cr1->m_inv == 0) {
        vector_t cm_b = combinacion_lineal(cr2->geometria.cm, n, 1, d);
        poligono_set_cm(&cr2->geometria, cm_b);
    }
    if(cr2->m_inv == 0) {
        vector_t cm_a = combinacion_lineal(cr2->geometria.cm, n, 1, -d);
        poligono_set_cm(&cr1->geometria, cm_a);
    }
    else {
        vector_t cm_a = combinacion_lineal(cr2->geometria.cm, n, 1, d / -2);
        poligono_set_cm(&cr1->geometria, cm_a);
        vector_t cm_b = combinacion_lineal(cr2->geometria.cm, n, 1, d / 2);
        poligono_set_cm(&cr2->geometria, cm_b);
    }
}

static vector_t punto_mas_cercano(vector_t x0, vector_t x1, vector_t x) {
    vector_t a = vector_restar(x, x0);
    vector_t b = vector_restar(x1, x0);
    float alfa = vector_producto_escalar(a, b) / vector_producto_escalar(b,b);

    if(alfa < 0) 
        return x0;
    if(alfa > 1) 
        return x1;
    else {
        return combinacion_lineal(x0, b, 1, alfa);
    }
}

vector_t punto_de_contacto(cuerpo_rigido_t *cr1, cuerpo_rigido_t *cr2) {
    vector_t p_min; float d_min;
    for(size_t i = 0; i < cr1->geometria.n; i++) {
        vector_t x0 = cr1->geometria.coordenadas[i];
        vector_t x1 = cr1->geometria.coordenadas[(i + 1) % cr1->geometria.n];

        for(size_t j = 0; j < cr2->geometria.n; j++); {
            vector_t vertice = cr2->geometria.coordenadas[i];
            vector_t p = punto_mas_cercano(x0, x1, vertice);
            
            if(i == 0) {
                d_min = vector_norma(p);
                continue;
            }
            
            float d = vector_norma(p);
            if(d < d_min) {
                p_min = p; d_min = d;
            }
        }
    }
    for(size_t i = 0; i < cr2->geometria.n; i++) {
        vector_t x0 = cr2->geometria.coordenadas[i];
        vector_t x1 = cr2->geometria.coordenadas[(i + 1) % cr2->geometria.n];

        for(size_t j = 0; j < cr1->geometria.n; j++); {
            vector_t vertice = cr1->geometria.coordenadas[i];
            vector_t p = punto_mas_cercano(x0, x1, vertice);
            
            float d = vector_norma(p);
            if(d < d_min) {
                p_min = p; d_min = d;
            }
        }
    }

    return p_min;
}

void crs_choque(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t p, vector_t n, float e) {
    if(a->m_inv != 0 || b->m_inv != 0) {
            vector_t r_ap_p = vector_perpendicular(vector_restar(p, a->geometria.cm));
            vector_t v_ap = combinacion_lineal(a->v, r_ap_p, 1, a->w);
            
            vector_t r_bp_p = vector_perpendicular(vector_restar(p, b->geometria.cm));
            vector_t v_bp = combinacion_lineal(b->v, r_bp_p, 1, b->w);

            float v_n = vector_producto_escalar(vector_restar(v_bp, v_ap), n);
            if(v_n > 0) return;
            
            float k = a->m_inv + b->m_inv + a->i_inv*pow(vector_producto_escalar(r_bp_p, n), 2) + b->i_inv*pow(vector_producto_escalar(r_bp_p, n), 2);

            float j = (-1 - e) * v_n / k;

            a->v = combinacion_lineal(a->v, n, 1, -j * a->m_inv);
            b->v = combinacion_lineal(b->v, n, 1, j * b->m_inv);
            
            a->w = a->w - j*a->i_inv*vector_producto_escalar(r_ap_p, n);
            b->w = b->w - j*b->i_inv*vector_producto_escalar(r_bp_p, n);
    }
    else return;
}

struct nivel *leer_nivel(FILE *f) {
    if (f == NULL) {
        fprintf(stderr,"Error: archivo corrupto o incompleto.");
        return NULL;
    }

    int16_t n_bloques = 0;
    if(fread(&n_bloques, sizeof(int16_t), 1, f) != 1) {
        fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
        return NULL;
    }

    struct nivel *nivel = malloc(sizeof(nivel_t));
    if(nivel == NULL) return NULL;
    nivel->bloques = malloc(32 * (n_bloques));
    if(nivel->bloques == NULL) {free(nivel); return NULL;};
    nivel->n_bloques = n_bloques;

    for(size_t i = 0; i < n_bloques; i++) {
        if(fread(nivel->bloques[i].geometria, sizeof(char), 15, f) != 15) {
            free(nivel->bloques); free(nivel); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if(fread(&nivel->bloques[i].material, sizeof(int8_t), 1, f) != 1) {
            free(nivel->bloques); free(nivel); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if(fread(&nivel->bloques[i].cm, sizeof(vector_t), 1, f) != 1) {
            free(nivel->bloques); free(nivel); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
        if(fread(&nivel->bloques[i].angulo, sizeof(double), 1, f) != 1) {
            free(nivel->bloques); free(nivel); 
            fprintf(stderr,"Error: archivo corrupto o incompleto. \n");
            return NULL;
        }
    }
    return nivel;
}
