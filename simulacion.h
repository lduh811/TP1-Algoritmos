#ifndef SIMULACION_H
#define SIMULACION_H
#include "objeto.h"
#define MAX_CONTACTOS 256

/*Representa un conjunto de de objetos que coexisten físicamente como un arreglo en memoria dinámica. 
Además registra los puntos que junta el jugador en ese mundo según las interacciones de choques entre los objetos del mundo.
    Invariante de representación:
    - n coincide con la cantidad de objetos en objs[], y n == 0 si objs == NULL.
    - el puntaje siempre es >= 0
*/
struct mundo {
    objeto_t **objs; //arreglo dinámico de n objetos
    size_t n;
    int puntaje; //puntos acumulados en el mundo
    vector_t contactos[MAX_CONTACTOS];
    size_t n_contactos;
};
typedef struct mundo mundo_t;

//A partir de un nivel y una lista con geometrias crea un mundo con puntaje = 0.
mundo_t *mundo_crear(nivel_t *nivel, geometria_t *geometrias, size_t n_geom); 

//Libera la memoria del mundo y todos sus objetos
void mundo_destruir(mundo_t *m); 

//saca el objeto en la posicion i del arreglo de objetos de m.
void mundo_quitar(mundo_t *m, size_t i); 

//Agrega el objeto o al final del arreglo de objetos de m.
bool mundo_agregar(mundo_t *m, objeto_t *o);

//Recibe un mundo m, una aceleración g, un tiempo dt en segundos y actualiza en un paso de dt a los objetos del mundo. Suma puntos si corresponde.
void actualizar_mundo(mundo_t *m, vector_t g, float dt, float e); 

size_t mundo_get_n_contactos(mundo_t *m);

vector_t mundo_contacto(mundo_t *m, size_t i);

//Recibe un mundo m y devuelve la cantidad de objetos con ROL_PERSONAJE en ese mundo.
size_t mundo_get_n_personajes(mundo_t *m);

//Recibe un objeto, un centro de masa y una velocidad y cambia sus parámetros físicos. Luego lo agrega al mundo m.
void mundo_disparar(mundo_t *m, objeto_t *o, vector_t cm, vector_t v) ; 

/*Recibe una lista de bloques de tamaño n_bloques, una de geometrias de tamaño n_geometrias y busca una con nombre PAJARO y crea un objeto con esas características. 
Además recibe una velocidad v y un centro de masa m y agrega el pájaro al mundo y lo dispara. Devuelve false si no encuentra un PAJARO.*/
bool mundo_disparar_pajaro(mundo_t *m, geometria_t *geometrias, size_t n_geom, vector_t cm, vector_t v); 

/*Representa la gomera para disparar al pájaro en el mundo, con su posición y elástico. 
    Invariante de representación:
    -Si tomada = false, pos = elástico.
    -Si tomada = true, distancia(pos, elástico) <= largo_max.
*/
struct gomera {
    vector_t pos; 
    vector_t elastico; 
    float radio_min; 
    float largo_min; 
    float largo_max; 
    bool tomada; 
};
typedef struct gomera gomera_t;

//Recibe una posición, un radio minimo para tomar la gomera, distancias minima y maxima para disparar, y devuelve una gomera dinámica por el nombre, con elástico = posición.
gomera_t *gomera_crear(vector_t pos, float click_min, float largo_min, float largo_max);

//Libera la memoria asociada a la gomera g
void gomera_destruir(gomera_t *g);

//Recibe una gomera y un vector de posicion del mouse. si el mouse está adentro de radio_min de la gomera actualiza elastico a la posición del mouse, tomada = true, y devuelve true.
bool gomera_tomar(gomera_t *g, vector_t mouse);

//Recibe una gomera, la posición del mouse y, si está tomada, limita la longitud del elástico de la gomera a l_max. 
void gomera_tensar(gomera_t *g, vector_t mouse); 

//Recibe una gomera tomada y la posición del mouse que la tomo, y devuelve false si < largo_min. En el caso contrario devuelve la posición del elástico y la velocidad calculada por interfaz, y actualiza tomada = false.
bool gomera_soltar(gomera_t *g, vector_t mouse, vector_t *cm, vector_t *vel); 

//devuelve la cantidad de objetos en el mundo m.
size_t mundo_get_n(const mundo_t *m); 

//Devuelve el nombre del objeto o, siendo i < m.n
const objeto_t *mundo_get_objeto(const mundo_t *m, size_t i);

//Devuelve el puntaje del mundo m.
long mundo_get_puntaje(const mundo_t *m);

//devuelve la cantidad de contactos entre objetos del mundo.
size_t mundo_get_n_contactos(mundo_t *m);

//devuelve la posición del contacto i entre objetos del mundo, siendo i < m.n_contactos.
vector_t mundo_contacto(mundo_t *m, size_t i);

//Devuelve la posición de la gomera.
vector_t gomera_get_pos(const gomera_t *g); 

//Devuelve la posición del extremo del elástico de la gomera.
vector_t gomera_get_elastico(const gomera_t *g);  

//Devuelve si la gomera está tomada o no.
bool gomera_esta_tomada(const gomera_t *g); 

#endif
