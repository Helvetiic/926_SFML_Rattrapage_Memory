#ifndef MEMORY_CARD_H_
#define MEMORY_CARD_H_

#include <SFML/Graphics.hpp>

// One card of the board: a value, a position, and what the player sees of it.
class Card {
public:
 enum class State { kHidden, kRevealed, kMatched };

 static constexpr sf::Vector2f kSize{110.f, 140.f};

 Card() = default;
 Card(int value, sf::Vector2f position);

 int value() const { return value_; }
 State state() const { return state_; }
 void set_state(State state) { state_ = state; }

 bool Contains(sf::Vector2f point) const;
 void Draw(sf::RenderWindow& window, const sf::Font& font) const;

private:
 int value_ = 0;
 sf::Vector2f position_;
 State state_ = State::kHidden;
 // il manquait le point-virgule a la fin de la classe
};

#endif  // MEMORY_CARD_H_