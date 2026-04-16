#pragma once
#include "Enemy.h"
class EnemySlime : public Enemy
{
public:
	EnemySlime(float xPos, float yPos, std::string& texturePath, std::vector<std::unique_ptr<Platform>>& platforms_, std::unique_ptr<Player>& player_, std::unique_ptr<Weapon>& weapon_);
	void update() override;
	void move(const float& dt) override;
	void anim(const float& dt) override;
	void runAnim(const float& dt) override;
	void idleAnim(const float& dt) override;
	void deadAnim(const float& dt) override;

	
	void attackPlayer() override;

	


	void renderDetectionArea(sf::RenderWindow& window);

	void defaultMovement();
};

