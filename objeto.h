/*Esta librería es una especie de condensación bloque_t-cuerpo_rigido_t.
la principal utilidad esta en la parte de los choques y versiones*/

#include "EJ3.h"

typedef enum { ROL_BLOQUE, ROL_CHANCHO, ROL_PAJARO } rol_t; //cada objeto tiene ciertas propiedades según su rol, que define su tipo de geometria o material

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
    cuerpo_rigido_t *cr; // cr asociado al objeto
    enum materiales_t material; // MADERA, VIDRIO, PERSONAJE...
    rol_t rol; // ROL_BLOQUE, ROL_CHANCHO...
    int version; // arranca en 0, sirve para ROL_BLOQUE, ROL_CHANCHO
    float impacto_max; // max |vN| recibido en el paso actual
    float vida; // Son los 10 s de vida que tiene el objeto si es ROL_PAJARO
} objeto_t;

objeto_t *objeto_crear(geometria_t *geometrias, bloque_t *bloque, size_t n_geom); //crea un objeto a partir de un bloque y una lista de geometrias determinada
objeto_t *pajaro_crear(geometria_t *geometrias, nivel_t *nivel, size_t n_geom); //crea un objeto PAJARO, con su rol y vida
void objeto_posicionar(objeto_t *o, vector_t cm); //ubica el objeto en el cm indicado
void objeto_arrojar(objeto_t *o, vector_t v); //CAMBIA la velocidad del objeto a v
void objeto_destruir(objeto_t *o); //libera toda la memoria para el objeto o
bool objeto_es_fijo(const objeto_t *o); //indica si un objeto es fijo
void objeto_actualizar(objeto_t *o, vector_t g, float dt); //actualiza la física del objeto.
void objeto_registrar_impacto(objeto_t *o, float vn);   // impacto_max = max(impacto_max, vn)
bool objeto_evaluar(objeto_t *o, float dt, int *puntos); // si el objeto no se destruyó devuelve true, y los puntos sumados a través de *puntos.
void objetos_chocar(objeto_t *o1, objeto_t *o2, float e); //si los objetos no están efectivamente chocando no hace nada
