#include "Collectible.h"

Collectible::Collectible(float xPos, float yPos, std::string& texturePath) : 
	GameObject(xPos, yPos, texturePath)
{
	frameTime = 0.15f;
	elapsedTime = 0.f;
	currentFrame = 0;

	ySpeed = 0.f;

	yMaxSpeed = 30.f;
	isGoingUp = true;
}

void Collectible::move() {
	if (isGoingUp) {
		ySpeed = -yMaxSpeed * dt;
	}
	else {
		ySpeed = yMaxSpeed * dt;
	}
	sprite.setPosition(sprite.getPosition().x, sprite.getPosition().y + ySpeed);
}