#pragma once
#include "GameObject.h"
class Heart : public GameObject
{
public:
	Heart(float xPos, float yPos, std::string& texturePath);
	void changePosToSprite(float xPos, float yPos);
};

