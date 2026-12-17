/*En esta biblioteca vamos a guardar todo lo referido a la FÍSICA!*/

#ifndef CUERPO_RIGIDO_H
#define CUERPO_RIGIDO_H
#include "poligonos.h"

/*Representa físicamente a un cuerpo rígido a partir de un polígono.
    Invariante de representación:
    - A(geometría) > 0
    - m_inv y i_inv >= 0
    - Si m_inv y i_inv = 0 el cuerpo está fijo.
*/
typedef struct {
    poligono_t *geometria;
    vector_t v;
    float w;
    float m_inv; 
    float i_inv;
} cuerpo_rigido_t;

//reserva memoria cr con todo en cero, devuelve NULL si falla
cuerpo_rigido_t *crear_cr_vacio(); 

//libera la geometria y el cuerpo de cr
void destruir_cr(cuerpo_rigido_t *cr); 

//"carga" el cuerpo. calcula m_inv y i_inv a partir de la geometria y densidad. Si fijo == true, m_inv y i_inv son 0. Se guarda UNA COPIA del poligono, el original queda al márgen y debe ser liberado manualmente.
bool inicializar_cr(cuerpo_rigido_t *cr, poligono_t *geom, float densidad, bool fijo); 

//Devuelve el poligono asociado cuerpo rígido cr
poligono_t *cr_get_geom(cuerpo_rigido_t *cr);

//define el centro de masa del cr
void cr_set_cm(cuerpo_rigido_t *cr, vector_t cm); 

//define la velocidad lineal del cr
void cr_set_v(cuerpo_rigido_t *cr, vector_t v);  

//define la velocidad angular del cr
void cr_set_w(cuerpo_rigido_t *cr, float w); 

//Aplica la aceleracion g y mueve el cuerpo un paso dt. No hace nada si es fijo
void actualizar_cr(cuerpo_rigido_t *cr, vector_t g, float dt);

//hace que dos objetos que intersecan dejen de penetrarse
void relajar_crs(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t n, float d); 

//calcula el punto de contacto de dos cuerpos rigidos que no penetran entre sí
vector_t punto_de_contacto(cuerpo_rigido_t *a, cuerpo_rigido_t *b); 

//calcula el cambio en las velocidades de dos cuerpos rigidos que producen un choque físico entre si, siendo p el punto de contacto, n la normal que apunta de A a B, y e el coeficiente de restitucion. devuelve el factor de choque v_n por el nombre
float crs_choque(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t p, vector_t n, float e); 

#endif
