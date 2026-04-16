#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include "Platform.h"
#include "Heart.h"

#include "GameObject.h"
class Character : public GameObject
{
protected:

	std::string heartTexture;

	bool isFalling;
	float jumpForce;

	float frameTime;
	float elapsedTime;
	float movingSpeed;
	float gravityForce;
	float maxSpeedY;
	float dt;

	int currentFrame;
	int deadFrame;

	sf::Clock clock;
	sf::Vector2f velocity;

	std::vector<std::unique_ptr<Platform>> & platforms;
	std::vector<std::unique_ptr<Heart>> hearts;

public:
	bool isDeadAnimFinished;

	bool isMovingRight;
	bool isMovingLeft;
	bool isMoving;


	int hp;

	Character(float xPos, float yPos, std::string& texturePath, std::vector<std::unique_ptr<Platform>>& platforms_);

	void checkIfFalling();

	virtual void move(const float& dt) = 0;
	virtual void anim(const float& dt) = 0;
	virtual void runAnim(const float& dt) = 0;
	virtual void idleAnim(const float& dt) = 0;
	virtual void deadAnim(const float& dt) = 0;

	void updateHeartsPos(float xMove, float yMove);


	virtual void update() = 0;

	void renderStats(sf::RenderWindow& window);
};