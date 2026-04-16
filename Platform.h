#pragma once
#include "GameObject.h"
class Platform : public GameObject
{
public:
	Platform(float xPos, float yPos, std::string& texturePath);
};

