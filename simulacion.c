#include "simulacion.h"
void mundo_quitar(mundo_t *m, size_t i) {
    if(m == NULL) return;
    objeto_destruir(m->objs[i]);
    m->objs[i] = m->objs[--m->n];
}

bool mundo_agregar(mundo_t *m, objeto_t *o) {
    if(m == NULL) {
        m = malloc(sizeof(mundo_t));
        if(m == NULL) return false;
        
        m->objs = malloc(sizeof(objeto_t *));
        if(m->objs == NULL) return false;
        
        m->objs[0] = o;
        return true;
    }
    objeto_t **aux = realloc(m->objs, sizeof(objeto_t *) * ((m->n + 1)));
    if(aux == NULL) return false;
    aux[m->n++] = o;

    m->objs = aux; 
    return true;
}

mundo_t *mundo_crear(nivel_t *nivel, geometria_t *geometrias, size_t n_geom) {
    mundo_t *m = malloc(sizeof(mundo_t));
    if (m == NULL) return NULL;
    m->objs = NULL;
    m->n = 0;
    m->puntaje = 0;
    m->n_contactos = 0;

    for (size_t i = 0; i < nivel_get_n(nivel); i++) {
        bloque_t bloque = nivel_get_bloque(nivel, i);
        objeto_t *o = objeto_crear(geometrias, &bloque, n_geom);
        if (o == NULL) {
            mundo_destruir(m);
            return NULL;
        }
        if (objeto_get_rol(o) == ROL_PAJARO) {
            objeto_destruir(o);
            continue;
        }
        if (!mundo_agregar(m, o)) {
            objeto_destruir(o);
            mundo_destruir(m);
            return NULL;
        }
    }
    return m;
}


void mundo_destruir(mundo_t *m) {
    for (size_t i = 0; i < m->n; i++)
        objeto_destruir(m->objs[i]);
    free(m->objs);
    free(m);
}

void actualizar_mundo(mundo_t *m, vector_t g, float dt, float e) {
    m->n_contactos = 0;
    for (size_t i = 0; i < m->n; i++)
        objeto_actualizar(m->objs[i], g, dt);       // 1 y 2

    
    for (size_t j = 0; j < m->n; j++)
        for (size_t k = j + 1; k < m->n; k++) {
            vector_t p;
            if(objetos_chocar(m->objs[j], m->objs[k], e, &p)) {
                if (m->n_contactos < MAX_CONTACTOS){
                    m->contactos[m->n_contactos++] = p;
                }//3
            }        
        }
    for (size_t i = 0; i < m->n; ) {           // reglas
        if(!objeto_evaluar(m->objs[i], dt, &m->puntaje)) 
            mundo_quitar(m, i);
        else i++;
    }
}

size_t mundo_get_n_contactos(mundo_t *m) {
    return m->n_contactos;
}

vector_t mundo_contacto(mundo_t *m, size_t i) {
    return m->contactos[i];
}

size_t mundo_get_n_personajes(mundo_t *m) {
    size_t n = 0;
    for(size_t i = 0; i < m->n; i++) 
        if(objeto_get_material(m->objs[i]) == PERSONAJE) 
            n++;
    return n;
}

gomera_t *gomera_crear(vector_t pos, float radio_min, float largo_min, float largo_max) {
    gomera_t *g = malloc(sizeof(gomera_t));
    g->pos = pos; g->largo_min = largo_min;
    g->radio_min = radio_min; g->largo_max = largo_max;
    g->elastico = pos; g->tomada = false;
    return g;
}


void gomera_destruir(gomera_t *g) {
    free(g);
}

bool gomera_tomar(gomera_t *g, vector_t mouse) {
    if(vector_norma(vector_restar(mouse, g->pos)) >= g->radio_min)
        return false;
    g->tomada = true;
    g->elastico = mouse;
    return true;
}

void gomera_tensar(gomera_t *g, vector_t mouse) {
    if(!g->tomada) return;
    vector_t d = vector_restar(mouse, g->pos);
    float largo = vector_norma(d);
    if (largo > g->largo_max) {
        normalizar(&d);
        d = combinacion_lineal(d, d, g->largo_max, 0);
    }
    g->elastico = combinacion_lineal(g->pos, d, 1, 1);
}

bool gomera_soltar(gomera_t *g, vector_t mouse, vector_t *cm, vector_t *vel) {
    if(!g->tomada) return false;
    g->tomada = false;

    vector_t d = vector_restar(g->pos, g->elastico);
    float largo = vector_norma(d);
    if (largo < g->largo_min)
        return false; 

    *cm  = g->elastico;
    *vel = combinacion_lineal(d, d, 5, 0);
    
    g->elastico = g->pos;
    return true;
}

void mundo_disparar(mundo_t *m, objeto_t *pajaro, vector_t cm, vector_t v) {
    objeto_posicionar(pajaro, cm);
    objeto_arrojar(pajaro, v);
    mundo_agregar(m, pajaro);
}

bool mundo_disparar_pajaro(mundo_t *m, geometria_t *geometrias, size_t n_geom, vector_t cm, vector_t v) {
    objeto_t *pajaro = pajaro_crear(geometrias, n_geom);
    if(pajaro == NULL) return false;
    
    mundo_disparar(m, pajaro, cm, v);
    return true;
}
//--------------------------------------------------------------------------------
size_t mundo_get_n(const mundo_t *m) {
    return m->n;  //cuantos objetos hay
}

const objeto_t *mundo_get_objeto(const mundo_t *m, size_t i) {
    return m->objs[i];  //el puntero, sin copiar el objeto
}

long mundo_get_puntaje(const mundo_t *m) {
    return m->puntaje;  //puntaje del mundo
}

vector_t gomera_get_pos(const gomera_t *g) {
    return g->pos;  //copia del vector
}

vector_t gomera_get_elastico(const gomera_t *g) {
    return g->elastico;  //copia del vector
}

bool gomera_esta_tomada(const gomera_t *g) {
    return g->tomada;  //estado de la gomera
}


