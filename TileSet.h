#pragma once
#include "Scene.h"
#include <Novice.h>

class TileSet
{
public:
	TileSet();
	~TileSet();

	void Initialize();

	void Draw() const;

	//void Draw(TileSet t, int row, int col);

	
	int tileID_;
	int size_;               // タイルの１辺の長さ
	//int drawStartY_ = 0;         // 描画開始X座標（タイル単位）
	//int drawEndY_ = kTotalRow;   // 描画終了X座標（タイル単位）
	float posX_;
	float posY_;
	float radius_;
	bool isHitX_;
	bool isHitY_;
	bool isHit_;

	bool isActive;
};
