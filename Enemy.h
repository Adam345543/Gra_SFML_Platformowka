#pragma once
#include "Character.h"
#include "Player.h"
#include "Weapon.h"
class Enemy : public Character
{
protected:
	std::unique_ptr<Player>& player;
	std::unique_ptr<Weapon>& weapon;

	sf::FloatRect playerDetectionArea;
	sf::RectangleShape detectionAreaShape;
	float attackDuration;
	bool isPlayerDetected;
	bool canAttack;
	bool isAttacking;
	float attackElapsed;

	bool isDirectionUp;
	float movingElapsed;
	float maxMovingElapsed;

public:
	Enemy(float xPos, float yPos, std::string& texturePath, std::vector<std::unique_ptr<Platform>>& platforms_, std::unique_ptr<Player>& player_, std::unique_ptr<Weapon>& weapon_);
	
	virtual void attackPlayer() = 0;
	void checkIfHit();
};