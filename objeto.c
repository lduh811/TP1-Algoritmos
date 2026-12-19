#include "objeto.h"


static rol_t rol_de_geometria(const char *nombre) {
    for (size_t i = 0; i < 3; i++)
        if (strcmp(nombre, TABLA_ROLES[i].nombre) == 0)
            return TABLA_ROLES[i].rol;
    return ROL_BLOQUE;  
}

static float rol_densidad(rol_t rol) {
    float densidad = 10;
    for (size_t i = 0; i < 3; i++)
        if (TABLA_ROLES[i].rol == rol)
            densidad = TABLA_ROLES[i].densidad;
    return densidad;
}

objeto_t *objeto_crear(geometria_t *geometrias, bloque_t *bloque, size_t n_geom) {
    cuerpo_rigido_t *cr = crear_cr_vacio();
    if(cr == NULL) return NULL;

    char *nombre = bloque_get_geometria(bloque);
    geometria_t *geometria = cargar_geometria(geometrias, nombre, n_geom);
    if(geometria == NULL) {
        destruir_cr(cr);
        return NULL;
    }
    poligono_t *coordenadas = poligono_crear(geometria_get_cs(geometria), geometria_get_ncords(geometria));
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

    strcpy(o->nombre, nombre);
    o->material = bloque_get_material(bloque);
    o->rol = rol_de_geometria(o->nombre);
    o->version = 0; o->impacto_max = 0;

    float densidad = rol_densidad(o->rol);
    bool fijo = (o->material == FIJO);
    if(!inicializar_cr(cr, coordenadas, densidad, fijo)) {
        objeto_destruir(o);
        poligono_destruir(coordenadas);
        return NULL;
    }
    if(o->material == PERSONAJE)
        o->vida = 5;

    poligono_destruir(coordenadas);
    o->cr = cr; 
    return o;
}



objeto_t *pajaro_crear(geometria_t *geometrias, size_t n_geom) {
    cuerpo_rigido_t *cr = crear_cr_vacio();
    if(cr == NULL) return NULL;

    geometria_t *geometria = cargar_geometria(geometrias, "PAJARO", n_geom);
    if(geometria == NULL) {
        destruir_cr(cr);
        return NULL;
    }
    poligono_t *coordenadas = poligono_crear(geometria_get_cs(geometria), geometria_get_ncords(geometria));
    if(coordenadas == NULL) {
        destruir_cr(cr);
        poligono_destruir(coordenadas);
        return NULL;
    }

    
    objeto_t *o = malloc(sizeof(objeto_t));
    if(o == NULL) {
        destruir_cr(cr);
        poligono_destruir(coordenadas);
        return NULL;
    }

    strcpy(o->nombre, "PAJARO");
    o->material = PERSONAJE;
    o->rol = rol_de_geometria("PAJARO");
    o->version = 0; o->impacto_max = 0;

    float densidad = rol_densidad(o->rol);
    if(!inicializar_cr(cr, coordenadas, densidad, false)) {
        objeto_destruir(o);
        poligono_destruir(coordenadas);
        return NULL;
    }
    
    poligono_destruir(coordenadas);
    o->vida = 5;
    o->cr = cr; 
    return o;    
}

const poligono_t *objeto_get_poligono(const objeto_t *o) {
    return cr_get_geom(o->cr);
}

const geometria_t *objeto_get_geometria(const objeto_t *o, geometria_t *geometrias, size_t n_geom) {
    return cargar_geometria(geometrias, o->nombre, n_geom);
}

int objeto_get_version(const objeto_t *o) {
    return o->version;
}

enum materiales_t objeto_get_material(const objeto_t *o) {
    return o->material;
}

rol_t objeto_get_rol(const objeto_t *o) {
    return o->rol;
}

void objeto_posicionar(objeto_t *o, vector_t cm) {
    cr_set_cm(o->cr, cm);
}

void objeto_arrojar(objeto_t *o, vector_t v) {
    cr_set_v(o->cr, v);
}

void objeto_destruir(objeto_t *o) {
    destruir_cr(o->cr);
    free(o);
}

bool objeto_es_fijo(objeto_t *o) {
    return o->material == FIJO;
}

void objeto_actualizar(objeto_t *o, vector_t g, float dt) {
    actualizar_cr(o->cr, g, dt);
}

void objeto_registrar_impacto(objeto_t *o, float vn) {
    float v = vn < 0 ? -vn : vn;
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

    if(o->rol == ROL_PAJARO || o->rol == ROL_CHANCHO) {
        o->vida -= dt;
        if(o->vida <= 0) {
            o->impacto_max = 0;
            return false;
        }
    }
    
    o->impacto_max = 0;
    return true;
}

bool objetos_chocar(objeto_t *o1, objeto_t *o2, float e, vector_t *contacto) {
    vector_t n; float d;
    if (!poligono_hay_interseccion(cr_get_geom(o1->cr), cr_get_geom(o2->cr), &n, &d) || (objeto_es_fijo(o1) && objeto_es_fijo(o2))) 
        return false;
    relajar_crs(o1->cr, o2->cr, n , d);
    vector_t p = punto_de_contacto(o1->cr, o2->cr);
    float vn = crs_choque(o1->cr, o2->cr, p, n, e);
    objeto_registrar_impacto(o1, vn);
    objeto_registrar_impacto(o2, vn);
    *contacto = p; return true;
}
