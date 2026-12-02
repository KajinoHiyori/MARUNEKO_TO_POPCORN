//==========================================
// 
// トウモロコシ処理[popcorn.h]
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
#include "field.h"
#include "popcorn.h"
#include "camera.h"
#include "wall.h"
#include "particle.h"
#include "debugproc.h"
#include "effect.h"
#include "block.h"

//=============================
// マクロ定義
//=============================
#define SIZE				(65.0f)	// モデルの基本サイズ
#define APPEAR_MOVE			(D3DXVECTOR3(-10.0f, 0.0f, 0.0f))	// 出現時の移動処理
#define APPEAR_POINT		(SIZE * 8.0f)	// 出現位置
#define POPCORNSET			("POPCORNSET")		// POPCORNSET
#define END_POPCORNSET		("END_POPCORNSET")	// END_POPCORNSET
#define MODELNAME			("MODELNAME")	// MODELNAME
#define SCALE				("SCALE")		// SCALE
#define POS					("POS")			// POS
#define TYPE				("TYPE")		// TYPE
#define POPCORNINFO			("POPCORNINFO")		// POPCORNINFO
#define END_POPCORNINFO		("END_POPCORNINFO")	// END_POPCORNINFO
#define NUMPOPCORN			("NUMPOPCORN")			// NUMPOPCORN

//=============================
// 静的メンバ変数宣言
//=============================
int CPopcorn::m_nNumAll = 0;
char CPopcorn::m_aModelName[MAX_POPCORN][MAX_STRING] = {};
float CPopcorn::m_aTypeScale[MAX_POPCORN] = {};

//=============================
// コンストラクタ
//=============================
CPopcorn::CPopcorn(CObject::PRIORITY priority): CObjectX(priority)
{
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_posDest = INIT_D3DVEC3;	// 目的地
	m_state = STATE_APEAR;		// ステート管理
	m_nStateCounter = 0;		// ステート管理カウンター
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CPopcorn::~CPopcorn()
{

}

//=============================
// トウモロコシ生成処理
//=============================
CPopcorn* CPopcorn::Create(D3DXVECTOR3 pos, int Type)
{
	CPopcorn* pPopcorn = NULL;

	if (pPopcorn == NULL)
	{
		pPopcorn = new CPopcorn;	// インスタンス生成
		
		if (pPopcorn != NULL)
		{ // インスタンス生成に成功
			// トウモロコシの初期化処理
			pPopcorn->Init(pos, Type);

			return pPopcorn;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CPopcorn::Init(D3DXVECTOR3 pos, int Type)
{
	D3DXVECTOR3 scl = INIT_D3DVEC3;
	scl.x = m_aTypeScale[Type];		// 拡大率
	scl.y = m_aTypeScale[Type];		// 拡大率
	scl.z = m_aTypeScale[Type];		// 拡大率

	// オブジェクトにタイプを指定
	CObjectX::Init(pos, INIT_D3DVEC3, &m_aModelName[Type][0], true, scl);
	CObjectX::SetType(CObject::TYPE_POPCORN);
	
	m_posOld = pos;	// モデルの1フレーム前の位置
	m_posDest.x = SIZE * m_nNumAll - APPEAR_POINT;
	m_posDest.y = POPCORN_HEIGHT;
	m_posDest.z = POPCORN_DEPTH;
	
	// 状態管理
	m_state = STATE_APEAR;
	m_move = APPEAR_MOVE;

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CPopcorn::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// Xオブジェクトの終了処理
	CObjectX::Uninit();
}

//=============================
// 更新処理
//=============================
void CPopcorn::Update(void)
{
	// 過去の情報を保存
	m_posOld = CObjectX::GetPosition();
	
	switch (CManager::GetMode())
	{
	//case CScene::MODE_TITLE:	// タイトル
	//
	//	break;
	//
	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:	// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	//case CScene::MODE_RESULT:	// リザルト
	//
	//	break;
	}
}

//=============================
// 描画処理
//=============================
void CPopcorn::Draw(void)
{
	// Xオブジェクトの描画処理
	CObjectX::Draw();
}

//=============================
// チュートリアル処理
//=============================
void CPopcorn::UpdateTutorial(void)
{
	// 移動処理
	Move();
}

//=============================
// ゲーム処理
//=============================
void CPopcorn::UpdateGame(void)
{
	// フィールド情報を取得
	CGame* pGame = static_cast<CGame*>(CManager::GetScene());

	if (static_cast<CGame*>(CManager::GetScene())->GetEnablePause() == true) return;

	// 移動処理
	Move();
}

//=============================
// 移動処理
//=============================
void CPopcorn::Move(void)
{
	if (m_state == STATE_NONE) return;

	D3DXVECTOR3 pos = CObjectX::GetPosition();

	pos += m_move;	// 移動処理
	if (pos.x <= m_posDest.x)
	{ // 目的地に到着
		pos.x = m_posDest.x;
		m_state = STATE_NONE;
	}

	CObjectX::SetPosition(pos);
}

//=============================
// トウモロコシ情報読み込み処理
//=============================
void CPopcorn::LoadPopcornInfo(const char* pFileName)
{
	// ファイル名のクリア
	for (int nPopcorn = 0; nPopcorn < MAX_POPCORN; nPopcorn++)
	{
		memset(&m_aModelName[nPopcorn][0], 0, MAX_STRING);
	}

	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	char aFileName[MAX_POPCORN][MAX_STRING];	// ローカルで文字列を格納[コピー]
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

		if (strstr(&aStringCopy[0], POPCORNINFO) != NULL)
		{ // POPCORNINFOを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], NUMPOPCORN) != NULL)
				{ // NUMPOPCORNを読み込んだ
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
				if (strstr(&aStringCopy[0], END_POPCORNINFO) != NULL && nType == nNumType)
				{ // END_POPCORNINFOを読み込んだ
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
void CPopcorn::LoadScripts(const char* pFileName)
{
	// トウモロコシ情報読み込み処理
	LoadPopcornInfo(pFileName);
}