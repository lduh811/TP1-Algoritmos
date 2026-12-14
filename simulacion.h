#include "EJ3.h"
#include "objeto.h"

struct mundo {
    objeto_t **objs; //arreglo dinámico de n objetos
    size_t n;
    long puntaje; //puntos acumulados en el mundo
};
typedef struct mundo mundo_t;

mundo_t *mundo_crear(nivel_t *nivel, geometria_t *geometrias, size_t n_geom); //A partir de un nivel y una lista con geometrias crea un mundo
void mundo_destruir(mundo_t *m); //elimina el mundo y todos sus objetos
static void mundo_quitar(mundo_t *m, size_t i); //saca el objeto m->objs[i]
bool mundo_agregar(mundo_t *m, objeto_t *o); //agrega el objeto o al final de m->objs[]
void actualizar_mundo(mundo_t *m, vector_t g, float dt, float e); //avanza el mundo un dt y suma puntos si corresponde
size_t mundo_get_n_personajes(mundo_t *m);
void mundo_disparar(mundo_t *m, objeto_t *pajaro, vector_t cm, vector_t v) ; //agrega el objeto en cm con velocidad v 
bool mundo_disparar_pajaro(mundo_t *m, bloque_t *bloques, size_t n_bloques, geometria_t *geometrias, size_t n_geom, vector_t cm, vector_t v); //recibe una lista de bloques y de geometrias, busca un PAJARO y lo dispara en el cm con velocidad v. Devuelve false si no encuentra un PAJARO.

struct gomera {
    vector_t pos; //posición de la gomera
    vector_t elastico; //estiramiento de la gomera
    float radio_min; //radio minimo de click para agarrar la gomera
    float largo_min; //largo minimo de estiramiento antes de soltar
    float largo_max; //largo máximo de estiramiento antes de soltar
    bool tomada; //indica si la gomera esta tomada (true) o no (false)
};
typedef struct gomera gomera_t;

gomera_t *gomera_crear(vector_t pos, float click_min, float largo_min, float largo_max);
void gomera_destruir(gomera_t *g);
bool gomera_tomar(gomera_t *g, vector_t mouse); // true si el click está a menos de click_min
void gomera_tensar(gomera_t *g, vector_t mouse); // limita la longitud a l_max
bool gomera_soltar(gomera_t *g, vector_t mouse, vector_t *cm, vector_t *vel); // false si < largo_min. calcula la velocidad del objeto cuando se suelta