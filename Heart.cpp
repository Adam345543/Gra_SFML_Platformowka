#include "Heart.h"

Heart::Heart(float xPos, float yPos, std::string& texturePath) :
	GameObject(xPos, yPos, texturePath) 
{
	spriteRect.top = 0; spriteRect.left = 0;
	spriteRect.width = 15; spriteRect.height = 18;
	sprite.setTextureRect(spriteRect);
}

void Heart::changePosToSprite(float xPos, float yPos) {
	sprite.setPosition(sf::Vector2f(xPos, yPos));
}