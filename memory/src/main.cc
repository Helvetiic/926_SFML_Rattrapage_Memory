#include <iostream>
#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

#include "board.h"

int main() {
  sf::RenderWindow window(sf::VideoMode({580, 750}), "Memory");
  window.setFramerateLimit(60);

  sf::Font font;
  if (!font.openFromFile("data/source-sans-pro-regular.ttf")) {
    std::cerr << "Font not found: data/source-sans-pro-regular.ttf\n"
              << "Run the game from the folder of its executable.\n";
    return 1;
  }

  Board board;
  sf::Text hud(font, "Moves: 0", 30);
  hud.setPosition({40.f, 28.f});

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::R && board.IsWon()) {
          board.Reset();
        }
      } else if (const auto* click =
                     event->getIf<sf::Event::MouseButtonPressed>()) {
        if (click->button == sf::Mouse::Button::Left) {
          board.HandleClick(window.mapPixelToCoords(click->position));
        }
                     }
    }

    board.Update();

    if (board.IsWon()) {
      hud.setString("You won in " + std::to_string(board.GetMoves()) + " moves!");
    } else {
      hud.setString("Moves: " + std::to_string(board.GetMoves()));
    }

    window.clear(sf::Color(20, 25, 35));
    board.Draw(window, font);
    window.draw(hud);
    window.display();
  }
}