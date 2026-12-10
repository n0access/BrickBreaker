#pragma once

#include <SFML/Graphics.hpp>
#include <deque>
#include <vector>

struct Brick {
    sf::FloatRect bounds{};
    int hp = 1;
    int maxHp = 1;
    bool indestructible = false;
    bool destroyed = false;
    sf::Color baseColor{33, 150, 243};
    float hitFlash = 0.f;

    void hit();
    void update(float dt);
    void draw(sf::RenderTarget& target) const;

    static Brick createFromChar(char code, const sf::FloatRect& bounds);
};

struct Paddle {
    sf::Vector2f position{}; // center
    float baseWidth = 128.f;
    float width = 128.f;
    float height = 18.f;
    float speed = 640.f;
    float wideTimer = 0.f;

    sf::FloatRect getBounds() const;
    void reset(float centerX, float y);
    void activateWide(float durationSec = 12.f);
    void update(float dt, float minX, float maxX);
    void draw(sf::RenderTarget& target) const;
};

struct Ball {
    sf::Vector2f position{};
    sf::Vector2f velocity{};
    float radius = 9.f;
    bool attached = true;
    std::deque<sf::Vector2f> trail;
    float trailTimer = 0.f;

    void updateTrail(float dt);
    void draw(sf::RenderTarget& target, bool slowActive) const;
};

enum class PowerUpType {
    WidePaddle,
    MultiBall,
    SlowBall
};

struct PowerUp {
    PowerUpType type = PowerUpType::WidePaddle;
    sf::Vector2f position{}; // center
    sf::Vector2f size{54.f, 24.f};
    float fallSpeed = 165.f;
    bool active = true;

    sf::FloatRect getBounds() const;
    void update(float dt);
    void draw(sf::RenderTarget& target, const sf::Font& font) const;
};

struct Particle {
    sf::Vector2f position{};
    sf::Vector2f velocity{};
    sf::Color color{};
    float life = 0.f;
    float maxLife = 0.45f;
    float size = 4.f;
};
