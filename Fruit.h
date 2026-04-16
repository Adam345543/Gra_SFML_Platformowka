#pragma once
#include "Collectible.h"
class Fruit : public Collectible
{
public:
	Fruit(float xPos, float yPos, std::string& texturePath);
	void anim() override;
	void update() override;
};

