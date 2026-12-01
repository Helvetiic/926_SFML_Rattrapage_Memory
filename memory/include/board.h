#ifndef MEMORY_BOARD_H_
#define MEMORY_BOARD_H_

#include <vector>

#include <SFML/Graphics.hpp>

#include "card.h"

// The 4 x 4 grid of cards and the rules of the game: reveal two cards,
// keep them if they match, hide them again after a short delay otherwise.
class Board {
 public:
  Board();

  void HandleClick(sf::Vector2f point);
  void Update();
  void Draw(sf::RenderWindow& window, const sf::Font& font) const;

 private:
  static constexpr int kColumns = 4;
  static constexpr int kRows = 4;
  static constexpr int kCardCount = kColumns * kRows;

  std::vector<Card> cards_;
  int first_ = -1;   // index of the first revealed card, -1 if none
  int second_ = -1;  // index of the second one while a wrong pair is shown
  sf::Clock reveal_clock_;
};

#endif  // MEMORY_BOARD_H_
