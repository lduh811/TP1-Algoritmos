#include "render.h"

#define CX_MIN 20
#define CX_MAX 65
#define ESCALA_TEXTO 1
#define GROSOR_ELASTICO 5

static const struct capa FONDOS[] = {
    {"SKY", 54, 34, 33, 0.5f, -1, 1},
    {"TREES", 53, 24, 23, 0.5f, -1, 1}, 
    {"GRASS", 39, 6, 6, 0, -1, 2}, 
};

static const struct capa FRENTE = {"GRASS2", 30, 3, 2.5f, 0, -1, 3};

static const SDL_Color COLORES[] = {
    {255, 200, 0, 255},
    {128, 128, 255, 255},
    {128, 128, 128, 255},
    {255, 255, 255, 255},
    {0, 255, 0, 255},
    {255, 0, 0, 255},
    {255, 0, 0, 255},
};

SDL_Point mundo_a_pantalla(const camara_t *cam, vector_t p) {
    SDL_Point q;
    q.x = VENTANA_ANCHO / 2 + (p.x - cam->c.x) * cam->e; 
    q.y = VENTANA_ALTO / 2 - (p.y - cam->c.y) * cam->e;
    return q;
}

vector_t pantalla_a_mundo(const camara_t *cam, int u, int v) {
    vector_t p;
    p.x = cam->c.x + (u - VENTANA_ANCHO / 2) / cam->e;
    p.y = cam->c.y - (v - VENTANA_ALTO / 2) / cam->e;
    return p;
}

void camara_arrastrar(camara_t *cam, int du) {
    cam->c.x -= du / cam->e;
    if(cam->c.x < CX_MIN) cam->c.x = CX_MIN;  
    if(cam->c.x > CX_MAX) cam->c.x = CX_MAX; 
}

static size_t primero_con_archivo(const asset_t *assets, size_t i) {
    size_t j = 0;
    while(strncmp(assets[j].archivo, assets[i].archivo, sizeof(assets[i].archivo)) != 0)
        j++;  
    return j;
}


render_t *render_crear(SDL_Renderer *renderer, const asset_t *assets, size_t n,geometria_t *geometrias, size_t n_geom, const char *dir) {
    render_t *r = malloc(sizeof(render_t));
    if(r == NULL) return NULL;

    r->texturas = calloc(n, sizeof(SDL_Texture *));
    if(r->texturas == NULL) {
        free(r);
        return NULL;
    }
    r->renderer = renderer; 
    r->assets = assets;
    r->geometrias = geometrias;
    r->n_geom = n_geom;
    r->n = n;
    r->usar_texturas = false;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");

    for(size_t i = 0; i < n; i++) {
        size_t j = primero_con_archivo(assets, i);
        if(j < i) { 
            r->texturas[i] = r->texturas[j];
            continue;
        }
        char ruta[256];
        strcpy(ruta, dir);
        strcat(ruta, assets[i].archivo);
        r->texturas[i] = IMG_LoadTexture(renderer, ruta);
        if(r->texturas[i] == NULL) {
            fprintf(stderr, "Error al cargar %s\n", ruta);
            render_destruir(r);  
            return NULL;
        }
    }
    return r;
}

void render_destruir(render_t *r) {
    if(r == NULL) return;
    for(size_t i = 0; i < r->n; i++)
        if(r->texturas[i] != NULL && primero_con_archivo(r->assets, i) == i)
            SDL_DestroyTexture(r->texturas[i]);
    free(r->texturas);
    free(r);
}

void render_alternar_modo(render_t *r) {
    r->usar_texturas = !r->usar_texturas;
}


static size_t buscar_asset(const render_t *r, const char *geometria, int material, int version) {
    for(size_t i = 0; i < r->n; i++)
        if(strncmp(r->assets[i].geometria, geometria, sizeof(r->assets[i].geometria)) == 0 &&
           r->assets[i].material == material && r->assets[i].version == version)
            return i;
    return r->n;
}

static SDL_Rect recorte_de(const asset_t *a) {
    SDL_Rect rec = {a->posicion[0], a->posicion[1], a->tamano[0], a->tamano[1]};
    return rec;
}

static void dibujar_en_esquina(const render_t *r, const camara_t *cam, size_t i,vector_t p, float ancho, float alto, bool recortar) {
    if(i == r->n) return;
    SDL_Point q = mundo_a_pantalla(cam, p);
    SDL_Rect destino = {q.x, q.y, ancho * cam->e, alto * cam->e};
    SDL_Rect recorte = recorte_de(&r->assets[i]);
    if(recortar)
        SDL_RenderCopy(r->renderer, r->texturas[i], &recorte, &destino);
    else
        SDL_RenderCopy(r->renderer, r->texturas[i], NULL, &destino);
}

static void dibujar_capa(const render_t *r, const camara_t *cam, const struct capa *c) {
    size_t a = buscar_asset(r, c->nombre, FONDO, 0);
    for(int i = c->desde; i <= c->hasta; i++) {
        vector_t p = {c->ancho * i + c->paralaje * cam->c.x, c->y};
        dibujar_en_esquina(r, cam, a, p, c->ancho, c->alto, false);
    }
}

static void dibujar_gomera_parte(const render_t *r, const camara_t *cam, const char *nombre,
                                 vector_t p) {
    size_t i = 0;
    while(i < r->n && strncmp(r->assets[i].geometria, nombre, sizeof(r->assets[i].geometria)) != 0)
        i++;
    if(i == r->n) return;
    geometria_t *geom = cargar_geometria(r->geometrias, nombre, r->n_geom);
    if(geom == NULL) {
        dibujar_en_esquina(r, cam, i, p, r->assets[i].tamano[0] / cam->e, r->assets[i].tamano[1] / cam->e, true);
        return;
    }
    dibujar_en_esquina(r, cam, i, p, geom->ancho, geom->alto, true);
}

static void dibujar_centrado(const render_t *r, const camara_t *cam, const char *nombre, vector_t c) {
    size_t i = buscar_asset(r, nombre, PERSONAJE, 0);
    geometria_t *geom = cargar_geometria(r->geometrias, nombre, r->n_geom);
    if(i == r->n || geom == NULL) return;
    vector_t esquina = {c.x - geom->ancho / 2, c.y + geom->alto / 2};
    dibujar_en_esquina(r, cam, i, esquina, geom->ancho, geom->alto, true);
}

static void dibujar_elastico(const render_t *r, const camara_t *cam, const gomera_t *g) {
    if(!gomera_esta_tomada(g)) return;
    SDL_Point a = mundo_a_pantalla(cam, gomera_get_pos(g));
    SDL_Point b = mundo_a_pantalla(cam, gomera_get_elastico(g));
    SDL_SetRenderDrawColor(r->renderer, 0x30, 0x17, 0x08, 0xFF);
    for(int k = 0; k < GROSOR_ELASTICO; k++)
        SDL_RenderDrawLine(r->renderer, a.x, a.y + k, b.x, b.y + k);
}



static void dibujar_poligono(const render_t *r, const camara_t *cam, const objeto_t *o) {
    const poligono_t *p = objeto_get_poligono(o);
    SDL_Color c = COLORES[objeto_get_material(o)];
    SDL_SetRenderDrawColor(r->renderer, c.r, c.g, c.b, c.a);

    size_t n = poligono_get_largo(p);
    for(size_t i = 0; i < n; i++) {
        SDL_Point a = mundo_a_pantalla(cam, poligono_get_coordenada(p, i));
        SDL_Point b = mundo_a_pantalla(cam, poligono_get_coordenada(p, (i + 1) % n));
        SDL_RenderDrawLine(r->renderer, a.x, a.y, b.x, b.y);
    }
}

static void dibujar_textura(const render_t *r, const camara_t *cam, const objeto_t *o) {
    const geometria_t *geom = objeto_get_geometria(o, r->geometrias, r->n_geom);
    size_t i = buscar_asset(r, geom->nombre, objeto_get_material(o), objeto_get_version(o));
    if(i == r->n) return;

    const poligono_t *p = objeto_get_poligono(o);
    vector_t cm = poligono_get_cm(p);
    vector_t esquina = {cm.x - geom->ancho / 2, cm.y + geom->alto / 2};

    SDL_Point q = mundo_a_pantalla(cam, esquina);
    SDL_Rect destino = {q.x, q.y, geom->ancho * cam->e, geom->alto * cam->e};
    SDL_Point centro = {destino.w / 2, destino.h / 2};
    SDL_Rect recorte = recorte_de(&r->assets[i]);

    SDL_RenderCopyEx(r->renderer, r->texturas[i], &recorte, &destino,-poligono_get_a(p) * 180 / PI, &centro, SDL_FLIP_NONE);
}



static void escribir(const render_t *r, const char *texto, int u, int v) {
    for(; *texto != '\0'; texto++) {
        char letra[2] = {*texto, '\0'};
        size_t i = buscar_asset(r, letra, LETRA, 0);
        if(i == r->n) continue;

        SDL_Rect recorte = recorte_de(&r->assets[i]);
        SDL_Rect destino = {u, v, recorte.w * ESCALA_TEXTO, recorte.h * ESCALA_TEXTO};
        SDL_RenderCopy(r->renderer, r->texturas[i], &recorte, &destino);
        u += destino.w;
    }
}



static void numero_a_texto(long n, char texto[]) {
    char al_reves[20];
    size_t k = 0;
    if(n == 0)
        al_reves[k++] = '0';
    while(n > 0) {
        al_reves[k++] = '0' + n % 10;
        n /= 10;
    }
    size_t j = 0;
    while(k > 0)
        texto[j++] = al_reves[--k];
    texto[j] = '\0';
}

void render_dibujar(const render_t *r, const camara_t *cam, const mundo_t *m, const gomera_t *g) {
    if(r->usar_texturas)
        SDL_SetRenderDrawColor(r->renderer, 0x92, 0xCB, 0xDD, 0xFF);
    else
        SDL_SetRenderDrawColor(r->renderer, 0, 0, 0, 0xFF);
    SDL_RenderClear(r->renderer);

    vector_t atras = {1, 11}; 
    vector_t adelante = {-0.35, 11.5};
    
    if(r->usar_texturas) {
        for(size_t i = 0; i < sizeof(FONDOS) / sizeof(FONDOS[0]); i++)
            dibujar_capa(r, cam, &FONDOS[i]);
        dibujar_gomera_parte(r, cam, "GOMERA ATRAS", atras);
    }

    dibujar_elastico(r, cam, g);

    if(r->usar_texturas && gomera_esta_tomada(g)) {
        dibujar_centrado(r, cam, "BADANA", gomera_get_elastico(g));
        dibujar_centrado(r, cam, "PAJARO", gomera_get_elastico(g));
    }

    for(size_t i = 0; i < mundo_get_n(m); i++) { 
        const objeto_t *o = mundo_get_objeto(m, i);
        if(r->usar_texturas)
            dibujar_textura(r, cam, o);
        else
            dibujar_poligono(r, cam, o);
    }

    if(r->usar_texturas) {
        dibujar_gomera_parte(r, cam, "GOMERA ADEL", adelante);
        dibujar_capa(r, cam, &FRENTE);

        char numero[20];
        char puntaje[32];
        numero_a_texto(mundo_get_puntaje(m), numero);
        strcpy(puntaje, "SCORE: ");
        strcat(puntaje, numero);
        escribir(r, puntaje, VENTANA_ANCHO - 200, 20);
    }
}
