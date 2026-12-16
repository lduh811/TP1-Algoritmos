/*Biblioteca con funciones hechas en EJ1 y EJ2*/

#ifndef POLIGONOS_H
#define POLIGONOS_H

#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#define PI 3.14159265358979323846

typedef struct {
    float x, y;
} vector_t;
                                                        
typedef struct {
    vector_t *coordenadas; // Arreglo dinámico de n coordenadas, con centro de masa en el origen
    size_t n; // Cantidad de coordenadas.
    vector_t cm; // Translación
    double a; // Rotación
    vector_t *cs; // Arreglo dinámico con las n coordenadas rotadas a y transladadas cm
    float radio; // Radio del polígono
} poligono_t;

//Devuelve el producto escalar entre los vectores a y b
float vector_producto_escalar(vector_t a, vector_t b);

//Devuelve el producto vectorial entre los vectores a y b
float vector_producto_vectorial(vector_t a, vector_t b);

//recibe dos vectores v1 y v2 y dos factores a y b, y devuelve la combinacion lineal a*v1 + b*v2
vector_t combinacion_lineal(vector_t v1, vector_t v2, float a, float b); 

//caso particular de combinación lineal, recibe dos vectores a y b y devuelve b-a
vector_t vector_restar(vector_t a, vector_t b);

//recibe un vector y devuelve su vector_perpendicular
vector_t vector_perpendicular(vector_t a);

//recibe un vector  y devuelve su norma
float vector_norma(vector_t a);

//recibe un arreglo v[] de n vectores, y los rota en el ángulo a 
void vector_rotar(vector_t v[], size_t n, double a);

//recibe un arreglo v[] de n vectores, y los traslada al punto t 
void vector_trasladar(vector_t v[], size_t n, vector_t t);

//recibe un poligono y calcula su área
float area_poligono(poligono_t *p);

//recibe un arreglo de vectores y calcula su centro de masa
vector_t vector_centro_de_masa(const vector_t v[], size_t n);

//recibe un arreglo de vectores y calcula su radio
float vector_radio(const vector_t coordenadas[], size_t n);

//recibe un poligono y libera toda la memoria asociada a él
void poligono_destruir(poligono_t *poligono);

//recibe un arreglo de vector_t coordenadas[] de tamaño n, y devuelve por el nombre un poligono en memoria dinámica
poligono_t *poligono_crear(const vector_t coordenadas[], size_t n);

//recibe un poligono en memoria diámcia y lo clona 
poligono_t *poligono_clonar(const poligono_t *poligono);

//recibe un polígono y devuelve su cantidad de coordenadas
size_t poligono_get_largo(const poligono_t *poligono);

//recibe un polígono, un índice i y devuelve la coordenada i (transformada) de ese polígono
vector_t poligono_get_coordenada(const poligono_t *poligono, size_t i);

//Devuelve el centro de masa de un polígono
vector_t poligono_get_cm(const poligono_t *poligono);

//Devuelve el ángulo de un polígono
double poligono_get_a(const poligono_t *poligono);

//Recibe un polígono y un vector_t cm, y cambia el centro de masa del polígono a cm
void poligono_set_cm(poligono_t *poligono, vector_t cm);

//Recibe un polígono y un ángulo a en radianes, y cambia rota el polígono a radianes
void poligono_set_a(poligono_t *poligono, double a);

//Recibe un polígono, un vector_t cm y un ángulo a y realiza la transformación completa
void poligono_transformar(poligono_t *poligono, vector_t cm, double a);

//recibe un vector_t y lo normaliza
void normalizar(vector_t *v);

//Recibe dos poligonos, a y b, y devuelve true si hay intersección. Además, devuelve por la interfaz la normal que sale del lado penetrado, y la distancia de penetración
bool poligono_hay_interseccion(const poligono_t *a, const poligono_t *b, vector_t *n, float *d);

#endif
