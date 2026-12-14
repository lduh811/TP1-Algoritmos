#include "EJ3.h"
#include "objeto.h"

struct mundo {
    objeto_t **objs;
    size_t n;
    long puntaje;
};
typedef struct mundo mundo_t;

mundo_t *mundo_crear(nivel_t *nivel, geometria_t *geometrias, size_t n_geom); //A partir de un nivel y una lista con geometrias crea un mundo
void mundo_destruir(mundo_t *m); //elimina el mundo y todos sus objetos
static void mundo_quitar(mundo_t *m, size_t i); //saca el objeto m->objs[i]
bool mundo_agregar(mundo_t *m, objeto_t *o); //agrega el objeto o al final de m->objs[]
void actualizar_mundo(mundo_t *m, vector_t g, float dt, float e); //avanza el mundo un dt y suma puntos si corresponde
void mundo_disparar(mundo_t *m, vector_t cm, vector_t v); //agrega un pajaro en cm con velocidad v 

struct gomera {
    vector_t pos;
    vector_t elastico;
    float radio_min;
    float largo_min;
    float largo_max;
    bool tomada;
};
typedef struct gomera gomera_t;

gomera_t *gomera_crear(vector_t pos, float click_min, float largo_min, float largo_max);
bool gomera_tomar(gomera_t *g, vector_t mouse); // true si el click está a menos de 2
void gomera_tensar(gomera_t *g, vector_t mouse); // limita la longitud a l_max
bool gomera_soltar(gomera_t *g, vector_t mouse, vector_t *cm, vector_t *vel); // false si < 2