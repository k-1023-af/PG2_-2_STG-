#include <Novice.h>
#include "Player.h"
#include "Enemy.h"
#include "Scene.h"
#include "Bullet.h"
#include <math.h>

const char kWindowTitle[] = "GC1B_06_ファルコン_エブラハム";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeight);

	TileSet* tileSet = new TileSet();

	tileSet->Initialize();

	Player* player = new Player();

	Enemy* enemyA = new Enemy(100, 300, 4, 0);
	Enemy* enemyB = new Enemy(300, 300, -4, 0);
	Enemy* enemyC = new Enemy(200, 400, 0, 0);
	

	int hp = 3;

	float theta_ = 0.0f;
	float M_PI_ = 3.14159265358979323846f;

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};


	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///
		
		//player->bullet_->bulletRotateX_ = theta_ + (1.0f / (4.0f * M_PI_));
		theta_ += (1.0f / (4.0f * M_PI_));

		player->bullet_->bulletRotateX_ = (30 * cosf(8 * theta_) - (30 * sinf(8 * theta_)));
		player->bullet_->drillLength_ = (30 * cosf(2 * theta_) + (30 * sinf(2 * theta_))) * 2;
		
		player->Update(keys, preKeys);
		collisionPlayer(player, enemyA);
		if (player->isHit_) {
			hp--;
		}
		collisionPlayer(player, enemyB);

		if (player->isHit_) {
			hp--;
		}

		collisionEnemy(*enemyA, player, player->bullet_);
		if (enemyA->isHit_) {
			enemyA->SetPosition(100, 100);
		}

		collisionEnemy(*enemyB, player, player->bullet_);

		if (enemyB->isHit_) {
			enemyB->SetPosition(100, 100);
		}
		collisionEnemy(*enemyC, player, player->bullet_);
		if (enemyC->isHit_) {
			hp++;
		}

		enemyA->Update();
		enemyB->Update();
		enemyC->Update();

		// エネミー同士の当たり判定処理
		int distX = enemyA->GetPosX() - enemyB->GetPosX();
		int distY = enemyA->GetPosY() - enemyB->GetPosY();
		int dist = (distX * distX) + (distY * distY);
		int radius = enemyA->GetRadius() + enemyB->GetRadius();
		if (dist <= radius * radius) {
			enemyA->SetSpeed(-1, 4);
			enemyB->SetSpeed(-1, 3);
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		
		enemyA->Draw();
		enemyB->Draw();
		enemyC->Draw();

		player->Draw();

		tileSet->Draw();

		//player->bullet_->Draw();
		

		/*Novice::DrawEllipse(
			(int)player->posX_ - (int)player->bullet_->bulletRotateX_, 
			kWindowHeight - (int)player->posY_ - (int)player->bullet_->radius_ * 24 - (int)player->bullet_->drillLength_, 
			9, 9, 0.0f, BLUE, kFillModeSolid);
		Novice::DrawEllipse(
			(int)player->posX_ + (int)player->bullet_->bulletRotateX_,
			kWindowHeight - (int)player->posY_ - (int)player->bullet_->radius_ * 24 - (int)player->bullet_->drillLength_,
			9, 9, 0.0f, BLUE, kFillModeSolid);
		Novice::DrawEllipse(
			(int)player->posX_ - (int)player->bullet_->bulletRotateX_,
			kWindowHeight - (int)player->posY_ - (int)player->bullet_->radius_,
			9, 9, 0.0f, BLUE, kFillModeSolid);
		Novice::DrawEllipse(
			(int)player->posX_ + (int)player->bullet_->bulletRotateX_,
			kWindowHeight - (int)player->posY_ - (int)player->bullet_->radius_,
			9, 9, 0.0f, BLUE, kFillModeSolid);

		Novice::DrawEllipse(
			(int)player->bullet_->posX_,
			kWindowHeight - (int)player->bullet_->posY_,
			(int)player->bullet_->radius_,
			(int)player->bullet_->radius_,
			0.0f,
			GREEN,
			kFillModeSolid);*/

		//Novice::DrawBox(0, 660, kWindowWidth, 60, 0.0f, BLACK, kFillModeSolid);
		Novice::ScreenPrintf(300, 660, "kBulletType : %d", player->bullet_->bulletType_ + 1);

		Novice::ScreenPrintf(0, 0, "isScaling on : %d", player->isScaling_);
		Novice::ScreenPrintf(0, 40, "isGround  on : %d", player->isGround_);

		Novice::ScreenPrintf(0, 20, "Player isHit : %d", player->isHit_);

		Novice::ScreenPrintf(0, 60, "EnemyA isHit : %d", enemyA->isHit_);

		Novice::ScreenPrintf(0, 80, "EnemyB isHit : %d", enemyB->isHit_);

		Novice::ScreenPrintf(0, 100, "HP : %d", hp);

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}
	delete player;

	delete enemyA;
	delete enemyB;
	delete enemyC;

	delete tileSet;

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
