//==========================================
// 
// トウモロコシ処理[corn.h]
// Author : Kajino Hiyori _Create2026/09/28~
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "input.h"
#include "manager.h"
#include "renderer.h"
#include "texture.h"
#include "scene.h"
#include "game.h"
#include "tutorial.h"
#include "field.h"
#include "corn.h"
#include "camera.h"
#include "wall.h"
#include "particle.h"
#include "debugproc.h"
#include "effect.h"
#include "block.h"
#include "machine.h"

//=============================
// マクロ定義
//=============================
#define SIZE				(10.0f)	// モデルの基本サイズ
#define FIELD_NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// フィールド情報
#define CORRECTION_ROT		(0.1f)				// 回転の減衰係数
#define CORRECTION_MOVE		(0.1f)				// 移動の減衰係数
#define NOT_JUMP			(1.35f)	// ジャンプの反転を停止
#define TRANSPOTATION		(10.0f)	// 運搬時の上昇値
#define APPEAR_JUMP			(D3DXVECTOR3(0.0f, 30.0f, 0.0f))	// 出現時の飛び跳ね処理
#define COLOR_SWITCH		(15)	// 点滅間隔
#define COLOR_SWITCH1		(10)	// 点滅間隔
#define APPEAR_TIME			(120)	// 出現時間
#define APPEAR_COLOR		(D3DXCOLOR(1.0f, 1.0f, 1.0f, 0.5f))	// 出現時の点滅色
#define BUMP_DELETE			(3.0f)	// 一定高度以上で削除
#define MARGINE				(0.1f)	// 余白
#define STARCOLOR_CHANGE	(0.05f)	// 色変更
#define DEFCOLOR			(2)			// デフォルト色の設定
#define FRAME	(60)	// 移動フレーム
#define CORNSET				("CORNSET")		// CORNSET
#define END_CORNSET			("END_CORNSET")	// END_CORNSET
#define MODELNAME			("MODELNAME")	// MODELNAME
#define SCALE				("SCALE")		// SCALE
#define POS					("POS")			// POS
#define TYPE				("TYPE")		// TYPE
#define CORNINFO			("CORNINFO")		// CORNINFO
#define END_CORNINFO		("END_CORNINFO")	// END_CORNINFO
#define NUMCORN				("NUMCORN")			// NUMCORN

//=============================
// 静的メンバ変数宣言
//=============================
int CCorn::m_nNumAll = 0;
char CCorn::m_aModelName[MAX_CORN][MAX_STRING] = {};
float CCorn::m_aTypeScale[MAX_CORN] = {};

//=============================
// コンストラクタ
//=============================
CCorn::CCorn(CObject::PRIORITY priority): CObjectX(priority)
{
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_bJump = false;			// ジャンプフラグ
	m_fSize = 0.0f;				// サイズ
	m_state = STATE_NONE;		// ステート管理
	m_nDestCounter = 0;			// 目的地へのカウンター
	m_nStateCounter = 0;		// ステート管理カウンター
	m_bColirChange = true;		// 色管理
	m_bTransportation = false;
	m_pShadow = NULL;
	m_colorChenger = ADDBLUE;
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CCorn::~CCorn()
{

}

//=============================
// トウモロコシ生成処理
//=============================
CCorn* CCorn::Create(D3DXVECTOR3 pos, int Type)
{
	CCorn* pCorn = NULL;

	if (pCorn == NULL)
	{
		pCorn = new CCorn;	// インスタンス生成
		
		if (pCorn != NULL)
		{ // インスタンス生成に成功
			// トウモロコシの初期化処理
			pCorn->Init(pos, Type);

			return pCorn;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CCorn::Init(D3DXVECTOR3 pos, int Type)
{
	D3DXVECTOR3 scl = INIT_D3DVEC3;
	scl.x = m_aTypeScale[Type];		// 拡大率
	scl.y = m_aTypeScale[Type];		// 拡大率
	scl.z = m_aTypeScale[Type];		// 拡大率

	// オブジェクトにタイプを指定
	CObjectX::Init(pos, INIT_D3DVEC3, &m_aModelName[Type][0], true, scl);
	CObjectX::SetType(CObject::TYPE_CORN);
	
	m_posOld = pos;	// モデルの1フレーム前の位置
	// サイズ情報取得
	m_fSize = scl.x * SIZE;

	// 状態管理
	m_state = STATE_APEAR;
	m_move = APPEAR_JUMP;

	// 影を用意
	m_pShadow = CShadow::Create(CShadow::TYPE_CIRCLE, pos, INIT_D3DVEC3, m_fSize, m_fSize);

	// 色変更時のランダム設定
	m_colorChenger = (COLORCHANGER)(rand() % (int)(COLORCHANGER_MAX));
	D3DXCOLOR col = COLOR_WHITE;
	col.r = (float)(rand() % DEFCOLOR);
	col.g = (float)(rand() % DEFCOLOR);
	col.b = (float)(rand() % DEFCOLOR);
	CObjectX::SetColor(CObjectX::COLORTYPE_CHANGE, col);

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CCorn::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// Xオブジェクトの終了処理
	CObjectX::Uninit();

	// 影の破棄
	m_pShadow = NULL;
}

//=============================
// 更新処理
//=============================
void CCorn::Update(void)
{
	// 過去の情報を保存
	m_posOld = CObjectX::GetPosition();
	CField* pField = NULL;
	CPlayer* pPlayer = NULL;
	
	switch (CManager::GetMode())
	{
	//case CScene::MODE_TITLE:	// タイトル
	//
	//	break;
	//
	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		pField = static_cast<CTutorial*>(CManager::GetScene())->GetField();
		pPlayer = static_cast<CTutorial*>(CManager::GetScene())->GetPlayer();
		break;

	case CScene::MODE_GAME:	// ゲーム
		// ゲーム処理
		UpdateGame();
		pField = static_cast<CGame*>(CManager::GetScene())->GetField();
		pPlayer = static_cast<CGame*>(CManager::GetScene())->GetPlayer();
		break;

	case CScene::MODE_RESULT:	// リザルト
		// リザルト処理
		UpdateResult();
		break;
	}

	m_pShadow->SetPosition(CObjectX::GetPosition(), CObjectX::GetRotation(), pField);
}

//=============================
// 描画処理
//=============================
void CCorn::Draw(void)
{
	// Xオブジェクトの描画処理
	CObjectX::Draw();
}

//=============================
// チュートリアル処理
//=============================
void CCorn::UpdateTutorial(void)
{
	// フィールド情報を取得
	CTutorial* pTutorial = static_cast<CTutorial*>(CManager::GetScene());

	CField* pField = pTutorial->GetField();
	m_posDest = pTutorial->GetMachine()->GetPosition();
	
	// 移動処理
	Move();

	// 地面との判定処理
	CollisionField(pField);

	// ブロックとの判定処理
	CollisionBlock();

	// ステート更新処理
	UpdateState();

	// モデルの色を変更
	UpdateColor();

	// 回転処理
	UpdateRotation();
}

//=============================
// ゲーム処理
//=============================
void CCorn::UpdateGame(void)
{
	// フィールド情報を取得
	CGame* pGame = static_cast<CGame*>(CManager::GetScene());

	if (static_cast<CGame*>(CManager::GetScene())->GetEnablePause() == true) return;

	CField* pField = pGame->GetField();
	m_posDest = pGame->GetMachine()->GetPosition();

	// 移動処理
	Move();

	// 地面との判定処理
	CollisionField(pField);

	// ブロックとの判定処理
	CollisionBlock();

	// ステート更新処理
	UpdateState();

	// モデルの色を変更
	UpdateColor();

	// 回転処理
	UpdateRotation();
}

//=============================
// リザルト処理
//=============================
void CCorn::UpdateResult(void)
{
	// ステート更新処理
	UpdateState();

	// モデルの色を変更
	UpdateColor();
}

//=============================
// メッシュフィールドとの判定
//=============================
void CCorn::CollisionField(CField* pField)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();
	float fHeight = pField->GetHeight(D3DXVECTOR3(pos.x, pos.y + CObjectX::GetVtxMin().y * CObjectX::GetScale().y, pos.z));
	
	if (pos.y + CObjectX::GetVtxMin().y * CObjectX::GetScale().y <= fHeight)
	{ // 地面に埋まった場合
		pos.y = fHeight - CObjectX::GetVtxMin().y * CObjectX::GetScale().y;

		if (m_move.y >= -NOT_JUMP && m_move.y <= NOT_JUMP)
		{
			m_bJump = false;
			m_move.y = 0.0f;
		}
		else
		{
			m_move.y *= -1.0f;	// 地面に跳ね返る
		}
	}

	// フィールド上で行動範囲を制限[X]
	if (pField->GetPosition().x - pField->GetWidth() >= pos.x - m_fSize)
	{
		pos.x = pField->GetPosition().x - pField->GetWidth() + m_fSize;
	}
	else if (pField->GetPosition().x + pField->GetWidth() <= pos.x + m_fSize)
	{
		pos.x = pField->GetPosition().x + pField->GetWidth() - m_fSize;
	}
	// フィールド上で行動範囲を制限[Z]
	if (pField->GetPosition().z - pField->GetDepth() >= pos.z - m_fSize)
	{
		pos.z = pField->GetPosition().z - pField->GetDepth() + m_fSize;
	}
	else if (pField->GetPosition().z + pField->GetDepth() <= pos.z + m_fSize)
	{
		pos.z = pField->GetPosition().z + pField->GetDepth() - m_fSize;
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// ブロックとの判定
//=============================
void CCorn::CollisionBlock(void)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_BLOCK)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// アイテムの場合
			CBlock* pBlock = static_cast<CBlock*>(pObject);

			// 当たり判定処理を実行
			pBlock->Collision(&pos, m_posOld, m_fSize, m_fSize, MARGINE);

			pObject = pObjectNext;	// NULL判定を行う
		}
	}

	CObjectX::SetPosition(pos);
}

//=============================
// ステート更新処理
//=============================
void CCorn::UpdateState(void)
{
	if (m_state == STATE_NONE) return;

	switch (m_state)
	{
	case STATE_APEAR:	// 出現状態
		m_nStateCounter++;
		m_bColirChange = false;

		if (m_nStateCounter >= APPEAR_TIME && CManager::GetMode() == CScene::MODE_GAME)
		{
			m_state = STATE_NONE;
		}
		break;

	case STATE_DAMAGENONE:	// ダメージ待機
		m_nStateCounter++;
		if (m_nStateCounter % COLOR_SWITCH1 == 0)
		{
			m_bColirChange = m_bColirChange ^ 1;	// フラグ切り替え
		}
		break;

	case STATE_DAMAGE:	// ダメージ
		m_nStateCounter++;
		if (m_nStateCounter % COLOR_SWITCH == 0)
		{
			m_bColirChange = m_bColirChange ^ 1;	// フラグ切り替え
		}

		if (m_nStateCounter >= APPEAR_TIME)
		{
			m_state = STATE_DAMAGENONE;
		}

		break;
	}
}
//=============================
// 色更新処理
//=============================
void CCorn::UpdateColor(void)
{
	if (m_state == STATE_NONE || m_bColirChange == true)
	{ // 通常色
		CObjectX::SetColor(CObjectX::COLORTYPE_CHANGE, COLOR_YELLOW);
		return;
	}

	switch (m_state)
	{
	case STATE_APEAR:	// 出現状態
		// 色の自動変更
		ColorChanger();
		break;

	default:	// ダメージ状態
		CObjectX::SetColor(CObjectX::COLORTYPE_CHANGE, COLOR_RED);
		break;
	}
}

//=============================
// 移動処理
//=============================
void CCorn::Move(void)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// カメラ取得
	CCamera* pCamera = CManager::GetCamera();
	D3DXVECTOR3 rotCamera = pCamera->GetRotation();

	// 重力
	if (m_bTransportation == false)
	{
		m_move.y -= GRAVITY;
		// 移動量の更新
		m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;
		// 位置の更新
		pos += m_move;
	}
	else
	{
		m_nDestCounter++;
		float fRate = (float)m_nDestCounter / (float)FRAME;
		float fDiffX = m_posDest.x - pos.x;
		pos.x = pos.x + fDiffX * fRate;
		float fDiffY = m_posDest.y - pos.y;
		pos.y = pos.y + fDiffY * fRate;
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// 色を自動変更
//=============================
void CCorn::ColorChanger(void)
{
	D3DXCOLOR col = CObjectX::GetColor();

	switch (m_colorChenger)
	{
	case ADDBLUE:	// B++
		col.b += STARCOLOR_CHANGE;		// Bを加算
		if (col.b >= 1.0f)
		{
			m_colorChenger = DISRED;
		}
		break;

	case DISRED:	// R--
		col.r -= STARCOLOR_CHANGE;	// Rを減算
		if (col.r <= 0.0f)
		{
			m_colorChenger = ADDGREEN;
		}
		break;

	case ADDGREEN:	// G++
		col.g += STARCOLOR_CHANGE;		// Gを加算
		if (col.g >= 1.0f)
		{
			m_colorChenger = DISBLUE;
		}
		break;

	case DISBLUE:	// B--
		col.b -= STARCOLOR_CHANGE;	// Bを減算
		if (col.b <= 0.0f)
		{
			m_colorChenger = ADDRED;
		}
		break;

	case ADDRED:	// R++
		col.r += STARCOLOR_CHANGE;		// Rを加算
		if (col.r >= 1.0f)
		{
			m_colorChenger = DISGREEN;
		}
		break;

	case DISGREEN:	// G--
		col.g -= STARCOLOR_CHANGE;	// Gを減算
		if (col.g <= 0.0f)
		{
			m_colorChenger = ADDBLUE;
		}
		break;
	}
	CObjectX::SetColor(CObjectX::COLORTYPE_CHANGE, col);
}

//=============================
// 回転処理
//=============================
void CCorn::UpdateRotation(void)
{
	D3DXVECTOR3 rot = CObjectX::GetRotation();
	rot.y += 0.05f;
	CObjectX::SetRotation(rot);
}

//=============================
// トウモロコシ情報読み込み処理
//=============================
void CCorn::LoadCornInfo(const char* pFileName)
{
	// ファイル名のクリア
	for (int nCorn = 0; nCorn < MAX_CORN; nCorn++)
	{
		memset(&m_aModelName[nCorn][0], 0, MAX_STRING);
	}

	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	char aFileName[MAX_CORN][MAX_STRING];	// ローカルで文字列を格納[コピー]
	memset(&aFileName[0], 0, sizeof aFileName);
	D3DXVECTOR3 pos;	// 位置
	int nType = 0;	// 種類
	int nNumType = 0;

	// ファイルを開く
	FILE* pFile = fopen(pFileName, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return;
	}

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], CORNINFO) != NULL)
		{ // CORNINFOを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], NUMCORN) != NULL)
				{ // NUMCORNを読み込んだ
					nNumType = pLoadScripts->LoadInt(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], MODELNAME) != NULL)
				{ // MODELNAMEを読み込んだ
					pLoadScripts->LoadFileName(&aStringCopy[0]);
					memcpy(&aFileName[nType][0], &aStringCopy[0], sizeof aStringCopy);
					for (int nChar = 0; nChar < sizeof aStringCopy; nChar++)
					{
						m_aModelName[nType][nChar] = aFileName[nType][nChar];
					}
				}
				if (strstr(&aStringCopy[0], SCALE) != NULL)
				{ // SCALEを読み込んだ
					m_aTypeScale[nType] = pLoadScripts->LoadFloat(&aStringCopy[0]);
					nType++;
				}
				if (strstr(&aStringCopy[0], END_CORNINFO) != NULL && nType == nNumType)
				{ // END_CORNINFOを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// スクリプト破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);
}

//=============================
// 情報読み込み処理
//=============================
void CCorn::LoadScripts(const char* pFileName)
{
	// トウモロコシ情報読み込み処理
	LoadCornInfo(pFileName);
}