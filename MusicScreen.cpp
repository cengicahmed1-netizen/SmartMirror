#include "MusicScreen.hpp"

void drawMusicScreen(
    sf::RenderWindow& prozor,
    sf::Text& music,
    sf::RectangleShape& panel
)
{
    prozor.draw(panel);
    prozor.draw(music);
}