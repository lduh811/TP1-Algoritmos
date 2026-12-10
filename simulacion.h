#include "EJ3.h"
#include "objeto.h"

struct mundo {
    objeto_t **objs;
    size_t n;
    long puntaje;
};

static void mundo_quitar(mundo_t *m, size_t i);

bool mundo_agregar(mundo_t *m, objeto_t *o);