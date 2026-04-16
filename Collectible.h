#pragma once
#include "GameObject.h"
class Collectible : public GameObject
{
protected:
	float ySpeed;
	float yMaxSpeed;

	bool isGoingUp;

	sf::Clock clock;
	float dt;
	float elapsedTime;
	float frameTime;
	int currentFrame;

public:
	Collectible(float xPos, float yPos, std::string& texturePath);

	void move();
	virtual void anim() = 0;
	virtual void update() = 0;
};

