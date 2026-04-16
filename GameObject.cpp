#include "GameObject.h"

GameObject::GameObject(float xPos, float yPos, std::string &texturePath) {
	//texture setup
	if (!texture.loadFromFile(texturePath)) std::cout << "failed to load texture";
	
	//sprite setup
	sprite.setTexture(texture);
	sprite.setScale(3, 3);
	sprite.setPosition(sf::Vector2f(xPos, yPos));
}

sf::Sprite GameObject::getSprite() {
	return sprite;
}

void GameObject::editSpriteRect(int left, int top, int width, int height) {
	spriteRect.top = top; spriteRect.left = left;
	spriteRect.width = width; spriteRect.height = height;
}