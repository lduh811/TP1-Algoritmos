/*Esta librería es una especie de condensación bloque_t-cuerpo_rigido_t.
la principal utilidad esta en la parte de los choques y versiones*/
#ifndef OBJETO_H
#define OBJETO_H
#include "EJ3.h"

//cada objeto tiene ciertas propiedades según su rol, que define su tipo de geometria o material.
typedef enum { ROL_BLOQUE, ROL_CHANCHO, ROL_PAJARO } rol_t; 

//Asocia a un nombre de geometría un rol y una densidad específica
struct info_rol {
    const char *nombre;
    rol_t rol;
    float densidad;
};

static const struct info_rol tabla_roles[] = {
    {"PAJARO", ROL_PAJARO, 20},
    {"PIG", ROL_CHANCHO, 10},
    {"PIG2", ROL_CHANCHO, 10},
};

/*Representa un objeto con física, material, rol y el estado que tiene por golpes o tiempo de vida.
La física se representa con un cuerpo rígido asociado al objeto, además de el parámetro impacto_max que indica el golpe máximo que reciben en un paso de simulación.
Este parámetro afecta a los objetos con ROL_BLOQUE o ROL_CHANCHO
    Invariante de representación:
    - Un objeto que tenga material PERSONAJE no puede tener otro rol que ROL_CHANCHO o ROL_PAJARO.
    - Un objeto con ROL_BLOQUE no puede tener version > 4. Un objeto de material PERSONAJE no utiliza este campo 
    - Los pajaros no pueden tener vida <= 0. Un objeto con ROL_BLOQUE o ROL_CHANCHO no utiliza el campo "vida".
*/
typedef struct {
    char nombre[15];
    cuerpo_rigido_t *cr; // cr asociado al objeto
    enum materiales_t material; // MADERA, VIDRIO, PERSONAJE...
    rol_t rol; // ROL_BLOQUE, ROL_CHANCHO...
    int version; // arranca en 0, sirve para ROL_BLOQUE, ROL_CHANCHO
    float impacto_max; // max |vN| recibido en el paso actual
    float vida; // Son los 10 s de vida que tiene el objeto si es ROL_PAJARO
} objeto_t;

//crea un objeto a partir de un bloque y una lista de geometrias determinada, asociando por el nombre un rol determinado. Los pájaros se inicializan con vida = 10, y los bloques con version = 0.
objeto_t *objeto_crear(geometria_t *geometrias, bloque_t *bloque, size_t n_geom); 

//Similar a objeto_crear pero devuelve específicamente un objeto con los atributos de un pájaro (vida = 10, además de su geometría particular).
objeto_t *pajaro_crear(geometria_t *geometrias, size_t n_geom);

//ubica el objeto en el cm indicado
void objeto_posicionar(objeto_t *o, vector_t cm);

//CAMBIA la velocidad del objeto a v
void objeto_arrojar(objeto_t *o, vector_t v); 

//libera toda la memoria para el objeto o
void objeto_destruir(objeto_t *o);

//indica si un objeto es fijo
bool objeto_es_fijo(objeto_t *o); 

//actualiza la física del objeto en un dt, con una aceleración g.
void objeto_actualizar(objeto_t *o, vector_t g, float dt); 

//Registra el impacto para un objeto que CHOCÓ y guarda en este impacto_max = max(impacto_max, vn)
void objeto_registrar_impacto(objeto_t *o, float vn);   

/*
Aplica las reglas del juego a un objeto luego de un paso de simulación.
    Parámetros:
    - o:      objeto a evaluar (no NULL).
    - dt:     duración del paso de simulación, en segundos.
    - puntos: acumulador de puntaje (no NULL); se le suman los puntos ganados.
Devuelve true si el objeto sigue en la simulación, false si debe quitarse.
Si el objeto es ROL_BLOQUE y no es fijo actualiza en 1 su versión por cada 10 unidades de impacto_max, y suma 10 puntos a *puntos. Si version >= 4 devuelve false. 
Si el objeto es ROL_CHANCHO e impacto_max > 5 suma 5000 puntos a *puntos y devuelve false.
Si el objeto es ROL_PAJARO le resta un dt a la vida. Si vida <= 0 devuelve false.
En todos los casos se resetea impacto_max a 0.*/
bool objeto_evaluar(objeto_t *o, float dt, int *puntos); 

//si los objetos no están efectivamente chocando no hace nada. En el caso contrario, actualiza sus físicas y registra el impacto del choque en los dos objetos.
bool objetos_chocar(objeto_t *o1, objeto_t *o2, float e, vector_t *contacto);  

//Devuelve el polígono asociado al objeto o.
const poligono_t *objeto_get_poligono(const objeto_t *o); 

//devuelve la geometría asociada al objeto o.
const geometria_t *objeto_get_geometria(const objeto_t *o, geometria_t *geometrias, size_t n_geom); 

//Devuelve la versión del objeto actual o.
//PRECONDICIÓN: o tiene ROL_BLOQUE
int objeto_get_version(const objeto_t *o); 

//Devuelve el material del objeto o.
enum materiales_t objeto_get_material(const objeto_t *o); 

//Devuelve el rol del objeto o.
rol_t objeto_get_rol(const objeto_t *o);
#endif
