/*Esta librería es una especie de condensación bloque_t-cuerpo_rigido_t.
la principal utilidad esta en la parte de los choques y versiones*/

#include "EJ3.h"

typedef struct {
    cuerpo_rigido_t *cr;     // fisica asociada al objeto
    materiales_t material;   // MADERA, VIDRIO, PERSONAJE...
    size_t idx_geometria;    // para saber qué es (PIG, PIG2, PAJARO...) y cómo dibujarlo
    int version;             // arranca en 0
    float impacto_max;       // max |vN| recibido en el paso actual
    float vida;              // solo lo usa el PAJARO (10 s)
} objeto_t;

objeto_t *objeto_crear(geometria_t *g, size_t idx, materiales_t mat, vector_t cm, double ang, float densidad);
void objeto_destruir(objeto_t *o);
bool objeto_es_fijo(const objeto_t *o);
void objeto_registrar_impacto(objeto_t *o, float vn);   // impacto_max = max(impacto_max, vn)
int objeto_evaluar(objeto_t *o, float dt, bool *destruido); // devuelve puntos ganados

