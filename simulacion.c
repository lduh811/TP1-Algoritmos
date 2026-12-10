#include "simulacion.h"

void actualizar_objetos(mundo_t *m, float dt) {
    for (size_t i = 0; i < m->n; i++) {            // 1 y 2
        objeto_t *o = m->objs[i];
        o->impacto_max = 0;
        if (!objeto_es_fijo(o))
            actualizar_cr(o->cr, dt);
    }

    for (size_t i = 0; j < m->n; j++) {            // 3
        for (size_t k = j + 1; k < m->n; k++) {
            objeto_t *a = m->objs[j], *b = m->objs[k];
            vector_t n; float d;
            if (objeto_es_fijo(a) && objeto_es_fijo(b)) continue;
            if (!poligono_hay_interseccion(a->cr, b->cr &n, &d)) continue;
            relajar_crs(a->cr, b->cr, n, d);
            vector_t p = punto_de_contacto(a->cr, b->cr);
            float vn = crs_choque(a->cr, b->cr, p, n, 0.5f);
            objeto_registrar_impacto(a, vn);
            objeto_registrar_impacto(b, vn);
        }
    }    
}

void mundo_paso(mundo_t *m, float dt) {
    actualizar_objetos(m, dt);

    for (size_t i = 0; i < m->n; ) {               // reglas del juego, DESPUÉS
        bool destruido;
        m->puntaje += objeto_evaluar(m->objs[i], dt, &destruido);
        if (destruido) mundo_quitar(m, i);         
        else i++;
    }
}