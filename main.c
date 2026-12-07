#include <stdbool.h>
#include <stdio.h>
#include <math.h>
#include "EJ3.h"


#define JUEGO_FPS 24

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    SDL_CreateWindowAndRenderer(VENTANA_ANCHO, VENTANA_ALTO, 0, &window, &renderer);
    SDL_SetWindowTitle(window, "Angry Birds");

    // BEGIN código del alumno
    unsigned char color[3] = {0xff, 0, 0};

    int x = 0;
    int y = 0;
    vector_t g = {0, -9.81};
    //vector_t cm = {x,y};
    float e = 5;

    FILE *f = fopen("./archivos_20262_tp1/assets.bin", "rb");    
    if(f == NULL) {
        fprintf(stderr, "Error: archivo corrupto o incompleto.\n");
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
    }

    int x = 0;
    int y = 0;
    float e = 5;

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
    // END código del alumno

    cuerpo_rigido_t *crs = malloc(sizeof(cuerpo_rigido_t) * nivel->n_bloques);
    for(size_t k = 0; k < nivel->n_bloques; k++) {
        bloque_t bloque = nivel_bloques[k];
        
        &crs[k] = cargar_cr(geometrias, bloque, n_geom);
    }
    unsigned int ticks = SDL_GetTicks();
    bool termino = false;
    while(!termino) {
        if(SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                break;

            // BEGIN código del alumno
            if(event.type == SDL_MOUSEMOTION) {
                // Este evento se dispara cuando el usuario mueve el mouse en la pantalla

                // En cualquier evento de mouse podemos obtener la coordenada del mouse con:
                int u = event.motion.x;
                int v = event.motion.y;
            }
            else if(event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                // Este evento se dispara cuando el usuario presiona el botón del mouse
            }
            else if(event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) {
                // Este evento se dispara cuando el usuario suelta el botón del mouse.
            }
        }
        // END código del alumno
        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0x00);

        // BEGIN código del alumno
        for(size_t k = 0; k < nivel->n_bloques; k++) { //dibujado
            dibujar_cr(renderer, &crs[k], x, y, e, bloque.material);
        }

        for(i = 0; i < 200; i++) { //simulacion (claramente hay que revisar)
            for(size_t j = 0; j < nivel->n_bloques; j++) {
                actualizar_cr(crs + j, i);
                for(size_t k = j; k < nivel->n_bloques; k++) {
                    vector_t n; float d;
                    if(crs[j].m_inv == 0 && crs[j].i_inv == 0 && crs[k].m_inv == 0 && crs[k].i_inv == 0)
                        continue;
                    if(!poligono_hay_interseccion(&crs[j].geometria, &crs[k].geometria, &n, &d))
                        continue;

                    relajar_crs(&crs[j], &crs[k], n, d);
                    vector_t p = punto_de_contacto(&crs[j], &crs[k]);
                    crs_choque(&crs[j], &crs[k], p, n, 0.5);
                }
            }
        }
        // END código del alumno

            SDL_RenderPresent(renderer);
            ticks = SDL_GetTicks() - ticks;
            if(ticks < 1000 / JUEGO_FPS)
                SDL_Delay(1000 / JUEGO_FPS - ticks);
            else
                printf("Perdiendo cuadros\n");
            ticks = SDL_GetTicks();
    }    

    // BEGIN código del alumno
    destruir_geometrias(geometrias, n_geom);
    destruir_assets(assets, n_assets);
    destruir_nivel(nivel);
    fclose(f);
    // END código del alumno

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();
    return 0;
}
