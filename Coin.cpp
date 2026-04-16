#include "Coin.h"

Coin::Coin(float xPos, float yPos, std::string& texturePath) :
	Collectible(xPos, yPos, texturePath) 
{
	spriteRect.left = 3; spriteRect.top = 3;
	spriteRect.height = 10; spriteRect.width = 16;

	sprite.setTextureRect(spriteRect);
}

void Coin::update(){
	dt = clock.restart().asSeconds();
	anim();
	move();
}


void Coin::anim() {
	
	if (currentFrame == 0) isGoingUp = true;
	else if (currentFrame == 11) isGoingUp = false;


	elapsedTime += dt;
	if (elapsedTime >= frameTime) {


		if (isGoingUp) {
			currentFrame = (currentFrame + 1) % 12;
		}
		else {
			currentFrame--;
		}
		spriteRect.left = (spriteRect.width) * currentFrame;
		elapsedTime = 0;

	}

	sprite.setTextureRect(spriteRect);


}


void Coin::setPosToLeftCorner(float xPos, float yPos) {
	sprite.setPosition(sf::Vector2f(xPos, yPos));
}