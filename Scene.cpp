#include "Scene.h"
#include "Novice.h"
#include "TileSet.h"

Scene::Scene()
{
   //player_ = new Player();
   //tileMap_ = new TileSet();
}

Scene::~Scene()
{
    //delete player_;
    //delete tileMap_;
	
}

void Scene::SceneChange(char* keys, char* preKeys)
{
	SceneID currentScene = kSceneIDTitle;

	switch (currentScene) {
	case kSceneIDTitle:
		if (keys[DIK_RETURN] && !preKeys[DIK_RETURN]) {
			currentScene = kSceneIDStage1;
		}
		break;
	case kSceneIDStage1:
		if (keys[DIK_RETURN] && !preKeys[DIK_RETURN]) {
			currentScene = kSceneIDResult;
		}
		break;
	case kSceneIDResult:
		if (keys[DIK_RETURN] && !preKeys[DIK_RETURN]) {
			currentScene = kSceneIDTitle;
		}
		break;
	}
}

void Scene::Initialize()
{
   //tileMap_->Initialize();

	//tileMap_->drawStartY_ = 0;
	//tileMap_->drawEndY_ = kTotalRow;
}

void Scene::Update()
{
    //player_->Update();
}

void Scene::Draw()
{
	//int startRow = tileMap_->drawStartY_;
	//int endRow = tileMap_->drawEndY_;
   //for (int row = 0; row < kMapRow; row++) {
   //    for (int col = 0; col < kMapCol; col++) {
   //        tileMap_->Draw(tileMap_, row, col);
   //    }
   //}
}
