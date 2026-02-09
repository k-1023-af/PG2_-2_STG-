#include "Player.h"
#include <Novice.h>
#include "Bullet.h"
#include "Enemy.h"
#include "Scene.h"
#include <math.h>

bool collisionPlayer(Player* a, Enemy* b) {
	Vector2 a1 = { (float)a->posX_ - a->radius_,  (float)a->posY_ - a->radius_ };
	Vector2 a2 = { (float)a->posX_ + a->radius_,  (float)a->posY_ + a->radius_ };
	Vector2 b1 = { (float)b->GetPosX() - b->GetRadius(), (float)b->GetPosY() - b->GetRadius() };
	Vector2 b2 = { (float)b->GetPosX() + b->GetRadius(),  (float)b->GetPosY() + b->GetRadius() };

	a->isHitX_ = false;
	a->isHitY_ = false;
	a->isHit_ = false;

	if (a2.x >= b1.x && a1.x <= b2.x) {
		a->isHitX_ = true;
	}
	if (a2.y >= b1.y && a1.y <= b2.y) {
		a->isHitY_ = true;
	}
	if (a->isHitX_ && a->isHitY_ && a->isGround_) {
		a->isHit_ = true;
		return true;
	}
	return false;
}

//Player.cpp


Player::Player() {
	posX_ = 200;
	posY_ = 200;
	radius_ = 30;
	velocityX_ = 0;
	velocityY_ = 0;
	speedX_ = 5;
	speedY_ = 2;

	scale_ = 1.0f;
	isScaling_ = false;
	scaler_ = 0.1f;
	scaleMax_ = 60.0f;
	scaleMin_ = 30.0f;
	isAlive_ = true;
	isGround_ = true;

	isHitX_ = false;
	isHitY_ = false;
	isHit_ = false;


	bullet_ = new Bullet();
}
Player::~Player() {
	delete bullet_;
}
void Player::Update(char* keys, char* preKeys) {
	velocityX_ = 0.0f;
	velocityY_ = 0.0f;

	if (keys[DIK_W]) {
		velocityY_++;
	}
	if (keys[DIK_S]) {
		velocityY_--;
	}
	if (keys[DIK_A]) {
		velocityX_--;
	}
	if (keys[DIK_D]) {
		velocityX_++;
	}

	// 画面外に出ないようにする
	if (posX_ + velocityX_ > kWindowWidth - 30) {
		velocityX_ = 0;
		posX_ = kWindowWidth - 30;
	}
	if (posX_  + velocityX_ < 0 + 30) {
		velocityX_ = 0;
		posX_ = 0 + 30;
	}
	if (posY_ + velocityY_ < 0 + 30) {
		velocityY_ = 0;
		posY_ = 0 + 30;
	}
	if (posY_ + velocityY_ > kWindowHeight - 30) {
		velocityY_ = 0;
		posY_ = kWindowHeight - 30;
	}

	float length = sqrtf(powf(velocityX_, 2) + powf(velocityY_, 2));
	if (length != 0) {
		velocityX_ = velocityX_ / length;
		velocityY_ = velocityY_ / length;

		posX_ += velocityX_ * speedX_;
		posY_ += velocityY_ * speedY_;
	}

	if (keys[DIK_SPACE] && !preKeys[DIK_SPACE] && isGround_) {
		isScaling_ = true;
		isGround_ = false;
	}

	if (isScaling_) {
		for (int i = 0; i < 10; i++) {
			radius_ += scaler_;
			if (radius_ >= 60) {
				radius_ = 60;
				isScaling_ = false;
			}
		}
	}
	if (!isScaling_) {
		if (radius_ >= 30) {
			for (int i = 0; i < 10; i++) {
				radius_ -= scaler_ ;
				if (radius_ <= 30) {
					radius_ = 30;
					isGround_ = true;
				}
			}
		}
	}

	bullet_->Update(keys);
	if (bullet_->isShot_ == false ||
		bullet_->isActive_ == true) {
		bullet_->posX_ = posX_;
		bullet_->posY_ = posY_;
		bullet_->posX2_ = posX_;
	}
}

void Player::Draw() {
	Novice::DrawEllipse(
		(int)posX_,
		kWindowHeight - (int)posY_,
		(int)radius_,
		(int)radius_,
		0.0f,
		0xFFFFFFFF,
		kFillModeSolid);

	bullet_->Draw();
}