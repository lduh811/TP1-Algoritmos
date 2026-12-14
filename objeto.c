#include "objeto.h"


static rol_t rol_de_geometria(const char *nombre) {
    for (size_t i = 0; i < 3; i++)
        if (strcmp(nombre, TABLA_ROLES[i].nombre) == 0)
            return TABLA_ROLES[i].rol;
    return ROL_BLOQUE;  
}

static float rol_densidad(rol_t rol) {
    float densidad = 0;
    switch(rol) {
        case ROL_BLOQUE:
            densidad = 10;
            break;
        case ROL_CHANCHO:
            densidad = 10;
            break;
        case ROL_PAJARO:
            densidad = 20;
            break;
    }
    return densidad;
}

objeto_t *objeto_crear(geometria_t *geometrias, bloque_t *bloque, size_t n_geom) {
    cuerpo_rigido_t *cr = crear_cr_vacio();
    if(cr == NULL) return NULL;

    geometria_t *geometria = cargar_geometria(geometrias, bloque_get_geometria(bloque), n_geom);
    if(geometria == NULL) {
        destruir_cr(cr);
        return NULL;
    }
    poligono_t *coordenadas = poligono_crear(geometria, geometria_get_ncords(geometria));
    if(coordenadas == NULL) {
        destruir_cr(cr);
        poligono_destruir(coordenadas);
        return NULL;
    }
    poligono_transformar(coordenadas, bloque_get_cm(bloque), bloque_get_a(bloque));

    
    objeto_t *o = malloc(sizeof(objeto_t));
    if(o == NULL) {
        destruir_cr(cr);
        poligono_destruir(coordenadas);
        return NULL;
    }

    o->material = bloque_get_material(bloque);
    o->rol = rol_de_geometria(bloque_get_material(bloque));
    o->version = 0; o->impacto_max = 0;

    float densidad = rol_densidad(o->rol);
    if(!inicializar_cr(cr, coordenadas, densidad, o->material == FIJO)) {
        objeto_destruir(o);
        poligono_destruir(coordenadas);
        return NULL;
    }

    if(o->rol == ROL_PAJARO)
        o->vida = 10;
    o->cr = cr; 
    return o;
}

objeto_t *pajaro_crear(geometria_t *geometrias, nivel_t *nivel, size_t n_geom) {
    objeto_t *pajaro = NULL;
    for(size_t i = 0; i < nivel_get_n(nivel); i++) {
        bloque_t bloque = nivel_get_bloque(nivel, i);
        if(rol_de_geometria(bloque_get_geometria) == ROL_PAJARO) {
            pajaro = objeto_crear(geometrias, &bloque, n_geom);
        }
    }
    return pajaro;
}

void objeto_arrojar(objeto_t *o, vector_t cm) {
    cr_set_cm(o->cr, cm);
}

void objeto_arrojar(objeto_t *o, vector_t v) {
    cr_set_v(o->cr, v);
}

void objeto_destruir(objeto_t *o) {
    destruir_cr(o->cr);
    free(o);
}

bool objeto_es_fijo(const objeto_t *o) {
    return o->material == FIJO;
}

void objeto_actualizar(objeto_t *o, vector_t g, float dt) {
    actualizar_cr(o->cr, g, dt);
}

void objeto_registrar_impacto(objeto_t *o, float vn) {
    float v = vn < 0 ? -v : v;
    if(v > o->impacto_max)
        o->impacto_max = vn;
}

bool objeto_evaluar(objeto_t *o, float dt, int *puntos) {
    int inc;
    if(o->rol == ROL_BLOQUE && !objeto_es_fijo(o)) {
        inc = (int)(o->impacto_max / 10);
        o->version += inc;
        *puntos += 10 * inc;
        if(o->version >= 4) {   
            o->impacto_max = 0;
            return false;
        }
    }
    if(o->rol == ROL_CHANCHO && o->impacto_max > 5) {
        *puntos += 5000;
        o->impacto_max = 0;
        return false;
    }

    if(o->rol == ROL_PAJARO) {
        o->vida -= dt;
        if(o->vida <= 10) {
            o->impacto_max = 0;
            return false;
        }
    }
    
    o->impacto_max = 0;
    return true;
}

void objetos_chocar(objeto_t *o1, objeto_t *o2, float e) {
    vector_t n; float d;
    if (!poligono_hay_interseccion(o1->cr, o2->cr, &n, &d) || objeto_es_fijo(o1) && objeto_es_fijo(o2)) 
        return;
    relajar_crs(o1->cr, o2->cr, n, d);
    vector_t p = punto_de_contacto(o1->cr, o2->cr);
    float vn = crs_choque(o1->cr, o2->cr, p, n, e);
    objeto_registrar_impacto(o1, vn);
    objeto_registrar_impacto(o2, vn);
}