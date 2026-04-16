#include "Weapon.h"
Weapon::Weapon(float xPos, float yPos, std::string& texturePath, std::unique_ptr<Player>& _player) :
	GameObject(xPos, yPos, texturePath),
    player{_player}
{
	spriteRect.top = 22;
	spriteRect.left = 146;
	spriteRect.height = 21;
	spriteRect.width = 11;
	sprite.setOrigin(player->getSprite().getLocalBounds().width / 2, spriteRect.height);
	sprite.setTextureRect(spriteRect);

    
    isAttacking = false;
    attackDuration = 0.2f;
    rotationAngle = 0.f;
    targetRotation = 120.f;
    attackElapsed = 0.f;
    rotationSpeed = 0.f;
    maxRotationSpeed = 1000.f;
    dt = 0.f;
}

void Weapon::update() {
    dt = clock.restart().asSeconds();
    
    if (player->isWeaponOnRight) {
        sprite.setScale(-3, 3);
        sprite.setPosition(sf::Vector2f(player->getSprite().getPosition().x + player->getSprite().getLocalBounds().width / 2 + 25, player->getSprite().getPosition().y - player->getSprite().getLocalBounds().height - 20));
    }

    else {
        sprite.setScale(3, 3);
        sprite.setPosition(sf::Vector2f(player->getSprite().getPosition().x + player->getSprite().getLocalBounds().width / 2 - 40, player->getSprite().getPosition().y - player->getSprite().getLocalBounds().height - 20));
    }
    attack(dt);
}

void Weapon::attack( const float &dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && !isAttacking) {
        isAttacking = true;
        clock.restart();
        rotationAngle = 0;
        attackElapsed = 0.0f;

    }

    if (!isAttacking) return;

    attackElapsed += dt;

    if (player->isWeaponOnRight) {
        rotationSpeed += (maxRotationSpeed / attackDuration) * dt;
    }
    else{
        rotationSpeed -= (maxRotationSpeed / attackDuration) * dt;
    }
    sprite.rotate(rotationSpeed * dt);

    if (attackElapsed >= attackDuration) {
        sprite.setRotation(0);
        rotationSpeed = 0;
        isAttacking = false;
        attackElapsed = 0.0f;
    }
}