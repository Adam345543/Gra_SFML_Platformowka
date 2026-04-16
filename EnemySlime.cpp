#include "EnemySlime.h"
EnemySlime::EnemySlime(float xPos, float yPos, std::string& texturePath, std::vector<std::unique_ptr<Platform>>& platforms_, std::unique_ptr<Player>& player_, std::unique_ptr<Weapon>& weapon_) :
	Enemy(xPos, yPos, texturePath, platforms_, player_, weapon_)
{
	spriteRect.top = 9;
	spriteRect.left = 5;
	spriteRect.height = 15;
	spriteRect.width = 14;
	movingSpeed = 75.f;
	isMovingRight = true;
	isDirectionUp = true;

	movingElapsed = 0.f;
	maxMovingElapsed = 1.0f;
	jumpForce = 1100.f;
	
	sprite.setTextureRect(spriteRect);
	sprite.setOrigin(spriteRect.width / 2, spriteRect.height);

	hp = 1;
	for (size_t i = 0; i < hp; i++) {
		hearts.push_back(std::make_unique<Heart>(xPos,yPos, heartTexture));
	}

	playerDetectionArea.height = 100.f;
	playerDetectionArea.width = 250.f;

	attackDuration = 0.4f;
	attackElapsed = 0.f;

	isAttacking = false;
	canAttack = true;
}


void EnemySlime::update() {
	dt = clock.restart().asSeconds();

	updateHeartsPos(0.f, -80.f);
	if (hp > 0) {
		checkIfHit();
		attackPlayer();
		move(dt);

	}
	else {
		if (isFalling) {
			velocity.y += gravityForce * dt;
			if (velocity.y > maxSpeedY) velocity.y = maxSpeedY;
		}
		sprite.setPosition(sprite.getPosition().x, sprite.getPosition().y + velocity.y);
		checkIfFalling();
	}
	anim(dt);
}


void EnemySlime::move(const float& dt) {
	movingElapsed += dt;

	if (movingElapsed >= maxMovingElapsed) {
		isMovingRight = !isMovingRight;
		movingElapsed = 0;
	}
	if (!isAttacking) defaultMovement();
	else {
		//if(!isFalling)velocity.y = -jumpForce * dt;
		//isAttacking = false;
		//jumpToPlayer();
	}
	if (isFalling) {
		velocity.y += gravityForce * dt;
		if (velocity.y > maxSpeedY) velocity.y = maxSpeedY;
	}
	else {
		if (isAttacking) {
			velocity.y = -jumpForce * dt;
			isAttacking = false;
		}
		else {

			velocity.y = 0;
		}
	}
	sprite.setPosition(sprite.getPosition().x + velocity.x, sprite.getPosition().y + velocity.y);
	checkIfFalling();
}


void EnemySlime::defaultMovement() {
	if (isMovingRight) {
		velocity.x = movingSpeed * dt;
		sprite.setScale(3, 3);
	}
	else {
		velocity.x = -movingSpeed * dt;
		sprite.setScale(-3, 3);
	}
}

void EnemySlime::anim(const float& dt) {
	if (hp > 0) {
		if (isAttacking) {
			runAnim(dt);
		}
		else {
			idleAnim(dt);
		}
	}
	else {
		deadAnim(dt);
	}
}

void EnemySlime::runAnim(const float& dt) {
	elapsedTime += dt;

	if (elapsedTime >= frameTime) {
		spriteRect.top = 33;
		currentFrame = (currentFrame + 1) % 4;
		spriteRect.left = 5 + (spriteRect.width + 10) * currentFrame;
		elapsedTime = 0;
	}
	sprite.setTextureRect(spriteRect);
}

void EnemySlime::idleAnim(const float& dt) {
	
	elapsedTime += dt;

	if (elapsedTime >= frameTime) {
		if (currentFrame == 3) isDirectionUp = false;
		if (currentFrame == 0) isDirectionUp = true;

		if (isDirectionUp) {
			spriteRect.top = 9;
			currentFrame = (currentFrame + 1) % 4;
			spriteRect.left = 5 + (spriteRect.width + 10) * currentFrame;
			elapsedTime = 0;
		}
		else {
			currentFrame--;
			spriteRect.left = 5 + (spriteRect.width + 10) * currentFrame;
			elapsedTime = 0;
		}
		sprite.setTextureRect(spriteRect);
	}
}

void EnemySlime::deadAnim(const float& dt) {
	
	elapsedTime += dt;
	frameTime = 0.3f;
	std::cout << "dead frame: " << deadFrame << std::endl;

	if (elapsedTime >= frameTime && deadFrame < 3) {
		std::cout << "isDead" << "  " << deadFrame << std::endl;

		spriteRect.top = 57;
		deadFrame++;
		spriteRect.left = 5 + (spriteRect.width + 10) * deadFrame;
		elapsedTime = 0;
	}
	sprite.setTextureRect(spriteRect);

	//std::cout << currentFrame << " , " << spriteRect.left << std::endl;
	if (deadFrame == 3)  {
			isDeadAnimFinished = true;
			//std::cout << "Animation finished";	
	}
}



void EnemySlime::attackPlayer() {
	
	attackElapsed += dt;

	playerDetectionArea.top = sprite.getGlobalBounds().top - 50.f;
	playerDetectionArea.left = sprite.getGlobalBounds().left - playerDetectionArea.width/2 + sprite.getLocalBounds().width;
	detectionAreaShape.setFillColor(sf::Color::Red);
	detectionAreaShape.setPosition(playerDetectionArea.left, playerDetectionArea.top);
	detectionAreaShape.setSize(sf::Vector2f(playerDetectionArea.width, playerDetectionArea.height));

	if (attackElapsed >= attackDuration) {
			canAttack = true;
	} 

	if (detectionAreaShape.getGlobalBounds().intersects(player->getSprite().getGlobalBounds()) ) {
			//canAttack = false;
			isAttacking = true;
			
			if (sprite.getPosition().x >= player->getSprite().getPosition().x) {
				velocity.x = -movingSpeed * 1.3 * dt;
				sprite.setScale(-3, 3);
			}
			else {
				velocity.x = movingSpeed * 1.3 * dt;
				sprite.setScale(3, 3);
			} 
			if (sprite.getGlobalBounds().intersects(player->getSprite().getGlobalBounds()) && canAttack) {
				player->hp--;
				canAttack = false;
				attackElapsed = 0.f;

			}

			std::cout << player->hp << std::endl;
			//std::cout << "playerIsAttacked" << std::endl;
			//std::cout << player->getSprite().getPosition().x << " , " << player->getSprite().getPosition().y << std::endl;
	}
	//std::cout << attackElapsed << " : " << attackDuration << std::endl;
}


void EnemySlime::renderDetectionArea(sf::RenderWindow & window) {
	window.draw(detectionAreaShape);
}

