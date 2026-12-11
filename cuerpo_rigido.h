/*En esta biblioteca vamos a guardar todo lo referido a la FÍSICA!*/

#ifndef CUERPO_RIGIDO_H
#include "poligonos.h"
typedef struct {
    poligono_t geometria;
    vector_t v;
    float w;
    const float m_inv; // 1/m (masa infinita , cuerpo fijo)
    const float i_inv; // 1/I (0=> inercia infinita, no rota por fuerzas)
} cuerpo_rigido_t;

cuerpo_rigido_t *crear_cr_vacio(); //reserva memoria cr con todo en cero
void destruir_cr(cuerpo_rigido_t *cr); //libera la geometria y el cuerpo
bool inicializar_cr(cuerpo_rigido_t *cr, poligono_t geom, float densidad); //"carga" el cuerpo. calcula m_inv y i_inv a partir de la geometria y densidad. Si la densidad es 0 el objeto es fijo
void actualizar_cr(cuerpo_rigido_t *cr, float dt);

void relajar_crs(cuerpo_rigido_t *cr1, cuerpo_rigido_t *cr2, vector_t n, float d); //hace que dos objetos que intersecan dejen de penetrarse
vector_t punto_de_contacto(cuerpo_rigido_t *cr1, cuerpo_rigido_t *cr2); //calcula el punto de contacto de dos cuerpos rigidos que no penetran entre sí
float crs_choque(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t p, vector_t n, float e); //cambia las velocidades de dos cuerpos rigidos que chocan entre si, siendo p el punto de contacto, n la normal que apunta de A a B, y e el coeficiente de restitucion. devuelve la normal v_n

#endif
