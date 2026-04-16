#include "Enemy.h"
Enemy::Enemy(float xPos, float yPos, std::string& texturePath, std::vector<std::unique_ptr<Platform>>& platforms_, std::unique_ptr<Player>& player_, std::unique_ptr<Weapon>& weapon_) :
	Character(xPos, yPos, texturePath, platforms_),
	player{player_},
	weapon{weapon_}
{

}

void Enemy::checkIfHit() {
	static float hitElapsed = 0;
	sf::RectangleShape rect;
	if (sprite.getGlobalBounds().intersects(weapon->getSprite().getGlobalBounds()) && weapon->isAttacking) {

		//std::cout << "attacking" << std::endl;
		if (hitElapsed >= weapon->attackDuration) {
			hitElapsed = 0.f;
			hp--;
			//std::cout << "hit" << std::endl;
			//std::cout << hp << std::endl;
		}
	}
	else {
		hitElapsed += dt;
		//std::cout << "+dt" << std::endl;
	}
}