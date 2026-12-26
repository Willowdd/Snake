#include <iostream>
#include "SDL2/SDL.h"
#include <vector>
#include <algorithm>
#include <deque>
#include "SDL2/SDL_ttf.h"

int main(int argc, char *argv[]) {

    srand(time(NULL));

    const int WIDTH = 800, HEIGHT = 600;
    bool running = true;
    bool stopMenu = false;
    bool loseMenu = false;
    bool startMenu = true;
    int points = 0;
    int maxPoints = 0;
    int dir = 0;

    SDL_Event event;

    enum DIRECTIONS {
    UP,
    RIGHT,
    DOWN,
    LEFT
    };

    SDL_Rect head {WIDTH / 2, HEIGHT / 2, 10, 10};

    std::deque<SDL_Rect> snake;
    int size = 1;

    SDL_Rect apple {rand() % 60*10, rand() % 50*10, 10, 10};

    if(SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        std::cout << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Snake", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
    WIDTH, HEIGHT, SDL_WINDOW_SHOWN);

    if(!window) {
        std::cout << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    TTF_Init();
    TTF_Font* font = TTF_OpenFont("font/Sk-Modernist-Regular.otf", 30);
    SDL_Color textColor = {255, 255, 255}; 

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    if(!renderer) {
        std::cout << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    while(running) {
        while(SDL_PollEvent(&event)) {
            if(event.type == SDL_QUIT) running = false;

            if(event.type == SDL_KEYDOWN) {
                if (startMenu && event.key.keysym.sym == SDLK_SPACE) startMenu = !startMenu; 
                else if(event.key.keysym.sym == SDLK_s && dir != UP) dir = DOWN;
                else if(event.key.keysym.sym == SDLK_w && dir != DOWN) dir = UP;
                else if(event.key.keysym.sym == SDLK_d && dir != LEFT) dir = RIGHT;
                else if(event.key.keysym.sym == SDLK_a && dir != RIGHT) dir = LEFT;
                else if(event.key.keysym.sym == SDLK_ESCAPE && !loseMenu) stopMenu = !stopMenu;
                else if(event.key.keysym.sym == SDLK_SPACE) { loseMenu = !loseMenu; maxPoints = 0; }
            }
        }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    if (startMenu) {
        SDL_Surface* textSurface = TTF_RenderText_Solid(font, "Press SPACE to begin", textColor);
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        SDL_Rect textRect = { (WIDTH - textSurface->w) / 2, (HEIGHT - textSurface->h) / 2, textSurface->w, textSurface->h };
        SDL_RenderCopy(renderer, textTexture, NULL, &textRect);

        SDL_FreeSurface(textSurface);
        SDL_DestroyTexture(textTexture);

        SDL_RenderPresent(renderer);
        SDL_Delay(50);
        
        continue;
    }

    if(stopMenu) {
        SDL_Surface* textSurface = TTF_RenderText_Solid(font, "Paused - Press ESC to continue", textColor);
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        SDL_Rect textRect = { (WIDTH - textSurface->w) / 2, (HEIGHT - textSurface->h) / 2, textSurface->w, textSurface->h };
        SDL_RenderCopy(renderer, textTexture, NULL, &textRect);

        SDL_FreeSurface(textSurface);
        SDL_DestroyTexture(textTexture);

        SDL_RenderPresent(renderer);
        SDL_Delay(50);

        continue; 
    }

    if(loseMenu) {
        std::string scoreLine = "You achieved a high score of " + std::to_string(maxPoints); 
        SDL_Surface* textSurface1 = TTF_RenderText_Solid(font, scoreLine.c_str(), textColor);
        SDL_Texture* textTexture1 = SDL_CreateTextureFromSurface(renderer, textSurface1);
        SDL_Rect textRect1 = { (WIDTH - textSurface1->w) / 2, (HEIGHT - textSurface1->h) / 2, textSurface1->w, textSurface1->h };
        
        std::string startLine = "Press SPACE to begin";
        SDL_Surface* textSurface2 = TTF_RenderText_Solid(font, startLine.c_str(), textColor);
        SDL_Texture* textTexture2 = SDL_CreateTextureFromSurface(renderer, textSurface2);
        SDL_Rect textRect2 = { (WIDTH - textSurface2->w) / 2, (HEIGHT - textSurface2->h) / 2 + 25, textSurface2->w, textSurface2->h }; 
        
        SDL_RenderCopy(renderer, textTexture1, NULL, &textRect1);
        SDL_RenderCopy(renderer, textTexture2, NULL, &textRect2);

        SDL_FreeSurface(textSurface1);
        SDL_FreeSurface(textSurface2);
        
        SDL_DestroyTexture(textTexture1);
        SDL_DestroyTexture(textTexture2);

        SDL_RenderPresent(renderer);
        SDL_Delay(50);
        
        continue; 
    }

    switch (dir) {
    case DOWN:
        head.y += 10;
        if (head.y >= HEIGHT) head.y = 0;
        break;
    case UP:
        head.y -= 10;
        if (head.y < 0) head.y = HEIGHT - 10;
        break;
    case RIGHT:
        head.x += 10;
        if (head.x >= WIDTH) head.x = 0;
        break;
    case LEFT:
        head.x -= 10;
        if (head.x < 0) head.x = WIDTH - 10;
        break;
    }

    if(head.x == apple.x && head.y == apple.y) {
        size += 10;
        apple.x = rand() % 60 * 10;
        apple.y = rand() % 50 * 10;
        points++;
    }

    std::for_each(snake.begin(),snake.end(),[&](auto &s) {
        if(head.x == s.x && head.y == s.y) {
            size = 1;
            maxPoints = std::max(points, maxPoints);
            points = 0;
            loseMenu = !loseMenu;
        } 
    });

    snake.push_front(head);

    while(snake.size() > size) snake.pop_back();

    std::string currScore = "Points: " + std::to_string(points);
    SDL_Surface* currScoreSurface = TTF_RenderText_Solid(font, currScore.c_str(), textColor);
    if (currScoreSurface == nullptr) {
        std::cerr << "TTF_RenderText_Solid: " << TTF_GetError() << std::endl;
        return 1;
    }
    SDL_Texture* currScoreTexture = SDL_CreateTextureFromSurface(renderer, currScoreSurface);
    if (currScoreTexture == nullptr) {
        std::cerr << "SDL_CreateTextureFromSurface: " << SDL_GetError() << std::endl;
        return 1;
    }
    SDL_Rect currScoreRect = { 10, 10, currScoreSurface->w, currScoreSurface->h };

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); 
    SDL_RenderFillRect(renderer, &apple);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); 
    for (const auto &s : snake) {
        SDL_RenderFillRect(renderer, &s);
    }
    
    SDL_RenderCopy(renderer, currScoreTexture, NULL, &currScoreRect);

    SDL_RenderPresent(renderer);

    SDL_DestroyTexture(currScoreTexture);
    SDL_FreeSurface(currScoreSurface);

    SDL_Delay(60);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    TTF_Quit();

    return 0;
}