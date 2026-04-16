#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
class GameText
{
private:
	sf::Font font;
	sf::Text text;
public:

	GameText(float xPos, float yPos, std::string& pathToFont, std::string textString);
	void update(float xPos, float yPos, std::string textString);
	sf::Text getText();
};

