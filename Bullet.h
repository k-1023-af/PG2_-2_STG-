#pragma once
#include "Novice.h"

enum BulletType {
	kBulletTypeRapid,
	kBulletTypeSpread,
	kBulletTypeDrill,
	kBulletTypeEnemy,
};

class Bullet {
public:
	float posX_;
	float posX2_;
	float posY_;
	int speed_;
	float radius_;
	float drillLength_;
	bool isShot_;
	bool isActive_;

	BulletType bulletType_; // BulletTypeのメンバ変数を追加
	float bulletRotateX_;   // ← 追加

	Bullet();
	~Bullet();

	void Update(char* keys);

	void Draw();
};