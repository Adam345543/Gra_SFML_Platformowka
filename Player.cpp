#include "Player.h"
Player::Player(float xPos, float yPos, std::string& texturePath, std::vector<std::unique_ptr<Platform>>& platforms_) :
	Character(xPos, yPos, texturePath, platforms_)
	
{
	spriteRect.top = 9;
	spriteRect.left = 9;
	spriteRect.height = 19;
	spriteRect.width = 13;

	sprite.setOrigin(spriteRect.width / 2, spriteRect.height);
	sprite.setTextureRect(spriteRect);
	
	
	movingSpeed = 600.f;
	jumpForce = 1500.f;
	
	isWeaponOnRight = true;
	isMoving = false;

	hp = 5;
	for (size_t i = 0; i < hp; i++) {
		hearts.push_back(std::make_unique<Heart>(20.f + i * 2*25.f, 40.f, heartTexture));
	}
}


void Player::update() {
	float dt = clock.restart().asSeconds();
	anim(dt);
	if (hp > 0) {
		move(dt);
		updateHeartsPos(-7.f * hp, -135.f);
	}
}

void Player::move(const float& dt) {
	if (isFalling) {
		velocity.y += gravityForce * dt;
		if (velocity.y > maxSpeedY) velocity.y = maxSpeedY;
	}
	else {
		velocity.y = 0;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
		isMovingRight = true;
		isWeaponOnRight = true;
		isMovingLeft = false;
		isMoving = true;
		sprite.setScale(3, 3);
		velocity.x = movingSpeed * dt;
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
		isMovingRight = false;
		isWeaponOnRight = false;
		isMovingRight = true;
		isMoving = true;
		sprite.setScale(-3, 3);
		velocity.x = -movingSpeed * dt;
	}
	else {
		isMoving = false;
		isMovingRight = false;
		isMovingLeft = false;
		velocity.x = 0;

	}
	if (!isFalling) {
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
			velocity.y = -jumpForce * dt;
		}
	}

	sprite.setPosition(sprite.getPosition().x + velocity.x, sprite.getPosition().y + velocity.y);
	checkIfFalling();
}


void Player::anim(const float& dt) {
	if (hp > 0) {

		if (isMoving) {
			runAnim(dt);
		}
		else {
			idleAnim(dt);
		}
	}
	else deadAnim(dt);


}


void Player::idleAnim(const float& dt) {
	elapsedTime += dt;

	if (elapsedTime >= frameTime) {
		spriteRect.top = 9;
		currentFrame = (currentFrame + 1) % 4;
		spriteRect.left = 9 + (spriteRect.width + 19) * currentFrame;
		elapsedTime = 0;
	}
	sprite.setTextureRect(spriteRect);
}

void Player::runAnim(const float& dt) {
	elapsedTime += dt;

	if (elapsedTime >= frameTime) {
		spriteRect.top = 73;
		currentFrame = (currentFrame + 1) % 8;
		spriteRect.left = 9 + (spriteRect.width + 19) * currentFrame;
		elapsedTime = 0;
	}

	sprite.setTextureRect(spriteRect);
}



void Player::deadAnim(const float& dt) {
	elapsedTime += dt;
	frameTime = 0.3f;
	
	if (elapsedTime >= frameTime && deadFrame < 3) {
		std::cout << "isDead" << "  " << deadFrame <<  std::endl;
		spriteRect.width = 20;
		spriteRect.top = 232;
		deadFrame++;
		spriteRect.left = 9 + (spriteRect.width + 12) * deadFrame;
		elapsedTime = 0;
	}
	sprite.setTextureRect(spriteRect);

	if(deadFrame == 3) isDeadAnimFinished = true;
	
	
}


