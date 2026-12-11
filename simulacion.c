#include "simulacion.h"

void actualizar_mundo(mundo_t *m, float dt) {
    for (size_t i = 0; i < m->n; i++) {            // 1 y 2
        objeto_t *o = m->objs[i];
        o->impacto_max = 0;
        if (!objeto_es_fijo(o))
            if(!objeto_actualizar(o->cr, dt, &m->puntaje))
                mundo_quitar(m, i);
    }

    for (size_t j = 0; j < m->n; j++) {            // 3
        for (size_t k = j + 1; k < m->n; k++)
            objetos_chocar(m->objs[j], m->objs[k]);
    }    
}