#include <Novice.h>
#include "Bullet.h"
#include "Scene.h"
#include <math.h>
#include "Player.h"

Bullet::Bullet() {
	posX_ = 200;
	posX2_ = 200;
	posY_ = 200;
	speed_ = 15;
	drillLength_ = 30.0f;
	radius_ = 4;
	isShot_ = false;
	isActive_ = false;

	bulletType_ = kBulletTypeRapid;
	bulletRotateX_ = 0.0f;
}
Bullet::~Bullet() {
}

void Bullet::Update(char* keys) {

	if (keys[DIK_1]) {
		bulletType_ = kBulletTypeRapid;
	}
	if (keys[DIK_2]) {
		bulletType_ = kBulletTypeSpread;
	}
	if (keys[DIK_3]) {
		bulletType_ = kBulletTypeDrill;
	}

	switch (bulletType_) {
		case kBulletTypeRapid:
			isActive_ = false;
			isShot_ = true;
			speed_ = 15;
			if (isShot_) {
				posY_ += speed_;
			}
			break;
		case kBulletTypeSpread:
			isActive_ = false;
			isShot_ = true;

			speed_ = 10;
			if (isShot_) {
				posX_ += speed_;
				posX2_ -= speed_;
				posY_ += speed_;
			}
			break;
		case kBulletTypeDrill:
			isActive_ = true;
			isShot_ = false;

			break;
	}

	// 画面外に出たら消える
	if (posX_ > kWindowWidth) {
		isShot_ = false;
	}
	if (posX_ < 0) {
		isShot_ = false;
	}
	if (posY_ < 0) {
		isShot_ = false;
	}
	if (posY_ > kWindowHeight) {
		isShot_ = false;
	}
}

void Bullet::Draw() {

	switch (bulletType_) {

	case kBulletTypeRapid:
		if (isShot_ == true) {
			Novice::DrawEllipse(
				(int)posX_,
				kWindowHeight - (int)posY_,
				(int)radius_,
				(int)radius_,
				0.0f,
				0xFFFF00FF,
				kFillModeSolid);
		}
		break;
	case kBulletTypeSpread:
		if (isShot_ == true) {
			Novice::DrawEllipse(
				(int)posX_,
				kWindowHeight - (int)posY_,
				(int)radius_,
				(int)radius_,
				0.0f,
				0xFFFF00FF,
				kFillModeSolid);

			Novice::DrawEllipse(
				(int)posX2_,
				kWindowHeight - (int)posY_,
				(int)radius_,
				(int)radius_,
				0.0f,
				0xFFFF00FF,
				kFillModeSolid);
		}
		break;
	case kBulletTypeDrill:
		if (isActive_ == true) {
			Novice::DrawTriangle(
				(int)posX_ - (int)bulletRotateX_,
				kWindowHeight - (int)posY_ - (int)radius_,
				(int)posX_,
				kWindowHeight - (int)posY_ - (int)radius_ * 24 - (int)drillLength_,
				(int)posX_ + (int)bulletRotateX_,
				kWindowHeight - (int)posY_ - (int)radius_,
				0xFFFF00FF,
				kFillModeSolid);
		}
		break;
	}
	

	if (bulletType_ == kBulletTypeRapid) {
		Novice::DrawBox(10, 590, 200, 30, 0.0f, WHITE, kFillModeSolid);
		Novice::DrawBox(12, 592, 196, 26, 0.0f, BLACK, kFillModeSolid);
		Novice::ScreenPrintf(20, 595, "Bullet Type: Rapid");
		Novice::DrawBox(233, 585, 34, 50, 0.0f, RED, kFillModeWireFrame);
	}
	else if (bulletType_ == kBulletTypeSpread) {
		Novice::DrawBox(10, 590, 200, 30, 0.0f, WHITE, kFillModeSolid);
		Novice::DrawBox(12, 592, 196, 26, 0.0f, BLACK, kFillModeSolid);
		Novice::ScreenPrintf(20, 595, "Bullet Type: Spread");
		Novice::DrawBox(283, 585, 34, 50, 0.0f, RED, kFillModeWireFrame);
	}
	else if (bulletType_ == kBulletTypeDrill) {
		Novice::DrawBox(10, 590, 200, 30, 0.0f, WHITE, kFillModeSolid);
		Novice::DrawBox(12, 592, 196, 26, 0.0f, BLACK, kFillModeSolid);
		Novice::ScreenPrintf(20, 595, "Bullet Type: Drill");
		Novice::DrawBox(333, 585, 34, 50, 0.0f, RED, kFillModeWireFrame);
	}

	Novice::DrawEllipse(250, 600, 9, 9, 0.0f, WHITE, kFillModeWireFrame);
	Novice::ScreenPrintf(236, 615, "[1]");

	Novice::DrawEllipse(310, 600, 4, 5, 20.0f, WHITE, kFillModeWireFrame);
	Novice::DrawEllipse(290, 600, 4, 5, -20.0f, WHITE, kFillModeWireFrame);
	Novice::ScreenPrintf(286, 615, "[2]");

	Novice::DrawTriangle(350, 590, 340, 610, 360, 610, WHITE, kFillModeWireFrame);
	Novice::ScreenPrintf(336, 615, "[3]");
}

