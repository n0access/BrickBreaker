#include "Entities.hpp"
#include "UI.hpp"

#include <algorithm>
#include <cmath>

// ======================== BRICK ========================

Brick Brick::createFromChar(char code, const sf::FloatRect& bounds) {
    Brick b;
    b.bounds = bounds;
    switch (code) {
        case '1':
            b.hp = b.maxHp = 1;
            b.baseColor = sf::Color(33, 150, 243); // Blue
            break;
        case '2':
            b.hp = b.maxHp = 1;
            b.baseColor = sf::Color(67, 160, 71);  // Green
            break;
        case '3':
            b.hp = b.maxHp = 2;
            b.baseColor = sf::Color(253, 216, 53); // Yellow
            break;
        case '4':
            b.hp = b.maxHp = 2;
            b.baseColor = sf::Color(251, 140, 0);  // Orange
            break;
        case '5':
            b.hp = b.maxHp = 3;
            b.baseColor = sf::Color(229, 57, 53);  // Red
            break;
        case '#':
            b.hp = b.maxHp = 999;
            b.indestructible = true;
            b.baseColor = sf::Color(96, 125, 139); // Steel slate
            break;
        default:
            b.destroyed = true;
            break;
    }
    return b;
}

void Brick::hit() {
    if (destroyed) return;
    hitFlash = 0.12f;
    if (indestructible) return;
    --hp;
    if (hp <= 0) {
        hp = 0;
        destroyed = true;
    }
}

void Brick::update(float dt) {
    if (hitFlash > 0.f) {
        hitFlash = std::max(0.f, hitFlash - dt);
    }
}

void Brick::draw(sf::RenderTarget& target) const {
    if (destroyed) return;

    sf::Color col = baseColor;
    // Darken slightly as durability drops so damage is unmistakable
    if (!indestructible && maxHp > 1 && hp < maxHp) {
        float ratio = static_cast<float>(hp) / static_cast<float>(maxHp);
        float factor = 0.62f + 0.38f * ratio;
        col.r = static_cast<std::uint8_t>(col.r * factor);
        col.g = static_cast<std::uint8_t>(col.g * factor);
        col.b = static_cast<std::uint8_t>(col.b * factor);
    }

    if (hitFlash > 0.f) {
        col = sf::Color(
            static_cast<std::uint8_t>(std::min(255, col.r + 75)),
            static_cast<std::uint8_t>(std::min(255, col.g + 75)),
            static_cast<std::uint8_t>(std::min(255, col.b + 75))
        );
    }

    ui::drawRoundedRect(target, bounds, 5.f, col,
                        indestructible ? 1.5f : 0.f,
                        sf::Color(176, 190, 197));

    // Top glossy highlight strip
    sf::FloatRect highlight({bounds.position.x + 4.f, bounds.position.y + 3.f},
                            {bounds.size.x - 8.f, 4.f});
    ui::drawRoundedRect(target, highlight, 2.f, sf::Color(255, 255, 255, 55));

    // Visual cracks for damaged multi-HP bricks
    if (!indestructible && hp < maxHp) {
        float x = bounds.position.x;
        float y = bounds.position.y;
        float w = bounds.size.x;
        float h = bounds.size.y;

        sf::Vertex crack1[4];
        crack1[0].position = {x + w * 0.28f, y + 2.f};
        crack1[1].position = {x + w * 0.38f, y + h * 0.45f};
        crack1[2].position = {x + w * 0.30f, y + h * 0.72f};
        crack1[3].position = {x + w * 0.44f, y + h - 2.f};
        for (auto& v : crack1) v.color = sf::Color(18, 22, 41, 210);
        target.draw(crack1, 4, sf::PrimitiveType::LineStrip);

        if (maxHp >= 3 && hp == 1) {
            sf::Vertex crack2[4];
            crack2[0].position = {x + w * 0.72f, y + 2.f};
            crack2[1].position = {x + w * 0.62f, y + h * 0.42f};
            crack2[2].position = {x + w * 0.74f, y + h * 0.70f};
            crack2[3].position = {x + w * 0.58f, y + h - 2.f};
            for (auto& v : crack2) v.color = sf::Color(18, 22, 41, 210);
            target.draw(crack2, 4, sf::PrimitiveType::LineStrip);
        }
    }

    // Small durability pip dots for 2-3 HP bricks so players can read remaining hits at a glance
    if (!indestructible && maxHp > 1) {
        float dotR = 2.4f;
        float spacing = 7.f;
        float totalW = static_cast<float>(hp - 1) * spacing;
        float startX = bounds.position.x + bounds.size.x * 0.5f - totalW * 0.5f;
        float cy = bounds.position.y + bounds.size.y * 0.55f;
        for (int i = 0; i < hp; ++i) {
            sf::CircleShape dot(dotR);
            dot.setOrigin({dotR, dotR});
            dot.setPosition({startX + static_cast<float>(i) * spacing, cy});
            dot.setFillColor(sf::Color(18, 22, 41, 145));
            target.draw(dot);
        }
    }
}

// ======================== PADDLE ========================

sf::FloatRect Paddle::getBounds() const {
    return sf::FloatRect({position.x - width * 0.5f, position.y - height * 0.5f},
                         {width, height});
}

void Paddle::reset(float centerX, float y) {
    position = {centerX, y};
    width = baseWidth;
    wideTimer = 0.f;
}

void Paddle::activateWide(float durationSec) {
    wideTimer = durationSec;
}

void Paddle::update(float dt, float minX, float maxX) {
    float targetWidth = (wideTimer > 0.f) ? (baseWidth * 1.5f) : baseWidth;
    if (wideTimer > 0.f) {
        wideTimer = std::max(0.f, wideTimer - dt);
    }
    // Smooth width interpolation
    width += (targetWidth - width) * std::min(1.f, dt * 10.f);

    float halfW = width * 0.5f;
    position.x = std::clamp(position.x, minX + halfW, maxX - halfW);
}

void Paddle::draw(sf::RenderTarget& target) const {
    sf::FloatRect rect = getBounds();
    sf::Color fill = (wideTimer > 0.f) ? sf::Color(185, 236, 255) : sf::Color(220, 227, 240);
    sf::Color outline = (wideTimer > 0.f) ? sf::Color(79, 195, 247) : sf::Color(160, 175, 205);
    ui::drawRoundedRect(target, rect, height * 0.5f, fill, wideTimer > 0.f ? 2.f : 0.f, outline);
}

// ======================== BALL ========================

void Ball::updateTrail(float dt) {
    if (attached) {
        trail.clear();
        return;
    }
    trailTimer += dt;
    if (trailTimer >= 0.018f) {
        trailTimer = 0.f;
        trail.push_back(position);
        if (trail.size() > 14) {
            trail.pop_front();
        }
    }
}

void Ball::draw(sf::RenderTarget& target, bool slowActive) const {
    // Dotted trajectory trail (matching the reference illustration!)
    for (std::size_t i = 0; i < trail.size(); ++i) {
        float t = static_cast<float>(i + 1) / static_cast<float>(trail.size() + 1);
        float dotR = 2.0f + t * 1.6f;
        sf::CircleShape dot(dotR);
        dot.setOrigin({dotR, dotR});
        dot.setPosition(trail[i]);
        std::uint8_t alpha = static_cast<std::uint8_t>(t * 175.f);
        dot.setFillColor(slowActive ? sf::Color(140, 225, 255, alpha)
                                    : sf::Color(240, 244, 255, alpha));
        target.draw(dot);
    }

    // Main ball
    sf::CircleShape circle(radius);
    circle.setOrigin({radius, radius});
    circle.setPosition(position);
    circle.setFillColor(slowActive ? sf::Color(179, 238, 255) : sf::Color::White);
    target.draw(circle);
}

// ======================== POWER-UP ========================

sf::FloatRect PowerUp::getBounds() const {
    return sf::FloatRect({position.x - size.x * 0.5f, position.y - size.y * 0.5f}, size);
}

void PowerUp::update(float dt) {
    position.y += fallSpeed * dt;
}

void PowerUp::draw(sf::RenderTarget& target, const sf::Font& font) const {
    sf::FloatRect r = getBounds();
    sf::Color fill;
    sf::Color outline;
    std::string symbol;

    switch (type) {
        case PowerUpType::WidePaddle:
            fill = sf::Color(115, 92, 224);    // Purple '+' like illustration
            outline = sf::Color(186, 170, 255);
            symbol = "+";
            break;
        case PowerUpType::MultiBall:
            fill = sf::Color(0, 150, 136);     // Teal 'x3'
            outline = sf::Color(128, 235, 220);
            symbol = "x3";
            break;
        case PowerUpType::SlowBall:
            fill = sf::Color(245, 158, 11);    // Amber 'S'
            outline = sf::Color(255, 220, 130);
            symbol = "S";
            break;
    }

    ui::drawRoundedRect(target, r, 8.f, fill, 1.5f, outline);

    sf::Text text(font, symbol, 16);
    text.setFillColor(sf::Color::White);
    text.setStyle(sf::Text::Bold);
    ui::centerTextInRect(text, r);
    target.draw(text);
}
