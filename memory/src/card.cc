#include "card.h"

#include <string>

namespace {

  const sf::Color kBackColor(40, 60, 110);
  const sf::Color kMatchedOutline(110, 110, 110);
  const sf::Color kFaceColors[] = {
    sf::Color(230, 80, 80),  sf::Color(240, 160, 60), sf::Color(240, 220, 80),
    sf::Color(120, 200, 90), sf::Color(80, 200, 200), sf::Color(90, 140, 230),
    sf::Color(170, 110, 220), sf::Color(230, 130, 190)};

}  // namespace

Card::Card(int value, sf::Vector2f position)
    : value_(value), position_(position) {}

// il manquait le const, la fonction ne correspondait pas a celle du header
bool Card::Contains(sf::Vector2f point) const {
  return sf::FloatRect(position_, kSize).contains(point);
}

void Card::Draw(sf::RenderWindow& window, const sf::Font& font) const {
  sf::RectangleShape shape(kSize);
  shape.setPosition(position_);
  shape.setOutlineThickness(3.f);
  shape.setOutlineColor(sf::Color::White);

  if (state_ == State::kHidden) {
    shape.setFillColor(kBackColor);
    window.draw(shape);
    return;
  }

  shape.setFillColor(kFaceColors[value_]);
  if (state_ == State::kMatched) {
    shape.setOutlineColor(kMatchedOutline);
  }
  window.draw(shape);

  sf::Text label(font, std::to_string(value_ + 1), 56);
  label.setFillColor(sf::Color::Black);
  const sf::FloatRect bounds = label.getLocalBounds();
  label.setOrigin(bounds.position + bounds.size / 2.f);
  label.setPosition(position_ + kSize / 2.f);
  window.draw(label);
}