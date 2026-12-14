/*En esta biblioteca vamos a guardar todo lo referido a la FÍSICA!*/

#ifndef CUERPO_RIGIDO_H
#include "poligonos.h"
typedef struct {
    poligono_t *geometria;
    vector_t v;
    float w;
    float m_inv; // 1/m (masa infinita , cuerpo fijo)
    float i_inv; // 1/I (0=> inercia infinita, no rota por fuerzas)
} cuerpo_rigido_t;

//reserva memoria cr con todo en cero, devuelve NULL si falla
cuerpo_rigido_t *crear_cr_vacio(); 

//libera la geometria y el cuerpo, acepta
void destruir_cr(cuerpo_rigido_t *cr); 

//"carga" el cuerpo. calcula m_inv y i_inv a partir de la geometria y densidad. Si fijo == true, m_inv y i_inv son 0.
bool inicializar_cr(cuerpo_rigido_t *cr, poligono_t *geom, float densidad, bool fijo); 


void cr_set_cm(cuerpo_rigido_t *cr, vector_t cm); //define el centro de masa del cr

void cr_set_v(cuerpo_rigido_t *cr, vector_t v);  //define la velocidad lineal del cr

void cr_set_w(cuerpo_rigido_t *cr, float w); //define la velocidad angular del cr

//Aplica la aceleracion g y mueve el cuerpo un paso dt.No hace nasa si es fijo
void actualizar_cr(cuerpo_rigido_t *cr, vector_t g, float dt);


//hace que dos objetos que intersecan dejen de penetrarse
void relajar_crs(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t n, float d); 

//calcula el punto de contacto de dos cuerpos rigidos que no penetran entre sí
vector_t punto_de_contacto(cuerpo_rigido_t *a, cuerpo_rigido_t *b); 

//cambia las velocidades de dos cuerpos rigidos que chocan entre si, siendo p el punto de contacto, n la normal que apunta de A a B, y e el coeficiente de restitucion. devuelve la normal v_n
float crs_choque(cuerpo_rigido_t *a, cuerpo_rigido_t *b, vector_t p, vector_t n, float e); 

#endif
