#pragma once
#include "GameObject.h"
#include "Player.h"
class Weapon : public GameObject
{
private:
	sf::Clock clock;
	std::unique_ptr<Player>& player;

	float attackElapsed;
	float rotationAngle;
	float targetRotation;
	float rotationSpeed;
	float maxRotationSpeed;
	float dt;
public:
	
	float attackDuration;
	bool isAttacking;
	Weapon(float xPos, float yPos, std::string& texturePath, std::unique_ptr<Player>& _player);

	void attack(const float& dt);
	void update();
};

