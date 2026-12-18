#include "simulacion.h"
#include "render.h"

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
    fprintf(stderr, "%s\n", SDL_GetError());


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
        fclose(f);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }


    //Se crea el primer nivel
    mundo_t *m = mundo_crear(nivel, geometrias, n_geom);
    if(m == NULL) {
        fprintf(stderr, "Error al crear el mundo.\n");  
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        destruir_nivel(nivel);    
        fclose(f);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    vector_t centro = {30, 12};
    float e = 10;
    camara_t c = {centro, e};
    render_t *r = render_crear(renderer, assets, n_assets, geometrias, n_geom, RUTA_ASSETS);
    if(r == NULL) {
        fprintf(stderr, "Error al crear el render.\n"); 
        render_destruir(r); 
        mundo_destruir(m);
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        destruir_nivel(nivel);
        fclose(f);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    vector_t g = {0, -9.81};
    vector_t pos_gomera = {1.5, 9};
    gomera_t *gomera = gomera_crear(pos_gomera, 2, 2, 7.5);
    if(gomera == NULL) {
        fprintf(stderr, "Error al crear la gomera.\n");  
        render_destruir(r); 
        mundo_destruir(m);
        destruir_geometrias(geometrias, n_geom);
        destruir_assets(assets, n_assets);
        destruir_nivel(nivel);
        fclose(f);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    bool termino_el_juego = false, termino_el_nivel = false;
    int u_anterior = 0;
    bool m_arrastre = false, disparando = false;


    unsigned int ticks = SDL_GetTicks();

    while(!termino_el_juego) {

        //si termina el nivel:
        if (termino_el_nivel) {
            mundo_destruir(m); m = NULL;
            destruir_nivel(nivel); nivel = NULL;

            termino_el_nivel = false;
            nivel = leer_nivel(f);
            if (nivel == NULL) {
                termino_el_juego = true;
            }

            m = mundo_crear(nivel, geometrias, n_geom);
            if (m == NULL) {
                fprintf(stderr, "Error al crear el mundo.\n"); 
                render_destruir(r); 
                destruir_geometrias(geometrias, n_geom);
                destruir_assets(assets, n_assets);
                destruir_nivel(nivel); 
                fclose(f);
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();
                return 1;
            }
        }

        //idea para la interacción con el usuario, hay que ajustar la firma de funciones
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
                // Este evento se dispara cuando el usuario mueve el mouse en la pantalla

                // En cualquier evento de mouse podemos obtener la coordenada del mouse con:
                int u = event.motion.x;
                int v = event.motion.y;
                vector_t mouse = pantalla_a_mundo(&c, u, v); //acá hay que convertir coordenadas de pantalla a coordeandas de mundo
                if (disparando) {
                    gomera_tensar(gomera, mouse);
                }
                if(m_arrastre) {
                    camara_arrastrar(&c, u - u_anterior);
                    u_anterior = u;
                }
            }

            else if(event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                // Este evento se dispara cuando el usuario presiona el botón del mouse
                int u = event.motion.x;
                int v = event.motion.y;
                vector_t mouse = pantalla_a_mundo(&c, u, v); //acá hay que convertir coordenadas de pantalla a coordeandas de mundo
                if(gomera_tomar(gomera, mouse)) {
                    disparando = true; 
                    gomera_tensar(gomera, mouse);
                }
                else{
                    m_arrastre = true;
                    u_anterior = u;
                }
            }

            else if(event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) {
                // Este evento se dispara cuando el usuario suelta el botón del mouse.
                int u = event.motion.x;
                int v = event.motion.y;
                vector_t mouse = pantalla_a_mundo(&c, u, v);
                if(m_arrastre) 
                    m_arrastre = false;
                else if (disparando) {
                    vector_t pajaro_vel, pajaro_cm;
                    disparando = false;
                    if(gomera_soltar(gomera, mouse, &pajaro_cm, &pajaro_vel)) {
                        if(!mundo_disparar_pajaro(m, geometrias, n_geom, pajaro_cm, pajaro_vel)) {
                            render_destruir(r); 
                            gomera_destruir(gomera);
                            mundo_destruir(m);
                            destruir_geometrias(geometrias, n_geom);
                            destruir_assets(assets, n_assets);
                            destruir_nivel(nivel);
                            fclose(f);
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
            actualizar_mundo(m, g, (float) 1 / (JUEGO_FPS*200), 0.5);
        }
        if(mundo_get_n_personajes(m) == 0)
            termino_el_nivel = true;;

        //renderizado
        render_dibujar(r, &c, m, gomera);

        SDL_RenderPresent(renderer);
        ticks = SDL_GetTicks() - ticks;
        if(ticks < 1000 / JUEGO_FPS)
            SDL_Delay(1000 / JUEGO_FPS - ticks);
        //else
        //    printf("Perdiendo cuadros\n");
        ticks = SDL_GetTicks();
    }    

    //Fin del juego
    if(m != NULL) mundo_destruir(m);
    if(nivel != NULL) destruir_nivel(nivel);
    render_destruir(r); 
    gomera_destruir(gomera);
    destruir_geometrias(geometrias, n_geom);
    destruir_assets(assets, n_assets);
    fclose(f);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
