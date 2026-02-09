#include "Player.h"
#include "Bullet.h"

#pragma once

class Enemy
{
public:	// メンバ関数
	/// <summary>
	/// コンストラクタ
	/// </summary>
	/// <param name="posX">X座標</param>
	/// <param name="posY">Y座標</param>
	/// <param name="speedX">移動速度X</param>
	/// <param name="speedY">移動速度Y</param>
	Enemy(int posX, int posY, int speedX, int speedY);

	int GetPosX() { return posX_; }
	int GetPosY() { return posY_; }
	int GetSpeedX() { return speedX_; }
	int GetSpeedY() { return speedY_; }
	int GetRadius() { return radius_; }

	void SetPosition(int x, int y);

	void SetSpeed(int x, int y);
	/// <summary>
	/// 更新
	/// </summary>
	void Update();

	/// <summary>
	/// 描画
	/// </summary>
	void Draw();

	// isHitY_のsetterを追加
	void SetIsHitY(bool isHitY) { isHitY_ = isHitY; }

public:	// メンバ関数・変数
	// 既存のpublicメンバ関数の後に追加
	bool isHitX_;
	bool isHitY_;
	bool isHit_;

	Player* player_;
	Bullet* bullet_;

private:	// メンバ変数
	// ↓この部分を削除またはコメントアウト
	 int posX_;
	 int posY_;
	 int speedX_;
	 int speedY_;
	 int radius_;
};

// collisionEnemy関数の宣言をヘッダファイルに追加
bool collisionEnemy(Enemy& a, Player* b, Bullet* c);

// collisionPlayer関数の宣言を修正
bool collisionPlayer(Player* player, Enemy* enemy);

