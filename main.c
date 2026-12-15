#include <stdbool.h>
#include <stdio.h>
#include <math.h>
#include "simulacion.h"
#include "render.h"

#define JUEGO_FPS 24

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    SDL_CreateWindowAndRenderer(VENTANA_ANCHO, VENTANA_ALTO, 0, &window, &renderer);
    SDL_SetWindowTitle(window, "Angry Birds");

    FILE *f = fopen("./archivos_20262_tp1/assets.bin", "rb");    
    if(f == NULL) {
        fprintf(stderr, "Error: archivo corrupto o incompleto.\n");
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    size_t n_geom = 0;
    geometria_t *geometrias = leer_geometrias(f,&n_geom);
    if(geometrias == NULL) {
        fprintf(stderr, "No se pudieron leer las geometrías.\n");

        destruir_geometrias(geometrias, n_geom);
        
        fclose(f);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    size_t n_assets = 0;
    asset_t *assets = leer_assets(f,&n_assets);
    if(assets == NULL) {
        fprintf(stderr, "No se pudieron leer los assets.\n");

        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        
        fclose(f);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    nivel_t *nivel = leer_nivel(f);
    if(nivel == NULL) {
        fprintf(stderr, "No se pudo leer el nivel.\n");
        
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        destruir_nivel(nivel);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    int x = 30;
    int y = 12;
    vector_t g = {0, -9.81};
    vector_t pos_gomera = {1.5, 9}
    float e = 10;

    unsigned int ticks = SDL_GetTicks();

    bool termino_el_juego = false, termino_el_nivel = false;

    //Se crea el primer nivel
    mundo_t *m = mundo_crear(nivel, geometrias); 
    if(mundo_crear == NULL) {
        fprintf(stderr, "Error al crear el mundo.\n")        
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        destruir_nivel(nivel);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    gomera_t gomera = gomear_crear(pos_gomera, 2, 2, 7,5);
    if(gomera == NULL) {
        fprintf(stderr, "Error al crear la gomera.\n")        
        mundo_destruir(m);
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        destruir_nivel(nivel);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    while(!termino_el_juego) {

        //si termina el nivel:
        if(termino_el_nivel) {
            mundo_destruir(m);
            destruir_nivel(nivel);
            
            nivel = leer_nivel(f);
            if(nivel == NULL){
                termino_el_juego = true;
                continue;    
            }

            m = mundo_crear(nivel, geometrias); 
            if(mundo_crear == NULL) termino_el_juego = true;
        }

        //idea para la interacción con el usuario, hay que ajustar la firma de funciones
        if(SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                break;

            // BEGIN código del alumno
            if(event.type == SDL_MOUSEMOTION) {
                // Este evento se dispara cuando el usuario mueve el mouse en la pantalla

                // En cualquier evento de mouse podemos obtener la coordenada del mouse con:
                int u = event.motion.x;
                int v = event.motion.y;
                if(m_arrastre) {
                    arrastrar_pantalla(u, v);
                }
            }

            else if(event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                // Este evento se dispara cuando el usuario presiona el botón del mouse
                int u = event.motion.x;
                int v = event.motion.y;
                vector_t mouse = transformar_coordenadas(u, v); //acá hay que convertir coordenadas de pantalla a coordeandas de mundo
                if(gomera_tomar(gomera, mouse)) {
                    gomera_tensar(gomera, mouse);
                }
                else
                    m_arrastre = true;
            }

            else if(event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) {
                // Este evento se dispara cuando el usuario suelta el botón del mouse.
                int u = event.motion.x;
                int v = event.motion.y;
                vector_t mouse = transformar_coordenadas(u, v);
                if(m_arrastre) 
                    m_arrastre = false;
                else {
                    vector_t pajaro_vel, pajaro_cm;
                    if(gomera_soltar(gomera, mouse, &cm, &vel)) {
                        if(!mundo_disparar_pajaro(m, bloques, n_bloques, geometrias, n_geometrias, pajaro_cm, pajaro_vel)) {
                            fprintf(stderr, "Error al disparar el pajaro.\n")        
                            mundo_destruir(m);
                            destruir_geometrias(geometrias, n_geom);
                            destruir_assets(assets, n_assets);
                            destruir_nivel(nivel);
                            SDL_DestroyRenderer(renderer);
                            SDL_DestroyWindow(window);
                            SDL_Quit();
                            return 1;
                        } 
                    }
                }
            }
        }
        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0x00);

        //simulacion
        for(size_t i = 0; i < 200; i++) {
            actualizar_mundo(m, g, (float) 1 / (24*200), 5);
        }
        if(mundo_get_n_personajes(m) == 0)
            termino_el_nivel = true;

        //renderizado

        SDL_RenderPresent(renderer);
        ticks = SDL_GetTicks() - ticks;
        if(ticks < 1000 / JUEGO_FPS)
            SDL_Delay(1000 / JUEGO_FPS - ticks);
        else
            printf("Perdiendo cuadros\n");
        ticks = SDL_GetTicks();
    }    

    //Fin del juego
    gomera_destruir(g);
    destruir_geometrias(geometrias, n_geom);
    destruir_assets(assets, n_assets);
    fclose(f);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
    return 0;
}
