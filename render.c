#include "render.h"

#define CX_MIN 20  //lo mas a la izquierda que puede ir la camara (enunciado)
#define CX_MAX 65 //lo mas a la derecha
#define ESCALA_TEXTO 10 //pixeles por unidad para las letras
#define GROSOR_ELASTICO 5 //cantidad de lineas del elastico

struct render {
    SDL_Renderer *renderer;  //dibujo""
    const asset_t *assets;   //tabla que dice que imagen 
    geometria_t *geometrias; // de aca salen los tamaños
    size_t n_geom;           //cant geometrias
    SDL_Texture **texturas; // texturas[i] es la de assets[i] (se comparten por archivo)
    size_t n;               //cantidad de assets
    bool usar_texturas;     // false: poligonos, true:texturas
};

// capas del fondo: es cuanto acompañan a la camara
struct capa {
    const char *nombre;              //nombre de asset
    float ancho, alto, y, paralaje; //tamaño, altura del borde superior y paralaje
    int desde, hasta;                //valores de i entre los que se repite
};

//tabla de las capas que van atras del juego, en orden de dibujado
static const struct capa FONDOS[] = {
    {"SKY",   54, 34, 33, 0.5f, -1, 1},  //cielo; se mueve poco
    {"TREES", 53, 24, 23, 0.5f, -1, 1},  //arboles: igual que el cielo
    {"GRASS", 39,  6,  6, 0,    -1, 2},  //pasto: fijo en el mundo
};

//la unica capa que va adelante del juego
static const struct capa FRENTE = {"GRASS2", 30, 3, 2.5f, 0, -1, 3};

//colores del modo poligonos, indexados por material
static const SDL_Color COLORES[] = {   //en el mismo orden que el enum de materiales
    {255, 200,   0, 255}, //MADERA: amarillo anaranjado
    {128, 128, 255, 255}, //VIDRIO: celeste
    {128, 128, 128, 255}, //PIEDRA: gris
    {255, 255, 255, 255}, //FIJO: blanco
    {  0, 255,   0, 255}, //PERSONAJE: verde
    {255,   0,   0, 255}, //LETRA: rojo (no deberia aparecer)
    {255,   0,   0, 255}, //FONDO: rojo (no deberia aparecer)
};


//------------------------------------coordenadas---------- 

SDL_Point mundo_a_pantalla(const camara_t *cam, vector_t p) {
    SDL_Point q;  //punto en pixeles 
    q.x = VENTANA_ANCHO / 2 + (p.x - cam->c.x) * cam->e; //distancia a la camara, escalada y centrada
    q.y = VENTANA_ALTO / 2 - (p.y - cam->c.y) * cam->e; // en pantalla v crece hacia abajo
    return q;  ///devuelve por copia
}

vector_t pantalla_a_mundo(const camara_t *cam, int u, int v) {
    vector_t p; //punto del mundo
    p.x = cam->c.x + (u - VENTANA_ANCHO / 2) / cam->e; //cuenta inversa en x
    p.y = cam->c.y - (v - VENTANA_ALTO / 2) / cam->e;  //cuenta inversa en y
    return p;
}

void camara_arrastrar(camara_t *cam, int du) {
    cam->c.x -= du / cam->e;      // el mundo sigue al mouse, la camara va al revws
    if(cam->c.x < CX_MIN) cam->c.x = CX_MIN;  //tope izquierdo
    if(cam->c.x > CX_MAX) cam->c.x = CX_MAX;  //tope derecho
}


//--------------------------------carga de texturss-------------------

//indice del primer asset que usa el mismo archivo que assets[i]
static size_t primero_con_archivo(const asset_t *assets, size_t i) {
    size_t j = 0;
    while(strncmp(assets[j].archivo, assets[i].archivo, sizeof(assets[i].archivo)) != 0)//mientraas sean distintos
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
    r->renderer = renderer;  //guardo las referencias (no copio)
    r->assets = assets;
    r->geometrias = geometrias;
    r->n_geom = n_geom;
    r->n = n;
    r->usar_texturas = false;    //arrancamos en poligonos

    for(size_t i = 0; i < n; i++) {   //recorro todos los assetes
        size_t j = primero_con_archivo(assets, i);
        if(j < i) {  //ese archivo ya cargo antes
            r->texturas[i] = r->texturas[j];
            continue;
        }
        char ruta[256];  //carpeta + nombre del archivo
        snprintf(ruta, sizeof(ruta), "%s%.50s", dir, assets[i].archivo);  //%.50s: no lee mas de 50 caracteres
        r->texturas[i] = IMG_LoadTexture(renderer, ruta);  //cargo la imagen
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
        if(r->texturas[i] != NULL && primero_con_archivo(r->assets, i) == i) //solo la primera vez, para no liberar dos veces
            SDL_DestroyTexture(r->texturas[i]);
    free(r->texturas);
    free(r);
}

void render_alternar_modo(render_t *r) {
    r->usar_texturas = !r->usar_texturas;//invierte el modo
}


//-------------------------------------auxiliares de dibujo----------------------

//devuelve el indice del asset, o r->n si no esta
static size_t buscar_asset(const render_t *r, const char *geometria, int material, int version) {
    for(size_t i = 0; i < r->n; i++) //busqueda lineal por tabla
        if(strncmp(r->assets[i].geometria, geometria, sizeof(r->assets[i].geometria)) == 0 && //mismo sin nombre
           r->assets[i].material == material && r->assets[i].version == version) //mismo material y daño
            return i;
    return r->n;
}

//arma el rectangulo de la imagen que corresponde al asset
static SDL_Rect recorte_de(const asset_t *a) {
    SDL_Rect rec = {a->posicion[0], a->posicion[1], a->tamano[0], a->tamano[1]}; //x,y ancho, alto
    return rec;
}

// dibuja un asset completo o recortado, con su esquina superior izquierda en p (mundo)
static void dibujar_en_esquina(const render_t *r, const camara_t *cam, size_t i,vector_t p, float ancho, float alto, bool recortar) {
    if(i == r->n) return;//no habia asset
    SDL_Point q = mundo_a_pantalla(cam, p);// esquina en pixeles
    SDL_Rect destino = {q.x, q.y, ancho * cam->e, alto * cam->e};//tamaño escalado
    SDL_Rect recorte = recorte_de(&r->assets[i]);
    if(recortar)
        SDL_RenderCopy(r->renderer, r->texturas[i], &recorte, &destino);
    else
        SDL_RenderCopy(r->renderer, r->texturas[i], NULL, &destino); //NULL = imagen entera
}

//dibuja una capa repetida de costado
static void dibujar_capa(const render_t *r, const camara_t *cam, const struct capa *c) {
    size_t a = buscar_asset(r, c->nombre, FONDO, 0); //lo busca solo una vez
    for(int i = c->desde; i <= c->hasta; i++) {
        vector_t p = {c->ancho * i + c->paralaje * cam->c.x, c->y}; //formula del enunciado
        dibujar_en_esquina(r, cam, a, p, c->ancho, c->alto, false); //imagen completa
    }
}

//dibuja una de las dos partes de la gomera en la posicion p
static void dibujar_gomera_parte(const render_t *r, const camara_t *cam, const char *nombre,
                                 vector_t p) {
    size_t i = 0;
    while(i < r->n && strncmp(r->assets[i].geometria, nombre, sizeof(r->assets[i].geometria)) != 0) //busco solo por nombre
        i++;
    geometria_t *geom = cargar_geometria(r->geometrias, (char *)nombre, r->n_geom);//para el tamañno
    if(i == r->n || geom == NULL) return;//falta algo no dibuja
    dibujar_en_esquina(r, cam, i, p, geom->ancho, geom->alto, true);//con recorte
}

static void dibujar_elastico(const render_t *r, const camara_t *cam, const gomera_t *g) {
    if(!gomera_esta_tomada(g)) return;//sin tensar no hay elastico que ver
    SDL_Point a = mundo_a_pantalla(cam, gomera_get_pos(g)); //punto fijo de la gomera
    SDL_Point b = mundo_a_pantalla(cam, gomera_get_elastico(g));// punto estirada
    SDL_SetRenderDrawColor(r->renderer, 0x30, 0x17, 0x08, 0xFF);//marron del enunciado
    for(int k = 0; k < GROSOR_ELASTICO; k++)//5 lineas, cada una un pixel mas abajo
        SDL_RenderDrawLine(r->renderer, a.x, a.y + k, b.x, b.y + k);
}


//----------------------objetos------------------------

static void dibujar_poligono(const render_t *r, const camara_t *cam, const objeto_t *o) {
    const poligono_t *p = objeto_get_poligono(o);  //geometria ya rotada y trasladada
    SDL_Color c = COLORES[objeto_get_material(o)]; //color por tabla
    SDL_SetRenderDrawColor(r->renderer, c.r, c.g, c.b, c.a);

    size_t n = poligono_get_largo(p);  //cantidad de vertices
    for(size_t i = 0; i < n; i++) {    //un lado por vertice
        SDL_Point a = mundo_a_pantalla(cam, poligono_get_coordenada(p, i));
        SDL_Point b = mundo_a_pantalla(cam, poligono_get_coordenada(p, (i + 1) % n)); //%n cierre de la figura
        SDL_RenderDrawLine(r->renderer, a.x, a.y, b.x, b.y);
    }
}

static void dibujar_textura(const render_t *r, const camara_t *cam, const objeto_t *o) {
    const geometria_t *geom = objeto_get_geometria(o); //nombre y tamaño
    size_t i = buscar_asset(r, geom->nombre, objeto_get_material(o), objeto_get_version(o));
    if(i == r->n) return;

    const poligono_t *p = objeto_get_poligono(o);
    vector_t cm = poligono_get_cm(p);  //centro del objeto
    vector_t esquina = {cm.x - geom->ancho / 2, cm.y + geom->alto / 2};  //superior izquiera, sin rotar

    SDL_Point q = mundo_a_pantalla(cam, esquina);
    SDL_Rect destino = {q.x, q.y, geom->ancho * cam->e, geom->alto * cam->e};  //donde y de que tamaño
    SDL_Point centro = {destino.w / 2, destino.h / 2};  //eje de giro, relativo al destino
    SDL_Rect recorte = recorte_de(&r->assets[i]);  //que parte de la imagen

    // SDL gira en sentido horario y en grados, por eso el menos
    SDL_RenderCopyEx(r->renderer, r->texturas[i], &recorte, &destino,-poligono_get_a(p) * 180 / PI, &centro, SDL_FLIP_NONE);
}


//--------------------------------texto-------------

//(u, v) en coordenadas fijas de pantalla: no depende de la cámara
static void escribir(const render_t *r, const char *texto, int u, int v) {
    for(; *texto != '\0'; texto++) {  //un caracter por vuelta
        char letra[2] = {*texto, '\0'};  //string de una letra, asi se llama su geometria
        size_t i = buscar_asset(r, letra, LETRA, 0);
        geometria_t *geom = cargar_geometria(r->geometrias, letra, r->n_geom);
        if(i == r->n || geom == NULL) continue;  //caracter sin dibujo: lo salteo

        SDL_Rect recorte = recorte_de(&r->assets[i]);
        SDL_Rect destino = {u, v, geom->ancho * ESCALA_TEXTO, geom->alto * ESCALA_TEXTO};
        SDL_RenderCopy(r->renderer, r->texturas[i], &recorte, &destino);
        u += destino.w;  //avanza el ancho de la letra
    }
}


//-------------------------------------cuadro completo-------------------

void render_dibujar(const render_t *r, const camara_t *cam, const mundo_t *m, const gomera_t *g) {
    if(r->usar_texturas)
        SDL_SetRenderDrawColor(r->renderer, 0x92, 0xCB, 0xDD, 0xFF);//celeste
    else
        SDL_SetRenderDrawColor(r->renderer, 0, 0, 0, 0xFF);//negro
    SDL_RenderClear(r->renderer);//pintaa todo y borra el cuadro anterior

    vector_t atras = {1, 11};           //posiciones de la gomera (enunciado)
    vector_t adelante = {-0.35, 11.5};
    
    //lo que se dibuja despues tapa a lo anterior
    if(r->usar_texturas) {
        for(size_t i = 0; i < sizeof(FONDOS) / sizeof(FONDOS[0]); i++)//cantidad de capas
            dibujar_capa(r, cam, &FONDOS[i]);
        dibujar_gomera_parte(r, cam, "GOMERA INF", atras);
    }

    dibujar_elastico(r, cam, g);//en los dos modos

    for(size_t i = 0; i < mundo_get_n(m); i++) { //todos los objetos vivos
        const objeto_t *o = mundo_get_objeto(m, i);
        if(r->usar_texturas)
            dibujar_textura(r, cam, o);
        else
            dibujar_poligono(r, cam, o);
    }

    if(r->usar_texturas) {  //lo que va por delante
        dibujar_gomera_parte(r, cam, "GOMERA SUP", adelante);
        dibujar_capa(r, cam, &FRENTE);

        char puntaje[32];
        snprintf(puntaje, sizeof(puntaje), "SCORE: %ld", mundo_get_puntaje(m));
        escribir(r, puntaje, VENTANA_ANCHO - 200, 20);
    }
}
