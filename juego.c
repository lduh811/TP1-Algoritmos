#include "juego.h"

juego_t *juego_crear() {
    juego_t *j = malloc(sizeof(juego_t));
    if(j == NULL) return NULL;
    
    j->assets = NULL; j->n_assets = 0;
    j->geometrias = NULL; j->n_geom = 0;
    j->gomera = NULL;
    j->mundo = NULL;
    j->nivel = NULL;

    return j;
}

bool juego_cargar(juego_t *juego, FILE *f) {
    size_t n_geom = 0;
    geometria_t *geometrias = leer_geometrias(f,&n_geom);
    if(geometrias == NULL) {
        fprintf(stderr, "No se pudieron leer las geometrías.\n");
        return NULL;
    }

    size_t n_assets = 0;
    asset_t *assets = leer_assets(f,&n_assets);
    if(assets == NULL) {
        fprintf(stderr, "No se pudieron leer los assets.\n");
        destruir_geometrias(geometrias, n_geom);
        return NULL;
    }

    nivel_t *nivel = leer_nivel(f);
    if(nivel == NULL) {
        fprintf(stderr, "No se pudo leer el nivel.\n");
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        return NULL;
    }

    mundo_t *m = mundo_crear(nivel, geometrias, n_geom);
    if(m == NULL) {
        fprintf(stderr, "Error al crear el mundo.\n");  
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        return NULL;
    }
    vector_t pos_gomera = {1.5, 9};
    gomera_t *gomera = gomera_crear(pos_gomera, 2, 2, 7.5);
    if(gomera == NULL) {
        fprintf(stderr, "Error al crear la gomera.\n");  
        mundo_destruir(m);
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        destruir_nivel(nivel);
        return NULL;
    }

    juego->assets = assets; juego->n_assets = n_assets;
    juego->geometrias = geometrias; juego->n_geom = n_geom;
    juego->gomera = gomera;
    juego->mundo = m;
    juego->nivel = nivel;
    
    return juego;
}

static void juego_liberar_nivel(juego_t *j) {
    if(j->mundo != NULL) {
        mundo_destruir(j->mundo); 
        j->mundo = NULL; 
    }
    if (j->nivel != NULL) { 
        destruir_nivel(j->nivel); 
        j->nivel = NULL; 
    }
}

void juego_destruir(juego_t *j) {
    juego_liberar_nivel(j);
    if(j->gomera != NULL)     
        gomera_destruir(j->gomera);
    if(j->assets != NULL)     
        destruir_assets(j->assets, j->n_assets);
    if(j->geometrias != NULL) 
        destruir_geometrias(j->geometrias, j->n_geom);
    free(j);
}

bool juego_avanzar_nivel(juego_t *j, FILE *f) {
    juego_liberar_nivel(j);

    j->nivel = leer_nivel(f);
    if (j->nivel == NULL) return false;

    j->mundo = mundo_crear(j->nivel, j->geometrias, j->n_geom);
    if(j->mundo == NULL) return false;
    
    return true;
}

mundo_t *juego_get_mundo(juego_t *j) {
    return j->mundo;
}


gomera_t *juego_get_gomera(juego_t *j) {
    return j->gomera;
}

asset_t *juego_get_assets(juego_t *j) {
    return j->assets;
}

size_t juego_get_n_assets(juego_t *j) {
    return j->n_assets;
}

geometria_t *juego_get_geometrias(juego_t *j) {
    return j->geometrias;
}

size_t juego_get_n_geom(juego_t *j) {
    return j->n_geom;
}

nivel_t *juego_get_nivel(juego_t *j) {
    return j->nivel;
}

void juego_disparar(juego_t *j, vector_t mouse) {
    vector_t pajaro_vel, pajaro_cm;
    if(gomera_soltar(j->gomera, mouse, &pajaro_cm, &pajaro_vel)) {
        if(!mundo_disparar_pajaro(j->mundo, j->geometrias, j->n_geom, pajaro_cm, pajaro_vel)) {
            fprintf(stderr, "No se pudo disparar el pájaro.\n");
        } 
    }
}