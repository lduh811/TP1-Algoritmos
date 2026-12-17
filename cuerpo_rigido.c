#include "poligonos.h"

#include "cuerpo_rigido.h"

// pongo ifndef para la prueba de conservacion que dice el eneunciado
#ifndef MU_E
#define MU_E 0.5f
#endif
#ifndef MU_D
#define MU_D 0.3f
#endif
#define EPSILON_VT 1e-30f // del pdf

// creo un cuerpo vacio (todo en 0)
cuerpo_rigido_t *crear_cr_vacio(void) {
    cuerpo_rigido_t *cr = malloc(sizeof(cuerpo_rigido_t));
    cr->geometria = NULL;
    vector_t cero = {0,0};
    cr->v = cero;
    cr->w = 0; cr->m_inv = 0; cr->i_inv = 0;
    return cr;
}



//llibera primero la geometria y despues el cuerpo
void destruir_cr(cuerpo_rigido_t *cr) {
    if (cr == NULL)
        return;
    poligono_destruir(cr->geometria);
    free(cr);
}





// I = m/6 * sum(Q_i |p_i x p_i+1|) / sum(|p_i x p_i+1|), con el cm en el origen
static float momento_inercia(const poligono_t *p, float masa) {

    float num = 0, den = 0;

//rrecorre cada lado(vertice i con el siguiente) y se acumula las sumatorias
    for(size_t i = 0; i < p->n; i++) {
        vector_t a = vector_restar(poligono_get_coordenada(p, i), poligono_get_cm(p));
        vector_t b = vector_restar(poligono_get_coordenada(p, (i + 1) % p->n), poligono_get_cm(p));

        float cruz = fabsf(vector_producto_vectorial(a, b));
        float q = vector_producto_escalar(a, a) + vector_producto_escalar(a, b)
                + vector_producto_escalar(b, b);

        num += q * cruz;
        den += cruz;
    }

    if (den == 0)
        return 0;  // polígono degenerado
    return masa / 6.0f * num / den;
}




//caarga la geometria y calcula las inversas de masa e inercia
bool inicializar_cr(cuerpo_rigido_t *cr, poligono_t *geom, float densidad, bool fijo) {
    if (cr == NULL)
        return false;


    
    poligono_t *copia = poligono_clonar(geom);
    if(copia == NULL)return false;
    
    //si la densidad es 0, queda en 0: -> cuerpo fijo
    float m_inv = 0, i_inv = 0;
    if(!fijo) {
        float area = area_poligono(copia);
        float masa = densidad * area;
        float inercia = momento_inercia(copia, masa);    
        if(densidad > 0) {
            if(masa <= 0 || inercia <= 0) {
                poligono_destruir(copia);
                return false;
            }
            m_inv = 1 / masa;
            i_inv = 1 / inercia;
        }
    }

//si ya tenia una geometria, la libera y guarda los datos nuevos(arranca quieto)
    if(cr->geometria != NULL)
        poligono_destruir(cr->geometria);

    cr->geometria = copia;
    cr->v.x = 0;
    cr->v.y = 0;
    cr->w = 0;
    cr->m_inv = m_inv;
    cr->i_inv = i_inv;
    return true;
}


poligono_t *cr_get_geom(cuerpo_rigido_t *cr) {
    return cr->geometria;
}

void cr_set_cm(cuerpo_rigido_t *cr, vector_t cm) {
    poligono_set_cm(cr->geometria, cm);
}

void cr_set_v(cuerpo_rigido_t *cr, vector_t v) {
    cr->v = v;
}

void cr_set_w(cuerpo_rigido_t *cr, float w) {
    cr->w = w;
}


//avanza el cuerpo un paso de tiempo dt
void actualizar_cr(cuerpo_rigido_t *cr, vector_t g, float dt) {
    if(cr->m_inv == 0 && cr->i_inv == 0)
        return;

    // primero la velocidad y después la posición 
    cr->v = combinacion_lineal(cr->v, g, 1, dt);  //v = v + g*dt (gravedad)

    vector_t cm = combinacion_lineal(poligono_get_cm(cr->geometria), cr->v, 1, dt);
    double a = poligono_get_a(cr->geometria) + cr->w * dt;
    poligono_transformar(cr->geometria, cm, a);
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




// Compara los lados de un polígono contra los vértices del otro
static void buscar_contacto(const poligono_t *lados, const poligono_t *vertices,
                            vector_t *p_min, float *d_min) {
    for(size_t i = 0; i < lados->n; i++) {
        vector_t x0 = poligono_get_coordenada(lados, i);
        vector_t x1 = poligono_get_coordenada(lados, (i + 1) % lados->n);

        for(size_t j = 0; j < vertices->n; j++) {
            vector_t x = poligono_get_coordenada(vertices, j);
            vector_t p = punto_mas_cercano(x0, x1, x);
            float d = vector_norma(vector_restar(x, p)); // distancia de x a p
            if(d < *d_min) {
                *d_min = d;
                *p_min = p;
            }
        }
    }
}



vector_t punto_de_contacto(cuerpo_rigido_t *a, cuerpo_rigido_t *b) {
    vector_t p_min = {0, 0};
    float d_min = INFINITY;

    buscar_contacto(a->geometria, b->geometria, &p_min, &d_min);
    buscar_contacto(b->geometria, a->geometria, &p_min, &d_min);
    return p_min;
}





// Denominador común de j y jt, para la dirección u
static float masa_efectiva_inv(const cuerpo_rigido_t *a, const cuerpo_rigido_t *b,  vector_t r_ap_p, vector_t r_bp_p, vector_t u) {
    float ra = vector_producto_escalar(r_ap_p, u);
    float rb = vector_producto_escalar(r_bp_p, u);
    return a->m_inv + b->m_inv + a->i_inv * ra * ra + b->i_inv * rb * rb;
}







// Resta el impulso j*u en A y lo suma en B (si es fijo, m_inv = i_inv = 0)
static void aplicar_impulso(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t r_ap_p, vector_t r_bp_p, vector_t u, float j) {
    a->v = combinacion_lineal(a->v, u, 1, -j * a->m_inv);
    b->v = combinacion_lineal(b->v, u, 1, j * b->m_inv);
    a->w -= j * a->i_inv * vector_producto_escalar(r_ap_p, u);
    b->w += j * b->i_inv * vector_producto_escalar(r_bp_p, u);
}







float crs_choque(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t p, vector_t n, float e) {
    if(a->m_inv == 0 && b->m_inv == 0)
        return 0;

    vector_t r_ap_p = vector_perpendicular(vector_restar(p, poligono_get_cm(a->geometria)));
    vector_t r_bp_p = vector_perpendicular(vector_restar(p, poligono_get_cm(b->geometria)));
    vector_t v_ap = combinacion_lineal(a->v, r_ap_p, 1, a->w);
    vector_t v_bp = combinacion_lineal(b->v, r_bp_p, 1, b->w);
    vector_t v_ab = vector_restar(v_bp, v_ap);

    float v_n = vector_producto_escalar(v_ab, n);
    if(v_n > 0)
        return 0; // ya se están alejando

    float j = -(1 + e) * v_n / masa_efectiva_inv(a, b, r_ap_p, r_bp_p, n);
    aplicar_impulso(a, b, r_ap_p, r_bp_p, n, j);

    // Fricción, en la dirección tangente
    vector_t t = vector_perpendicular(n);
    float v_t = vector_producto_escalar(v_ab, t);
    if(fabsf(v_t) >= EPSILON_VT) {
        if(v_t < 0) {
            t = combinacion_lineal(t, t, -1, 0);
            v_t = -v_t;
        }
        float jt = -(1 + e) * v_t / masa_efectiva_inv(a, b, r_ap_p, r_bp_p, t);
        if(fabsf(jt) > j * MU_E)
            jt = -j * MU_D;
        aplicar_impulso(a, b, r_ap_p, r_bp_p, t, jt);
    }

    return fabsf(v_n);
}






void relajar_crs(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t n, float d) {
    bool a_fijo = a->m_inv == 0;
    bool b_fijo = b->m_inv == 0;

    if(a_fijo && b_fijo)
        return;

    // fracción de d que se mueve cada uno
    float fa = a_fijo ? 0 : (b_fijo ? 1 : 0.5f);
    float fb = 1 - fa;

    // A retrocede y B avanza, cada uno desde SU centro de masa
    poligono_set_cm(a->geometria,combinacion_lineal(poligono_get_cm(a->geometria), n, 1, -fa * d));
    poligono_set_cm(b->geometria,combinacion_lineal(poligono_get_cm(b->geometria), n, 1, fb * d));
}

