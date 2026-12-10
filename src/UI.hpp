#pragma once

#include <SFML/Graphics.hpp>
#include <string>

namespace ui {

// Draws a smooth rounded rectangle onto target.
void drawRoundedRect(sf::RenderTarget& target,
                     const sf::FloatRect& bounds,
                     float radius,
                     sf::Color fill,
                     float outlineThickness = 0.f,
                     sf::Color outlineColor = sf::Color::Transparent);

// Centers an sf::Text inside a given rectangle (accounting for localBounds offset).
void centerTextInRect(sf::Text& text, const sf::FloatRect& rect);

class Button {
public:
    Button() = default;
    Button(const sf::FloatRect& bounds,
           sf::Color baseColor = sf::Color(36, 45, 78),
           sf::Color hoverColor = sf::Color(55, 70, 118),
           sf::Color outlineColor = sf::Color(92, 114, 175));

    void setBounds(const sf::FloatRect& bounds) { bounds_ = bounds; }
    const sf::FloatRect& getBounds() const { return bounds_; }

    bool contains(sf::Vector2f point) const;
    void updateHover(sf::Vector2f mousePos);
    void draw(sf::RenderTarget& target,
              const sf::Font& font,
              const sf::String& label,
              unsigned int charSize = 22) const;

private:
    sf::FloatRect bounds_{};
    sf::Color baseColor_{36, 45, 78};
    sf::Color hoverColor_{55, 70, 118};
    sf::Color outlineColor_{92, 114, 175};
    bool hovered_ = false;
};

enum class FlagKind {
    EnglishUK,
    FrenchFR
};

class FlagButton {
public:
    FlagButton() = default;
    FlagButton(FlagKind kind, const sf::FloatRect& cardBounds);

    void setBounds(const sf::FloatRect& cardBounds) { cardBounds_ = cardBounds; }
    bool contains(sf::Vector2f point) const;
    void updateHover(sf::Vector2f mousePos);
    void draw(sf::RenderTarget& target,
              const sf::Font& font,
              bool selected) const;

private:
    void drawUKFlag(sf::RenderTarget& target, const sf::FloatRect& r) const;
    void drawFranceFlag(sf::RenderTarget& target, const sf::FloatRect& r) const;

    FlagKind kind_ = FlagKind::EnglishUK;
    sf::FloatRect cardBounds_{};
    bool hovered_ = false;
};

} // namespace ui
