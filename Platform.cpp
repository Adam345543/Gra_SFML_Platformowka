#include "Platform.h"
Platform::Platform(float xPos, float yPos, std::string& texturePath) : 
	GameObject(xPos, yPos, texturePath)
{
	spriteRect.top = 0;
	spriteRect.left = 0;
	spriteRect.height = 16;
	spriteRect.width = 16;
	sprite.setTextureRect(spriteRect);
}