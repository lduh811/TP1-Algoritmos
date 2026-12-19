#include "render.h"
#include "juego.h"
#define JUEGO_FPS 24
#define RUTA_ASSETS "./archivos_20262_tp1/"
#define RUTA_BIN "./archivos_20262_tp1/assets.bin"

int main(int argc, char *argv[]) {
    FILE *f = fopen(RUTA_BIN, "rb");
    if (f == NULL) {
        perror(RUTA_BIN);
        return 1;
    }    

    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Event event;

    SDL_CreateWindowAndRenderer(VENTANA_ANCHO, VENTANA_ALTO, 0, &window, &renderer);
    SDL_SetWindowTitle(window, "Angry Birds");

    juego_t *juego = juego_crear();
    if(!juego_cargar(juego, f)) {
        fclose(f);
        return 1;
    }

    vector_t centro = {30, 12};
    float e = 10;
    camara_t c = {centro, e};
    render_t *r = render_crear(renderer, juego_get_assets(juego), juego_get_n_assets(juego), juego_get_geometrias(juego), juego_get_n_geom(juego), RUTA_ASSETS);
    if(r == NULL) {
        fprintf(stderr, "Error al crear el render.\n"); 
        render_destruir(r);
        juego_destruir(juego);
        fclose(f);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    vector_t g = {0, -9.81};

    bool termino_el_juego = false, termino_el_nivel = false;
    int u_anterior = 0;
    bool m_arrastre = false, disparando = false;
    unsigned int ticks = SDL_GetTicks();

    while(!termino_el_juego) {
        //si termina el nivel:
        if (termino_el_nivel) {
            termino_el_nivel = false;
            if(!juego_avanzar_nivel(juego, f))
                break;
        }
        
        while(SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                termino_el_juego = true;
                break;
            }
            else if (event.type == SDL_KEYDOWN)
                // Se apretó una tecla
                if(event.key.keysym.sym == SDLK_g)
                    render_alternar_modo(r);

            if(event.type == SDL_MOUSEMOTION) {
                int u = event.motion.x;
                int v = event.motion.y;
                vector_t mouse = pantalla_a_mundo(&c, u, v);
                if (disparando) {
                    gomera_tensar(juego_get_gomera(juego), mouse);
                }
                if(m_arrastre) {
                    camara_arrastrar(&c, u - u_anterior);
                    u_anterior = u;
                }
            }

            else if(event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                int u = event.motion.x;
                int v = event.motion.y;
                vector_t mouse = pantalla_a_mundo(&c, u, v);
                if(gomera_tomar(juego_get_gomera(juego), mouse)) {
                    disparando = true; 
                    gomera_tensar(juego_get_gomera(juego), mouse);
                }
                else{
                    m_arrastre = true;
                    u_anterior = u;
                }
            }

            else if(event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) {
                int u = event.motion.x;
                int v = event.motion.y;
                vector_t mouse = pantalla_a_mundo(&c, u, v);
                if(m_arrastre) 
                    m_arrastre = false;
                else if (disparando) {
                    vector_t pajaro_vel, pajaro_cm;
                    disparando = false;
                    if(gomera_soltar(juego_get_gomera(juego), mouse, &pajaro_cm, &pajaro_vel)) {
                        if(!mundo_disparar_pajaro(juego_get_mundo(juego), juego_get_geometrias(juego), juego_get_n_geom(juego), pajaro_cm, pajaro_vel)) {
                            fprintf(stderr, "No se pudo disparar el pájaro.\n");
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
            actualizar_mundo(juego_get_mundo(juego), g, (float) 1 / (JUEGO_FPS*200), 0.5);
        }
        if(mundo_get_n_personajes(juego_get_mundo(juego)) == 0)
            termino_el_nivel = true;;

        //renderizado
        render_dibujar(r, &c, juego_get_mundo(juego), juego_get_gomera(juego));

        SDL_RenderPresent(renderer);
        ticks = SDL_GetTicks() - ticks;
        if(ticks < 1000 / JUEGO_FPS)
            SDL_Delay(1000 / JUEGO_FPS - ticks);
        //else
        //    printf("Perdiendo cuadros\n");
        ticks = SDL_GetTicks();
    }    

    //Fin del juego
    juego_destruir(juego);
    render_destruir(r);
    fclose(f);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
