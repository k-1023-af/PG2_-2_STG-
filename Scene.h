#pragma once
#include "Player.h"
#include "Scene.h"
#include "TileSet.h"

const int kWindowWidth = 480;
const int kWindowHeight = 640;

const int kMapRow = 20; // マップ１枚分の行の数
const int kMapCol = 15; // マップ１枚分の列の数

const int kTotalRow = kMapRow * 4; // マップ全体の行の数
const int kTotalCol = kMapCol * 1; // マップ全体の列の数

const int kTileSize = 32; // タイルの１辺の長さ

static int mapData[kTotalRow][kTotalCol];



struct Vector2 {
	float x;
	float y;
};

enum SceneID
{
	kSceneIDTitle,
	kSceneIDStage1,
	kSceneIDResult,
};

class Scene
{
private:
	//Player* player_ = nullptr;
	//TileSet* tileMap_ = nullptr;
public:

	Scene();

	~Scene();
	void SceneChange(char* keys, char* preKeys);
	void Initialize();
	void Update();
	void Draw();
};