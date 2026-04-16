#pragma once
#include "GameObject.h"
class Background : public GameObject
{
public:
	Background(float xPos, float yPos, std::string& texturePath, int height = 32, int width = 16, int left = 16, int top = 144);
};

