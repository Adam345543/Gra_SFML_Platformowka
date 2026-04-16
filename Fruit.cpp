#include "Fruit.h"
Fruit::Fruit(float xPos, float yPos, std::string& texturePath) :
	Collectible(xPos, yPos, texturePath) 
{
	spriteRect.left = 0; spriteRect.top = 48;
	spriteRect.height = 16; spriteRect.width = 14;

	sprite.setTextureRect(spriteRect);
}

void Fruit::update() {
	dt = clock.restart().asSeconds();
	anim();
	move();
}

void Fruit::anim() {
	elapsedTime += dt;
	if (elapsedTime >= frameTime * 12) {
		isGoingUp = !isGoingUp;
		elapsedTime = 0.f;
	}
}