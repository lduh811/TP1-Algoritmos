/*Esta librería es una especie de condensación bloque_t-cuerpo_rigido_t.
la principal utilidad esta en la parte de los choques y versiones*/

#include "EJ3.h"

typedef enum { ROL_BLOQUE, ROL_CHANCHO, ROL_PAJARO, ROL_FONDO, ROL_LETRAS} rol_t;

struct info_rol {
    const char *nombre;
    rol_t rol;
    float densidad;
};

static const struct info_rol TABLA_ROLES[] = {
    {"PAJARO", ROL_PAJARO, 20},
    {"PIG", ROL_CHANCHO, 10},
    {"PIG2", ROL_CHANCHO, 10},
};

typedef struct {
    cuerpo_rigido_t *cr;     // fisica asociada al objeto
    enum materiales_t material;   // MADERA, VIDRIO, PERSONAJE...
    rol_t rol; 
    int version;             // arranca en 0
    float impacto_max;       // max |vN| recibido en el paso actual
    float vida;              // solo lo usa el PAJARO (10 s)
} objeto_t;

objeto_t *objeto_crear(geometria_t *geometrias, bloque_t *bloque, size_t n_geom);
void objeto_destruir(objeto_t *o);
bool objeto_es_fijo(const objeto_t *o);
void objeto_registrar_impacto(objeto_t *o, float vn);   // impacto_max = max(impacto_max, vn)
bool objeto_actualizar(objeto_t *o, float dt, int *puntos); // devuelve si el objeto está destruido, y los puntos sumados a través de *puntos.

