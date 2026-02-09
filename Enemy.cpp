#include "Enemy.h"
#include <Novice.h>
#include "Scene.h"
#include "Player.h"
#include "bullet.h"
#include <algorithm> // 追加

bool collisionEnemy(Enemy& a, Player* b, Bullet* c) {
	Vector2 a1 = { (float)a.GetPosX() - (float)a.GetRadius(),  (float)a.GetPosY() - (float)a.GetRadius() };
	Vector2 a2 = { (float)a.GetPosX() + (float)a.GetRadius(),  (float)a.GetPosY() + (float)a.GetRadius() };
	Vector2 b1 = { b->posX_ - b->radius_, b->posY_ - b->radius_ };
	Vector2 b2 = { b->posX_ + b->radius_, b->posY_ + b->radius_ };
	Vector2 c1 = { c->posX_ - c->radius_, c->posY_ - c->radius_ };
	Vector2 c2 = { c->posX_ + c->radius_, c->posY_ + c->radius_ };
	Vector2 c3 = { c->posX2_ - c->radius_, c->posY_ - c->radius_ };
	Vector2 c4 = { c->posX2_ + c->radius_, c->posY_ + c->radius_ };
	
	
	Vector2 d1 = { c->posX_ - c->bulletRotateX_, b->posY_ - c->radius_ };
	Vector2 d2 = { c->posX_ + c->bulletRotateX_, b->posY_ + c->radius_ * 24 + c->drillLength_ };

	a.isHitX_ = false;
	a.isHitY_ = false;
	a.isHit_ = false;

	if (a2.x >= b1.x && a1.x <= b2.x && b->isGround_) {
		a.isHitX_ = true;
	}
	if (a2.y >= b1.y && a1.y <= b2.y && b->isGround_) {
		a.isHitY_ = true;
	}
	if (a.isHitX_ && a.isHitY_ && b->isGround_) {
		a.isHit_ = true;
		return true;
	}
	
	if (c->bulletType_ == kBulletTypeRapid) {
		if (a2.x >= c1.x && a1.x <= c2.x && c->isShot_) {
			a.isHitX_ = true;
		}
		if (a2.y >= c1.y && a1.y <= c2.y && c->isShot_) {
			a.isHitY_ = true;
		}
		if (a.isHitX_ && a.isHitY_ && c->isShot_) {
			a.isHit_ = true;
			return true;
		}
	}

	if (c->bulletType_ == kBulletTypeSpread) {

		if (a2.x >= c1.x && a1.x <= c2.x && c->isShot_ &&
			a2.y >= c1.y && a1.y <= c2.y) {
			a.isHitX_ = true;
			a.isHitY_ = true;
			a.isHit_ = true;
			return true;
		}
		if (a2.x >= c3.x && a1.x <= c4.x && c->isShot_ &&
			a2.y >= c3.y && a1.y <= c4.y) {
			a.isHitX_ = true;
			a.isHitY_ = true;
			a.isHit_ = true;
			return true;
		}
	}

	if (c->bulletType_ == kBulletTypeDrill) {
		if (a2.x >= d1.x && a1.x <= d2.x && c->isActive_ &&
			a2.y >= d1.y && a1.y <= d2.y) {
			a.isHitX_ = true;
			a.isHitY_ = true;
			a.isHit_ = true;
			return true;
		}
	}

	return false;
}

Enemy::Enemy(int posX, int posY, int speedX, int speedY) {
	posX_ = posX;
	posY_ = posY;
	speedX_ = speedX;
	speedY_ = speedY;
	radius_ = 8;
	isHitX_ = false;
	isHitY_ = false;
	isHit_ = false;
}

void Enemy::SetPosition(int x, int y) {
	posX_ = x;
	posY_ = y;
}

void Enemy::SetSpeed(int x, int y) {
	speedX_ *= x;
	speedY_ = y;
}

void Enemy::Update() {
	posX_ += speedX_;
	posY_ += speedY_;

	if (posX_ - radius_ <= 0 || posX_ + radius_ >= kWindowWidth) {
		speedX_ *= -1;
	}
	if (posY_ - radius_ <= 0 || posY_ + radius_ >= kWindowHeight) {
		speedY_ *= -1;
	}
}

void Enemy::Draw() {
	Novice::DrawEllipse(posX_, kWindowHeight - posY_, radius_, radius_, 0.0f, RED, kFillModeSolid);


}
