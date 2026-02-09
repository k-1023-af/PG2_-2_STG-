#pragma once
#include "Bullet.h"

class Player
{
public:
	Player();
	~Player();
	Bullet* bullet_;

	float posX_;
	float posY_;
	float radius_;
	float velocityX_;
	float velocityY_;
	int speedX_;
	int speedY_;	

	float scale_;
	bool isScaling_;

	float scaler_;
	float scaleMax_;
	float scaleMin_;

	bool isAlive_;
	bool isGround_;

	bool isHitX_;
	bool isHitY_;
	bool isHit_;

	void Update(char* keys, char* preKeys);

	void Draw();

};