#include "EJ3.h"
#include "objeto.h"

struct mundo {
    objeto_t **objs;
    size_t n;
    long puntaje;
};
typedef struct mundo mundo_t;

static void mundo_quitar(mundo_t *m, size_t i); //saca el objeto m->objs[i]

bool mundo_agregar(mundo_t *m, objeto_t *o); //agrega el objeto o al final de m->objs[]

void actualizar_mundo(mundo_t *m, float dt); //avanza el mundo un dt y suma puntos si corresponde