#include "Background.h"
Background::Background(float xPos, float yPos, std::string& texturePath, int height, int width, int left, int top) :
	GameObject(xPos, yPos, texturePath)
{
	spriteRect.top = top;
	spriteRect.left = left;
	spriteRect.height = height;
	spriteRect.width = width;
	sprite.setTextureRect(spriteRect);
}