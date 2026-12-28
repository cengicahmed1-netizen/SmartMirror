#include "HomeScreen.hpp"

void drawHomeScreen(
    sf::RenderWindow& prozor,
    sf::Text& sat,
    sf::Text& naslov,
    sf::Text& weather,
    sf::Text& music,
    sf::Text& status,
    sf::RectangleShape& panel
)
{
    prozor.draw(panel);
    prozor.draw(sat);
    prozor.draw(naslov);
    prozor.draw(weather);
    prozor.draw(music);
    prozor.draw(status);
}