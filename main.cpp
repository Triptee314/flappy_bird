#include <SDL2/SDL.h>
#include <vector>
#include <iostream>


class GameObject {
protected:
    int x, y, width, height;
    int hp;
    int maxHp;
    bool active;

public:
    GameObject(int x, int y, int w, int h, int hp) 
        : x(x), y(y), width(w), height(h), hp(hp), maxHp(hp), active(true) {}
    
    virtual ~GameObject() {}

    int getX() const { return x; }
    int getY() const { return y; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getHp() const { return hp; }
    bool isActive() const { return active; }

    void setY(int val) { y = val; }
    
    void resetHp() {
        hp = maxHp;
        active = true;
    }

    void takeDamage(int dmg) {
        hp -= dmg;
        if (hp <= 0) {
            hp = 0;
            active = false;
        }
    }

    virtual void update() = 0;
    virtual void render(SDL_Renderer* renderer) const = 0;
};


class PlayerShip : public GameObject {
private:
    int speed;

public:
    PlayerShip(int x, int y) : GameObject(x, y, 40, 40, 100), speed(5) {}

    void update() override {
        
        const Uint8* state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_LEFT] || state[SDL_SCANCODE_A])  x -= speed;
        if (state[SDL_SCANCODE_RIGHT] || state[SDL_SCANCODE_D]) x += speed;
        if (state[SDL_SCANCODE_UP] || state[SDL_SCANCODE_W])    y -= speed;
        if (state[SDL_SCANCODE_DOWN] || state[SDL_SCANCODE_S])  y += speed;

        if (x < 0) x = 0;
        if (x > 800 - width) x = 800 - width;
        if (y < 0) y = 0;
        if (y > 600 - height) y = 600 - height;
    }

    void render(SDL_Renderer* renderer) const override {
        SDL_Rect rect = { x, y, width, height };
        SDL_SetRenderDrawColor(renderer, 0, 255, 128, 255); 
        SDL_RenderFillRect(renderer, &rect);
    }
};

class EnemyShip : public GameObject {
private:
    int speed;

public:
    EnemyShip(int x, int y, int speed = 2) : GameObject(x, y, 30, 30, 30), speed(speed) {}

    void update() override {
        y += speed; 
        if (y > 600) {
            y = -30;
        }
    }

    void render(SDL_Renderer* renderer) const override {
        SDL_Rect rect = { x, y, width, height };
        SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255); 
        SDL_RenderFillRect(renderer, &rect);
    }
};


bool checkCollision(const GameObject* a, const GameObject* b) {
    return (a->getX() < b->getX() + b->getWidth() &&
            a->getX() + a->getWidth() > b->getX() &&
            a->getY() < b->getY() + b->getHeight() &&
            a->getY() + a->getHeight() > b->getY());
}


int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) return 1;

    SDL_Window* window = SDL_CreateWindow("OOP SDL2 Game", 
                                          SDL_WINDOWPOS_CENTERED, 
                                          SDL_WINDOWPOS_CENTERED, 
                                          800, 600, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);


    std::vector<GameObject*> world;
    PlayerShip* player = new PlayerShip(380, 500);
    world.push_back(player);
    world.push_back(new EnemyShip(200, 50, 2));
    world.push_back(new EnemyShip(500, 100, 3));

    bool running = true;
    SDL_Event event;

    // Core Game Loop
    while (running) {
        // 1. Process Input
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        // 2. Update Game State 
        for (auto* obj : world) {
            if (obj->isActive()) obj->update();
        }

        // 3. Collision Check
        for (auto* obj : world) {
            if (obj != player && obj->isActive()) {
                if (checkCollision(player, obj)) {
                    player->takeDamage(20);
                    obj->takeDamage(30); // Deactivate/destroy enemy
                    std::cout << "Collision detected! Player HP: " << player->getHp() << std::endl;
                }
            }
        }

        // Respawn destroyed enemies
        for (auto* obj : world) {
            if (obj != player && !obj->isActive()) {
                obj->setY(-30);
                obj->resetHp();
            }
        }

        // 4. Render Frame
        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255); // Dark background
        SDL_RenderClear(renderer);

        for (auto* obj : world) {
            if (obj->isActive()) obj->render(renderer);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); 
    }


    for (auto* obj : world) delete obj;
    world.clear();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}