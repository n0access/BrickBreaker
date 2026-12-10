#include "UI.hpp"

#include <algorithm>
#include <cmath>

namespace ui {

namespace {
constexpr float kPi = 3.14159265358979323846f;
}

void drawRoundedRect(sf::RenderTarget& target,
                     const sf::FloatRect& bounds,
                     float radius,
                     sf::Color fill,
                     float outlineThickness,
                     sf::Color outlineColor) {
    float w = bounds.size.x;
    float h = bounds.size.y;
    if (w <= 0.f || h <= 0.f) return;

    float r = std::clamp(radius, 0.f, std::min(w, h) * 0.5f);
    constexpr int kCornerPts = 6;

    sf::ConvexShape shape(static_cast<std::size_t>(kCornerPts * 4));
    const sf::Vector2f centers[4] = {
        {bounds.position.x + w - r, bounds.position.y + r},         // Top-Right
        {bounds.position.x + w - r, bounds.position.y + h - r},     // Bottom-Right
        {bounds.position.x + r,     bounds.position.y + h - r},     // Bottom-Left
        {bounds.position.x + r,     bounds.position.y + r}          // Top-Left
    };
    const float startAngles[4] = { -kPi * 0.5f, 0.f, kPi * 0.5f, kPi };

    std::size_t idx = 0;
    for (int c = 0; c < 4; ++c) {
        for (int i = 0; i < kCornerPts; ++i) {
            float t = static_cast<float>(i) / static_cast<float>(kCornerPts - 1);
            float ang = startAngles[c] + t * (kPi * 0.5f);
            shape.setPoint(idx++, {
                centers[c].x + std::cos(ang) * r,
                centers[c].y + std::sin(ang) * r
            });
        }
    }

    shape.setFillColor(fill);
    if (outlineThickness > 0.f) {
        shape.setOutlineThickness(outlineThickness);
        shape.setOutlineColor(outlineColor);
    }
    target.draw(shape);
}

void centerTextInRect(sf::Text& text, const sf::FloatRect& rect) {
    auto lb = text.getLocalBounds();
    text.setOrigin({lb.position.x + lb.size.x * 0.5f, lb.position.y + lb.size.y * 0.5f});
    text.setPosition({rect.position.x + rect.size.x * 0.5f, rect.position.y + rect.size.y * 0.5f});
}

Button::Button(const sf::FloatRect& bounds,
               sf::Color baseColor,
               sf::Color hoverColor,
               sf::Color outlineColor)
    : bounds_(bounds),
      baseColor_(baseColor),
      hoverColor_(hoverColor),
      outlineColor_(outlineColor) {}

bool Button::contains(sf::Vector2f point) const {
    return bounds_.contains(point);
}

void Button::updateHover(sf::Vector2f mousePos) {
    hovered_ = bounds_.contains(mousePos);
}

void Button::draw(sf::RenderTarget& target,
                  const sf::Font& font,
                  const sf::String& label,
                  unsigned int charSize) const {
    sf::Color fill = hovered_ ? hoverColor_ : baseColor_;
    sf::Color outline = hovered_ ? sf::Color(125, 200, 255) : outlineColor_;
    drawRoundedRect(target, bounds_, 12.f, fill, hovered_ ? 2.5f : 1.5f, outline);

    sf::Text text(font, label, charSize);
    text.setFillColor(sf::Color(240, 244, 255));
    text.setStyle(sf::Text::Bold);
    centerTextInRect(text, bounds_);
    target.draw(text);
}

FlagButton::FlagButton(FlagKind kind, const sf::FloatRect& cardBounds)
    : kind_(kind), cardBounds_(cardBounds) {}

bool FlagButton::contains(sf::Vector2f point) const {
    return cardBounds_.contains(point);
}

void FlagButton::updateHover(sf::Vector2f mousePos) {
    hovered_ = cardBounds_.contains(mousePos);
}

void FlagButton::draw(sf::RenderTarget& target,
                      const sf::Font& font,
                      bool selected) const {
    sf::Color bg = selected ? sf::Color(36, 56, 98)
                            : (hovered_ ? sf::Color(34, 44, 76) : sf::Color(24, 30, 54));
    sf::Color border = selected ? sf::Color(79, 195, 247)
                                : (hovered_ ? sf::Color(120, 145, 205) : sf::Color(62, 74, 114));
    float borderW = selected ? 3.f : (hovered_ ? 2.f : 1.5f);

    drawRoundedRect(target, cardBounds_, 14.f, bg, borderW, border);

    // Flag rectangle inside card
    float padX = 16.f;
    float padTop = 14.f;
    float flagW = cardBounds_.size.x - padX * 2.f;
    float flagH = cardBounds_.size.y - 52.f;
    sf::FloatRect flagRect({cardBounds_.position.x + padX, cardBounds_.position.y + padTop},
                           {flagW, flagH});

    if (kind_ == FlagKind::EnglishUK) {
        drawUKFlag(target, flagRect);
    } else {
        drawFranceFlag(target, flagRect);
    }

    // Crisp border around the flag artwork
    sf::RectangleShape frame(flagRect.size);
    frame.setPosition(flagRect.position);
    frame.setFillColor(sf::Color::Transparent);
    frame.setOutlineThickness(1.5f);
    frame.setOutlineColor(sf::Color(220, 228, 245, 160));
    target.draw(frame);

    // Language label below flag
    std::string utf8Label = (kind_ == FlagKind::EnglishUK) ? "English" : "Français";
    sf::String sfLabel = sf::String::fromUtf8(utf8Label.begin(), utf8Label.end());
    sf::Text label(font, sfLabel, 18);
    label.setFillColor(selected ? sf::Color(135, 220, 255) : sf::Color(225, 232, 248));
    label.setStyle(sf::Text::Bold);
    sf::FloatRect labelRect({cardBounds_.position.x, flagRect.position.y + flagRect.size.y + 4.f},
                            {cardBounds_.size.x, 30.f});
    centerTextInRect(label, labelRect);
    target.draw(label);

    // Active checkmark badge in top-right corner
    if (selected) {
        float badgeR = 11.f;
        sf::CircleShape badge(badgeR);
        badge.setFillColor(sf::Color(56, 198, 128));
        badge.setOutlineThickness(2.f);
        badge.setOutlineColor(sf::Color(18, 22, 41));
        badge.setPosition({cardBounds_.position.x + cardBounds_.size.x - badgeR * 2.f - 6.f,
                           cardBounds_.position.y + 6.f});
        target.draw(badge);

        // Vector checkmark inside badge
        sf::Vertex check[3];
        sf::Vector2f c = badge.getPosition() + sf::Vector2f(badgeR, badgeR);
        check[0].position = c + sf::Vector2f(-5.f, 0.f);
        check[1].position = c + sf::Vector2f(-1.5f, 4.f);
        check[2].position = c + sf::Vector2f(5.5f, -4.f);
        for (auto& v : check) v.color = sf::Color::White;
        target.draw(check, 3, sf::PrimitiveType::LineStrip);
    }
}

void FlagButton::drawFranceFlag(sf::RenderTarget& target, const sf::FloatRect& r) const {
    float stripeW = r.size.x / 3.f;
    sf::Color colors[3] = {
        sf::Color(0, 35, 149),   // Bleu
        sf::Color(255, 255, 255),// Blanc
        sf::Color(237, 41, 57)   // Rouge
    };
    for (int i = 0; i < 3; ++i) {
        sf::RectangleShape s({stripeW + (i < 2 ? 0.5f : 0.f), r.size.y});
        s.setPosition({r.position.x + stripeW * static_cast<float>(i), r.position.y});
        s.setFillColor(colors[i]);
        target.draw(s);
    }
}

void FlagButton::drawUKFlag(sf::RenderTarget& target, const sf::FloatRect& r) const {
    const sf::Color ukBlue(1, 33, 105);
    const sf::Color ukRed(200, 16, 46);
    const sf::Color ukWhite(255, 255, 255);

    // 1. Navy background
    sf::RectangleShape bg(r.size);
    bg.setPosition(r.position);
    bg.setFillColor(ukBlue);
    target.draw(bg);

    float x = r.position.x;
    float y = r.position.y;
    float w = r.size.x;
    float h = r.size.y;

    // Helper for a diagonal band clipped cleanly to the flag corners
    auto drawDiag = [&](float halfThickX, float halfThickY, sf::Color col, bool mainDiag) {
        sf::ConvexShape poly(6);
        if (mainDiag) {
            poly.setPoint(0, {x, y});
            poly.setPoint(1, {x + halfThickX, y});
            poly.setPoint(2, {x + w, y + h - halfThickY});
            poly.setPoint(3, {x + w, y + h});
            poly.setPoint(4, {x + w - halfThickX, y + h});
            poly.setPoint(5, {x, y + halfThickY});
        } else {
            poly.setPoint(0, {x + w, y});
            poly.setPoint(1, {x + w, y + halfThickY});
            poly.setPoint(2, {x + halfThickX, y + h});
            poly.setPoint(3, {x, y + h});
            poly.setPoint(4, {x, y + h - halfThickY});
            poly.setPoint(5, {x + w - halfThickX, y});
        }
        poly.setFillColor(col);
        target.draw(poly);
    };

    // 2. White saltires
    drawDiag(w * 0.14f, h * 0.22f, ukWhite, true);
    drawDiag(w * 0.14f, h * 0.22f, ukWhite, false);

    // 3. Red saltires
    drawDiag(w * 0.07f, h * 0.11f, ukRed, true);
    drawDiag(w * 0.07f, h * 0.11f, ukRed, false);

    // 4. White St. George cross
    float whiteV = w * 0.24f;
    float whiteH = h * 0.32f;
    sf::RectangleShape wVert({whiteV, h});
    wVert.setPosition({x + (w - whiteV) * 0.5f, y});
    wVert.setFillColor(ukWhite);
    target.draw(wVert);

    sf::RectangleShape wHoriz({w, whiteH});
    wHoriz.setPosition({x, y + (h - whiteH) * 0.5f});
    wHoriz.setFillColor(ukWhite);
    target.draw(wHoriz);

    // 5. Red St. George cross
    float redV = w * 0.14f;
    float redH = h * 0.18f;
    sf::RectangleShape rVert({redV, h});
    rVert.setPosition({x + (w - redV) * 0.5f, y});
    rVert.setFillColor(ukRed);
    target.draw(rVert);

    sf::RectangleShape rHoriz({w, redH});
    rHoriz.setPosition({x, y + (h - redH) * 0.5f});
    rHoriz.setFillColor(ukRed);
    target.draw(rHoriz);
}

} // namespace ui
