#include "GameText.h"
GameText::GameText(float xPos, float yPos, std::string& pathToFont, std::string textString) {
    if (!font.loadFromFile(pathToFont)) {
        std::cerr << "Error loading font from " << pathToFont << std::endl;
        // Handle the error, possibly by setting a default font or exiting
    }
    else {
        std::cout << "Font loaded successfully from " << pathToFont << std::endl;
        text.setFont(font);
        text.setFillColor(sf::Color::Black);
        text.setCharacterSize(32);
        text.setPosition(sf::Vector2f(xPos, yPos));
        text.setString(textString);
    }
	
}

void GameText::update(float xPos, float yPos, std::string textString) {
	text.setString(textString);
	text.setPosition(sf::Vector2f(xPos, yPos));
}

sf::Text GameText::getText() {
	return text;
}