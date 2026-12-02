//========================================================
// 
// 回収マシン処理[rightplayer.cpp]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "machine.h"
#include "camera.h"
#include "input.h"
#include "color.h"
#include "debugproc.h"
#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "ObjectX.h"
#include "field.h"
#include "scene.h"
#include "game.h"
#include "ranking.h"
#include "particle.h"
#include "corn.h"
#include "popcornmanager.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define RIGHT_UP			(D3DXVECTOR3(475.0f, 400.0f, 0.0f))					// 右上
#define RIGHT_DOWN			(D3DXVECTOR3(RIGHT_UP.x, 200.0f, 0.0f))				// 右下
#define LEFT_DOWN			(D3DXVECTOR3(-RIGHT_DOWN.x, RIGHT_DOWN.y, 0.0f))	// 左下
#define LEFT_UP				(D3DXVECTOR3(LEFT_DOWN.x, RIGHT_UP.y, 0.0f))		// 左上
#define MOVE				(D3DXVECTOR3(-5.0f, 0.0f, 0.0f))		// 移動量
#define NUM_POS				(D3DXVECTOR3(-NUMBER_SIZE, NUMBER_SIZE * 0.5f, -510.0f))	// 数字の生成位置
#define CORRECTION_MOVE		(0.1f)	// 移動の減衰係数
#define JUMP				(5.0f)	// ジャンプ高度
#define PARTICLE_LIFE		(20)	// パーティクル寿命
#define EXPLOSION_DAMAGE	(360)	// 爆発によるダメージ
#define NOT_JUMP			(0.1f)	// ジャンプ停止
#define CREATE_POPCORN		(50)	// ポップコーン生成数
#define NUMBER_SIZE			(30.0f)	// 数字のサイズ
#define CORN				(1)		// 回収したコーン数

#define TIME_WAIT	(1)	// 待機時間
#define TIME_DOWN	(100)	// 降下時間
#define TIME_UP		(100)	// 上昇時間
#define TIME_RIGHT	(100)	// 右移動時間
#define TIME_LEFT	(150)	// 左移動時間

//=============================
// 静的メンバ変数宣言
//=============================
const char* CMachine::m_pFileName = "data\\MODEL\\machine000.x";	// マシン
int CMachine::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CMachine::CMachine(CObject::PRIORITY priority) : CObjectX(priority)
{
	// 値のクリア
	m_move = INIT_D3DVEC3;	// 移動量
	m_state = STATE_WAIT;	// ステート管理
	m_fWidth = 0.0f;		// 幅
	m_fDepth = 0.0f;		// 奥行き
	m_posDest = INIT_D3DVEC3;	// 目的地
	memset(&m_aPoint[0], 0, sizeof m_aPoint);	// 各地点のポイント
	m_nTime = 0;
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CMachine::~CMachine()
{

}

//=============================
// 回収マシン生成処理
//=============================
CMachine* CMachine::Create(void)
{
	CMachine* pMachine = NULL;	// オブジェクトへのポインタを用意
	if (pMachine == NULL)
	{ // NULLが設定できている場合
		pMachine = new CMachine;
		if (pMachine != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pMachine->Init();

			return pMachine;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CMachine::Init(void)
{
	// モデルを用意
	CObjectX::Init(RIGHT_UP, INIT_D3DVEC3, m_pFileName);
	// 種類設定
	SetType(TYPE_MACHINE);
	D3DXVECTOR3 vtxMin = CObjectX::GetVtxMin();	// 最小値
	D3DXVECTOR3 vtxMax = CObjectX::GetVtxMax();	// 最大値
	m_fWidth = vtxMax.x - vtxMin.x;	// 横幅
	m_fDepth = vtxMax.z - vtxMin.z;	// 奥行き
	m_move = MOVE;	// 移動量
	m_aPoint[STATE_DOWN] = RIGHT_DOWN;
	m_aPoint[STATE_LEFT] = LEFT_DOWN;
	m_aPoint[STATE_UP] = LEFT_UP;
	m_aPoint[STATE_RIGHT] = RIGHT_UP;
	m_nTime = TIME_WAIT;
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CMachine::Uninit(void)
{
	// オブジェクト破棄
	CObjectX::Uninit();
	m_nNumAll--;
}

//=============================
// 更新処理
//=============================
void CMachine::Update(void)
{
	// シーン情報を取得
	CScene::MODE mode = CManager::GetMode();

	// シーンごとに処理を分割
	switch (mode)
	{
	//case CScene::MODE_TITLE:	// タイトル
	//
	//	break;
	//
	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:		// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	//case CScene::MODE_RESULT:	// リザルト
	//
	//	break;
	//
	//case CScene::MODE_RANKING:	// ランキング
	//	break;
	//
	//case CScene::MODE_CREDIT:	// クレジット
	//	break;
	}
}

//=============================
// 描画処理
//=============================
void CMachine::Draw(void)
{
	// 回収マシンの描画
	CObjectX::Draw();

	// マトリックスを取得
	D3DXMATRIX mtxParent = CObjectX::GetMtxWorld();
}

//=============================
// 他のオブジェクトとの当たり判定
//=============================
void CMachine::CollisionCorn(void)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();	// 位置取得
	CPopCornManager* pPopcornManager = CManager::GetPopcornManager();

	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() == CObject::TYPE_CORN)
			{ // トウモロコシの場合
				CCorn* pCorn = static_cast<CCorn*>(pObject);
				// トウモロコシの位置とサイズに応じて処理を行う
				D3DXVECTOR3 posCorn = pCorn->GetPosition();
			
				if (pos.x - m_fWidth <= posCorn.x && pos.x + m_fWidth >= posCorn.x)	// X軸判定
				{ // 運搬状態に設定
					pCorn->SetTransportation(true);
				}
				
				if (pos.y + CObjectX::GetVtxMin().y <= posCorn.y && pCorn->GetTransportation() == true) // Y軸判定&&運搬中
				{ // ステートに応じて取得数を変化
					switch (pCorn->GetState())
					{
					case CCorn::STATE_APEAR:	// 出現
						pPopcornManager->AddFreshCorn(CORN);
						break;

					case CCorn::STATE_NONE:	// 傷ナシ
						pPopcornManager->AddNormalCorn(CORN);
						break;

					default:	// ダメージ
						pPopcornManager->AddDamageCorn(CORN);
						break;
					}

					pCorn->Release();
				}
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
}

//=============================
// チュートリアル処理
//=============================
void CMachine::UpdateTutorial(void)
{
	// ステート管理
	StateManager();
}

//=============================
// ゲーム処理
//=============================
void CMachine::UpdateGame(void)
{
	if (static_cast<CGame*>(CManager::GetScene())->GetEnablePause() == true) return;
	
	// ステート管理
	StateManager();
}

//=============================
// ステート管理
//=============================
void CMachine::StateManager(void)
{
	m_nStateCounter++;	// ステートを加算

	switch (m_state)
	{
	case STATE_WAIT:	// 待機処理
		UpdateStateWait();
		return;
		break;

	case STATE_DOWN:	// 降下処理
		UpdateStateDown();
		break;

	case STATE_LEFT:	// 左に移動中の処理
		UpdateStateLeft();
		break;

	case STATE_UP:	// 上昇処理
		UpdateStateUp();
		break;

	case STATE_RIGHT:	// 右に移動中の処理
		UpdateStateRight();
		break;
	}

	// 移動処理
	Move();
}


//=============================
// STATE_WAIT処理
//=============================
void CMachine::UpdateStateWait(void)
{
	if (m_nStateCounter < m_nTime) return;
	// 一定時間経過で設定
	m_nStateCounter = 0;
	m_state = STATE_DOWN;
	m_nTime = TIME_DOWN;
	m_posDest = m_aPoint[STATE_DOWN];
}

//=============================
// STATE_DOWN処理
//=============================
void CMachine::UpdateStateDown(void)
{
	if (m_nStateCounter < m_nTime) return;
	// 一定時間経過で設定
	m_nStateCounter = 0;
	m_state = STATE_LEFT;
	m_nTime = TIME_LEFT;
	m_posDest = m_aPoint[STATE_LEFT];
	CManager::GetSound()->Play(CSound::SE_MACHINEMOVE);
}

//=============================
// STATE_LEFT処理
//=============================
void CMachine::UpdateStateLeft(void)
{
	// トウモロコシとの判定
	CollisionCorn();

	if (m_nStateCounter < m_nTime) return;
	// 一定時間経過で設定
	m_nStateCounter = 0;
	m_state = STATE_UP;
	m_nTime = TIME_UP;
	m_posDest = m_aPoint[STATE_UP];

	if (CManager::GetMode() != CScene::MODE_GAME) return;
	if (static_cast<CGame*>(CManager::GetScene())->GetState() == CGame::STATE_CLEAR)
	{
		static_cast<CGame*>(CManager::GetScene())->SetState(CGame::STATE_END);
	}
}

//=============================
// STATE_UP処理
//=============================
void CMachine::UpdateStateUp(void)
{
	if (m_nStateCounter < m_nTime) return;
	// 一定時間経過で設定
	m_nStateCounter = 0;
	m_state = STATE_RIGHT;
	m_nTime = TIME_RIGHT;
	m_posDest = m_aPoint[STATE_RIGHT];	
}

//=============================
// STATE_RIGHT処理
//=============================
void CMachine::UpdateStateRight(void)
{
	if (m_nStateCounter < m_nTime) return;
	// 一定時間経過で設定
	m_nStateCounter = 0;
	m_state = STATE_WAIT;
	m_nTime = TIME_WAIT;
}

//=============================
// 移動処理
//=============================
void CMachine::Move(void)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	float fRate = (float)m_nStateCounter / (float)m_nTime;
	float fDiff = m_posDest.x - pos.x;
	pos.x = pos.x + fDiff * fRate;
	fDiff = m_posDest.y - pos.y;
	pos.y = pos.y + fDiff * fRate;

	CObjectX::SetPosition(pos);
}

