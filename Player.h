#pragma once
#include <vector>
#include <memory>
#include "Platform.h"
#include "Character.h"
class Player : public Character
{

private:
	
public:
	bool isWeaponOnRight;
	Player(float xPos, float yPos, std::string& texturePath, std::vector<std::unique_ptr<Platform>>& platforms_);

	void update() override;

	void move(const float& dt) override;
	void anim(const float& dt) override;
	void idleAnim(const float& dt) override;
	void runAnim(const float& dt) override;
	void deadAnim(const float& dt) override;

	
	
};

