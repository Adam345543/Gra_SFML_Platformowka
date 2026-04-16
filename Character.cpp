#include "Character.h"
#include <SFML/Graphics.hpp>

Character::Character(float xPos, float yPos, std::string& texturePath, std::vector<std::unique_ptr<Platform>>& platforms_) :
	GameObject(xPos, yPos, texturePath),
	platforms{platforms_},
	heartTexture{ "hearts.png" }
{
	currentFrame = 0;
	gravityForce = 100.f;
	elapsedTime = 0.f;
	frameTime = 0.15f;	
	maxSpeedY = 17.f;
	isFalling = true;
	isDeadAnimFinished = false;

	velocity.y = 0.f;
	velocity.x = 0.f;
	
	deadFrame = -1;
}

void Character::checkIfFalling() {
	bool wasFalling = isFalling;
	isFalling = true;

	for (std::unique_ptr<Platform>& platform : platforms) {
		sf::FloatRect spriteBounds = sprite.getGlobalBounds();
		sf::FloatRect platformBounds = platform->getSprite().getGlobalBounds();

		if (spriteBounds.intersects(platformBounds)) {
			if (spriteBounds.top + spriteBounds.height - velocity.y <= platformBounds.top) {
				isFalling = false;
				sprite.setPosition(sprite.getPosition().x, platformBounds.top );
				break;
			}
		}
	}
}

void Character::renderStats(sf::RenderWindow& window) {
	for (int i = 0; i < hp && i < hearts.size(); i++) {
		if (hearts[i]) { 
			window.draw(hearts[i]->getSprite());
		}
	}
}

void Character::updateHeartsPos(float xMove, float yMove) {
	float yOffset = sprite.getPosition().y - sprite.getLocalBounds().height + yMove;
	float xOffset = sprite.getPosition().x + xMove; 

	for (size_t i = 0; i < hearts.size(); i++) {
		hearts[i]->changePosToSprite(xOffset -10.f - hearts[i]->getSprite().getLocalBounds().width + 15.f * i , yOffset);
	}
}