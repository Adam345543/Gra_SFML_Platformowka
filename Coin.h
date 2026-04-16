#pragma once
#include "Collectible.h"
class Coin : public Collectible
{
public: 
	Coin(float xPos, float yPos, std::string& texturePath);

	void update() override;
	void anim() override;
	void setPosToLeftCorner(float sPox, float yPos);
};

