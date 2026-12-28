#include "SettingsScreen.hpp"

void drawSettingsScreen(
    sf::RenderWindow& prozor,
    sf::RectangleShape& panel,
    sf::Text& naslov
)
{
    naslov.setString("SETTINGS");

    prozor.draw(panel);
    prozor.draw(naslov);
}