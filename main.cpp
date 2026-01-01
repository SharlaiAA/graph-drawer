#include <cstdio>
#include <iostream>
#include <SDL2/SDL.h>
#include <cmath>

double phi(double x) {
    return exp(x) * 2 * pow(x, 2);
}


bool is_coords(int x, int y, int width) {
    return (x >= 450 - width && x <= 450 + width) || 
           (y >= 300 - width && y <= 300 + width) || 
           (x % 50 == 0 && y % 50 == 0);               
}

class WindowOpener {
private:
    Uint8 graph_r, graph_g, graph_b;
    Uint8 background_r, background_g, background_b;
    Uint8 coords_r, coords_g, coords_b;
    int width;

    SDL_Window* pwindow;
    SDL_Surface* psurface;
    bool running;
    
public:
    WindowOpener(Uint8 g_r, Uint8 g_g, Uint8 g_b,
                 Uint8 bg_r, Uint8 bg_g, Uint8 bg_b,
                 Uint8 crd_r, Uint8 crd_g, Uint8 crd_b, 
                 int wth) : running(true) {
        
        background_r = bg_r;
        background_g = bg_g;
        background_b = bg_b;

        graph_r = g_r;
        graph_g = g_g;
        graph_b = g_b;

        coords_r = crd_r;
        coords_g = crd_g;
        coords_b = crd_b;

        width = wth;

        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
            return;
        }

        pwindow = SDL_CreateWindow(
            "Graph View", 
            SDL_WINDOWPOS_CENTERED, 
            SDL_WINDOWPOS_CENTERED, 
            900, 600, 
            SDL_WINDOW_SHOWN
        );

        if (!pwindow) {
            std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
            return;
        }

        psurface = SDL_GetWindowSurface(pwindow);
        if (!psurface) {
            std::cerr << "SDL_GetWindowSurface failed: " << SDL_GetError() << std::endl;
        }
    }

    void handle_events() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }
    }

    bool is_running() const {
        return running;
    }

    void update() {
        SDL_UpdateWindowSurface(pwindow);
    }

    ~WindowOpener() {
        SDL_DestroyWindow(pwindow);
        SDL_Quit();
    }   

    friend class GraphDrawer;
};

class GraphDrawer {
private:
    Uint32 color_background;
    Uint32 color_graph;
    Uint32 color_coords;
    WindowOpener* pwindow;
    
public:
    GraphDrawer(WindowOpener* wo) : pwindow(wo) {
        if (!pwindow || !pwindow->psurface) {
            std::cerr << "GraphDrawer: invalid window or surface" << std::endl;
            return;
        }
        
        color_background = SDL_MapRGB(
            pwindow->psurface->format, 
            pwindow->background_r,
            pwindow->background_g,
            pwindow->background_b
        );

        color_graph = SDL_MapRGB(
            pwindow->psurface->format,
            pwindow->graph_r,
            pwindow->graph_g,
            pwindow->graph_b
        );

        color_coords = SDL_MapRGB(
            pwindow->psurface->format,
            pwindow->coords_r,
            pwindow->coords_g,
            pwindow->coords_b
        );
    }

    void fill_background() {
        if (!pwindow || !pwindow->psurface) return;
        
        SDL_FillRect(pwindow->psurface, NULL, color_background);
        pwindow->update();
    }

    void draw_coords() {
        if (!pwindow || !pwindow->psurface) return;
        
        SDL_Rect pixel = {0, 0, 1, 1};
        for (int y = 0; y < 600; y++) {
            for (int x = 0; x < 900; x++) {
                if (is_coords(x, y, pwindow->width)) {
                    pixel.x = x;
                    pixel.y = y;
                    SDL_FillRect(pwindow->psurface, &pixel, color_coords);
                }
            }
        }
        pwindow->update();
    }

    void draw_graph() {
        if (!pwindow || !pwindow->psurface) return;
        
        SDL_Rect pixel = {0, 0, 1, 1};
        
        for (int x_pixel = 0; x_pixel < 900; x_pixel++) {
            double x = (x_pixel - 450.0) / 50.0; 
            double y = phi(x);
            
            int y_pixel = 300 - (int)(y * 50.0);  
            if (y_pixel >= 0 && y_pixel < 600) {
                pixel.x = x_pixel;
                pixel.y = y_pixel;
                SDL_FillRect(pwindow->psurface, &pixel, color_graph);
                
                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        int ny = y_pixel + dy;
                        int nx = x_pixel + dx;
                        if (nx >= 0 && nx < 900 && ny >= 0 && ny < 600) {
                            pixel.x = nx;
                            pixel.y = ny;
                            SDL_FillRect(pwindow->psurface, &pixel, color_graph);
                        }
                    }
                }
            }
        }
        pwindow->update();
    }
};

int main() {
    WindowOpener window(
        255, 0, 0,      // График: красный
        255, 255, 255,  // Фон: белый
        0, 0, 0,        // Координаты: черный
        2);             // Толщина
    
    GraphDrawer drawer(&window);
    
    drawer.fill_background();
    drawer.draw_coords();
    drawer.draw_graph();
    
    while (window.is_running()) {
        window.handle_events();
        SDL_Delay(10);
    }
    
    return 0;
}