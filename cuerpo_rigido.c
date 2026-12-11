#include "poligonos.h"
#include "EJ3.h"
#include "cuerpo_rigido.h"

cuerpo_rigido_t *crear_cr_vacio(void) {
    return calloc(1, sizeof(cuerpo_rigido_t));
}

void destruir_cr(cuerpo_rigido_t *cr) {
    if (cr == NULL)
        return;
    poligono_destruir(&cr->geometria);
    free(cr);
}

//VARIAS FUNCIONES NO ESTA EN EL TDA DE POLIGONOS    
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

bool inicializar_cr(cuerpo_rigido_t *cr, poligono_t geom, float densidad) {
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
    else {
        m->inv = 0;
        i_inv = 0;
    }
    cuerpo_rigido_t tmp = {
        .geometria = geom,
        .v = 0,
        .w = 0,
        .m_inv = m_inv,
        .i_inv = i_inv,
    };
    memcpy(cr, &tmp, sizeof(tmp));
    return true;
}

//ESTA FUNCIÓN NO CONTEMPLA LA ACELERACION DE LA GRAVEDAD. HAY QUE CAMBIAR TAMBIEN cr->v !!!
void actualizar_cr(cuerpo_rigido_t *cr, float dt) {
    poligono_trasladar(&cr->geometria, cr->v.x * dt, cr->v.y * dt);  // cm' 
    poligono_rotar(&cr->geometria, cr->w * dt);                      // a' 
}

static vector_t punto_mas_cercano(vector_t x0, vector_t x1, vector_t x) {
    vector_t a = vector_restar(x, x0);
    vector_t b = vector_restar(x1, x0);
    float alfa = vector_producto_escalar(a, b) / vector_producto_escalar(b,b);

    if(alfa < 0) 
        return x0;
    if(alfa > 1) 
        return x1;
    else
        return combinacion_lineal(x0, b, 1, alfa);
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

float crs_choque(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t p, vector_t n, float e) {
    if(a->m_inv != 0 && b->m_inv != 0) {
            vector_t r_ap_p = vector_perpendicular(vector_restar(p, a->geometria.cm));
            vector_t v_ap = combinacion_lineal(a->v, r_ap_p, 1, a->w);
            
            vector_t r_bp_p = vector_perpendicular(vector_restar(p, b->geometria.cm));
            vector_t v_bp = combinacion_lineal(b->v, r_bp_p, 1, b->w);

            float v_n = vector_producto_escalar(vector_restar(v_bp, v_ap), n);
            if(v_n > 0) return v_n;
            
            float k = a->m_inv + b->m_inv + a->i_inv*pow(vector_producto_escalar(r_bp_p, n), 2) + b->i_inv*pow(vector_producto_escalar(r_bp_p, n), 2);

            float j = (-1 - e) * v_n / k;

            a->v = combinacion_lineal(a->v, n, 1, -j * a->m_inv);
            b->v = combinacion_lineal(b->v, n, 1, j * b->m_inv);
            
            a->w = a->w - j*a->i_inv*vector_producto_escalar(r_ap_p, n);
            b->w = b->w - j*b->i_inv*vector_producto_escalar(r_bp_p, n);
    }
    else return 0;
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

