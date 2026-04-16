#pragma once
#include <SFML/Graphics.hpp>
#include <iostream> 
class GameObject
{
protected:
	sf::Sprite sprite;
	sf::Texture texture;
	sf::IntRect spriteRect;

public:
	GameObject(float xPos, float yPos, std::string &texturePath);
	void editSpriteRect(int left, int top, int width, int height);
	sf::Sprite getSprite();
};