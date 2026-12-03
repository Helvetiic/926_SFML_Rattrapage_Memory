#include "board.h"

#include <algorithm>
#include <random>

namespace {

constexpr float kMargin = 40.f;
constexpr float kTop = 90.f;
constexpr float kGap = 20.f;
const sf::Time kRevealDelay = sf::seconds(0.8f);

}  // namespace

Board::Board() {
  Reset();
}

void Board::Reset() {
  int values[kCardCount];
  // avec <= la boucle allait trop loin et ecrivait en dehors du tableau values
  for (int pair = 0; pair < kCardCount / 2; ++pair) {
    values[2 * pair] = pair;
    values[2 * pair + 1] = pair;
  }
  std::shuffle(values, values + kCardCount,
               std::mt19937(std::random_device{}()));

  for (int i = 0; i < kCardCount; ++i) {
    const int column = i % kColumns;
    const int row = i / kColumns;
    const sf::Vector2f position(kMargin + column * (Card::kSize.x + kGap),
                                kTop + row * (Card::kSize.y + kGap));
    cards_[i] = Card(values[i], position);
  }

  first_ = -1;
  second_ = -1;
  moves_ = 0;
  pairs_found_ = 0;
}

void Board::HandleClick(sf::Vector2f point) {
  if (second_ != -1) {
    return;  // a wrong pair is still on screen
  }
  for (int i = 0; i < kCardCount; ++i) {
    Card& card = cards_[i];
    if (card.state() != Card::State::kHidden || !card.Contains(point)) {
      continue;
    }
    card.set_state(Card::State::kRevealed);
    if (first_ == -1) {
      first_ = i;
    } else if (cards_[first_].value() == card.value()) {
      cards_[first_].set_state(Card::State::kMatched);
      card.set_state(Card::State::kMatched);
      first_ = -1;
      moves_++;
      pairs_found_++;
    } else {
      second_ = i;
      reveal_clock_.restart();
      moves_++;
    }
    return;
  }
}

// il manquait Board:: donc Update n'etait pas la fonction de la classe
void Board::Update() {
  if (second_ == -1 || reveal_clock_.getElapsedTime() < kRevealDelay) {
    return;
  }
  cards_[first_].set_state(Card::State::kHidden);
  cards_[second_].set_state(Card::State::kHidden);
  first_ = -1;
  second_ = -1;
}

void Board::Draw(sf::RenderWindow& window, const sf::Font& font) const {
  for (const Card& card : cards_) {
    card.Draw(window, font);
  }
}