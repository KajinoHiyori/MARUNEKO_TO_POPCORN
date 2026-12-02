//==========================================
// 
// トウモロコシの茎処理[stem.h]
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
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "field.h"
#include "block.h"
#include "stem.h"
#include "corn.h"
#include "camera.h"
#include "wall.h"
#include "particle.h"
#include "debugproc.h"
#include "effect.h"
#include "player.h"
#include "particle.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define SIZE				(10.0f)	// モデルの基本サイズ
#define FIELD_NORMAL		(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// フィールド情報
#define CORRECTION_ROT		(0.1f)				// 回転の減衰係数
#define CORRECTION_MOVE		(0.1f)				// 移動の減衰係数
#define NOT_JUMP			(1.35f)	// ジャンプの反転を停止
#define MARGINE				(0.1f)	// 空白
#define AREA_WIDTH			(3)			// 茎生成エリアの分割数[横]
#define AREA_DEPTH			(AREA_WIDTH)	// 茎生成エリアの分割数[奥]
#define MIN_NUMSTEM			(30)			// 1エリア当たりのランダム配置数最小値
#define RAND_STEM			(50)			// ランダムで配置する個数
#define AREA_START			(430.0f)		// エリアサイズ開始位置
#define AREA_SIZE			(AREA_START * 2.0f / AREA_WIDTH)	// エリアサイズ
#define APPEAR_Y			(-200.0f)		// 茎生成位置
#define SWAY_RAND			(1000)	// 揺れのランダム値
#define SWAY_NORMALIZE		(0.001)	// 揺れの正規化
#define SWAY_ROT			(0.2f)	// 揺れる間隔を管理
#define SWAY_ADD			(0.01f)	// 揺れ幅管理
#define GROWING_UP			(1.0f)	// 成長速度
#define SCALE_RAND			(350)	// スケールランダム値
#define SCALE_NORMALIZE		(0.01)	// スケール正規化
#define SCALE_MIN			(1.0f)	// スケール最小値
#define PARTICLE_INTERVAL	(40)	// パーティクル生成間隔[50を切るとFPSが持たない]
#define COLL_SIZE			(30.0f)		// プレイヤーとの当たり判定
#define PARTICLE_LIFE		(10)	// パーティクル生成時間
#define TUTORIAL_RAND		(10)	// チュートリアルランダム値
#define TUTORIAL_MIN		(3)		// チュートリアル最小値
#define STEMSET				("STEMSET")		// STEMSET
#define END_STEMSET			("END_STEMSET")	// END_STEMSET
#define NUMLINE				("NUMLINE")	// NUMLINE
#define STEMINFO			("STEMINFO")		// STEMINFO
#define END_STEMINFO		("END_STEMINFO")	// END_STEMINFO
#define NUMSTEM				("NUMSTEM")			// NUMSTEM
#define MODELNAME			("MODELNAME")		// MODELNAME
#define SCALE				("SCALE")			// SCALE
#define NUMLINE				("NUMLINE")	// NUMLINE
#define SPACE				("SPACE")	// SPACE

//=============================
// 静的メンバ変数宣言
//=============================
int CStem::m_nNumAll = 0;
char CStem::m_aModelName[MAX_STEM][MAX_STRING] = {};
float CStem::m_aTypeScale[MAX_STEM] = {};
int CStem::m_nLine = 0;
#ifndef ENABLE_FILEX
CStem::MODELINFO CStem::m_modelInfo = {};
#endif

//=============================
// コンストラクタ
//=============================
CStem::CStem(CObject::PRIORITY priority): CObjectX(priority)
{
	m_posOld = INIT_D3DVEC3;	// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;		// モデルの移動量
	m_rotDef = INIT_D3DVEC3;	// 設定時の初期値
	m_rotDest = INIT_D3DVEC3;	// 目的の角度
	m_fSize = 0.0f;				// サイズ
	m_fSwayCounter = 0.0f;		// そよぐ間隔を管理
	m_nSway = -1;			// そよぎ状態を管理
	m_state = STATE_APPEAR;	// ステート管理
	m_nStateCounter = 0;	// ステートカウンター
	m_bLand = false;
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CStem::~CStem()
{

}

//=============================
// トウモロコシの茎生成処理
//=============================
CStem* CStem::Create(D3DXVECTOR3 pos, D3DXVECTOR3 scale, int Type)
{
	CStem* pStem = NULL;

	if (pStem == NULL)
	{
		pStem = new CStem;	// インスタンス生成
		
		if (pStem != NULL)
		{ // インスタンス生成に成功
			// トウモロコシの茎の初期化処理
			pStem->Init(pos, scale, Type);

			return pStem;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CStem::Init(D3DXVECTOR3 pos, D3DXVECTOR3 scale, int Type)
{
	D3DXVECTOR3 scl = scale;

	D3DXVECTOR3 rot = INIT_D3DVEC3;
	rot.y = RAND_ROT;
	m_rotDef = rot;	// デフォルトの値を格納

	m_fSwayCounter = ((float)(rand() % SWAY_RAND) * SWAY_NORMALIZE) * ((float)SWAY_ROT * 2.0f) - SWAY_ROT;
	m_nStateCounter = rand() % PARTICLE_INTERVAL;

	// プレイヤーとの位置に応じて角度を変更
	rot.x = AngleNormalize(sinf(m_rotDef.y) * m_fSwayCounter);
	rot.z = -AngleNormalize(cosf(m_rotDef.y) * m_fSwayCounter);

	m_rotDest = rot;

	CObjectX::Init(pos, rot, &m_aModelName[Type][0], true, scl);

#ifndef ENABLE_FILEX
	// オブジェクトにタイプを指定
	if (m_modelInfo.bInfoSet == false)
	{ // オブジェクト生成
		CObjectX::Init(pos, rot, &m_aModelName[Type][0], true, scl);
		// 構造体に情報を設定
		SetModelInfo(this);
	}
	else
	{ // 取得した情報をもとにオブジェクト生成
		CObjectX::Init(pos, rot, m_modelInfo.vtxMin, m_modelInfo.vtxMax, m_modelInfo.scl, m_modelInfo.bScale, m_modelInfo.pBuffMat, m_modelInfo.dwNumMat, m_modelInfo.pMesh, &m_modelInfo.aIdxTexture[0], &m_aModelName[Type][0]);
		//CObjectX::Init(pos, INIT_D3DVEC3, &m_aModelName[Type][0], true, scl);
	}
#endif
	
	CObjectX::SetType(CObject::TYPE_STEM);
	
	m_posOld = pos;	// モデルの1フレーム前の位置
	// 位置情報取得
	m_fSize = scl.x * SIZE;
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CStem::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;
#ifndef ENABLE_FILEX

	// Xオブジェクトの終了処理
	if (m_nNumAll == 0)
	{
		CObjectX::Uninit();
		m_modelInfo.bInfoSet = false;	// 情報クリア
	}
	else
	{
		CObjectX::Uninit(false);
	}
#else
	CObjectX::Uninit();
#endif
}

//=============================
// 更新処理
//=============================
void CStem::Update(void)
{
	// 過去の情報を保存
	m_posOld = CObjectX::GetPosition();
	CField* pField = NULL;
	
	switch (CManager::GetMode())
	{
	case CScene::MODE_TITLE:	// タイトル
		// タイトル処理
		UpdateTitle();
		break;
	
	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutoral();
		break;

	case CScene::MODE_GAME:	// ゲーム
		// ゲーム処理
		UpdateGame();
		break;

	case CScene::MODE_RESULT:	// リザルト
		// リザルト処理
		UpdateResult();
		break;

	case CScene::MODE_RANKING:	// ランキング
		// ランキング処理
		UpdateRanking();
		break;
	}
}

//=============================
// 描画処理
//=============================
void CStem::Draw(void)
{
	// Xオブジェクトの描画処理
	CObjectX::Draw();
}

//=============================
// トウモロコシの茎情報読み込み処理
//=============================
void CStem::LoadStemInfo(const char* pFileName)
{
	// ファイル名のクリア
	for (int nStem = 0; nStem < MAX_STEM; nStem++)
	{
		memset(&m_aModelName[nStem][0], 0, MAX_STRING);
	}

	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	char aFileName[MAX_STEM][MAX_STRING];	// ローカルで文字列を格納[コピー]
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

		if (strstr(&aStringCopy[0], STEMINFO) != NULL)
		{ // STEMINFOを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], NUMSTEM) != NULL)
				{ // NUMSTEMを読み込んだ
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
				if (strstr(&aStringCopy[0], END_STEMINFO) != NULL && nType == nNumType)
				{ // END_STEMINFOを読み込んだ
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
// 配置情報読み込み処理
//=============================
void CStem::LoadSetting(const char* pFileName, float fWidth, float fDepth)
{
	return;

	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	char aFileName[MAX_STRING];	// ローカルで文字列を格納[コピー]
	memset(&aFileName[0], 0, sizeof aFileName);
	D3DXVECTOR3 pos;	// 位置
	int nType = 0;	// 種類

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

		if (strstr(&aStringCopy[0], STEMSET) != NULL)
		{ // STEMSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], NUMLINE) != NULL)
				{ // NUMLINEを読み込んだ
					m_nLine = pLoadScripts->LoadInt(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], END_STEMSET) != NULL)
				{ // END_STEMSETを読み込んだ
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

	// 再生成処理
	Reset(fWidth, fDepth);
}

//=============================
// 情報読み込み処理
//=============================
void CStem::LoadScripts(const char* pFileName, float fWidth, float fDepth)
{
	// トウモロコシの茎情報読み込み処理
	LoadStemInfo(pFileName);

	// 配置情報読み込み処理
	LoadSetting(pFileName, fWidth, fDepth);
}

//=============================
// 再生成処理
//=============================
void CStem::Reset(float fWidth, float fDepth)
{
#ifdef ENABLE_LINE
	// 規定間隔に合わせて配置
	float fSpaceX = fWidth / (float)m_nLine;
	float fSpaceZ = fDepth / (float)m_nLine;
	D3DXVECTOR3 pos = INIT_D3DVEC3;

	for (int nStem = 0; nStem < m_nLine * 2 + 1; nStem++)
	{
		if (nStem == 0 || nStem == m_nLine * 2) continue;
		for (int nStem1 = 0; nStem1 < m_nLine * 2 + 1; nStem1++)
		{
			if (nStem1 == 0 || nStem1 == m_nLine * 2) continue;

			pos.x = fSpaceX * nStem1 - fWidth;
			pos.y = 500.0f;
			pos.z = fSpaceZ * nStem - fDepth;

			if (pos.x == 0.0f && pos.z == 0.0f) continue;

			CStem::Create(pos, 0);
		}
	}
#else
	for (int nDepth = 0; nDepth < AREA_DEPTH; nDepth++)
	{
		for (int nWidth = 0; nWidth < AREA_WIDTH; nWidth++)
		{
			int nNumStem = rand() % RAND_STEM + MIN_NUMSTEM;	// 1エリア当たりの最大設置数を設定

			for (int nCntStem = 0; nCntStem < nNumStem; nCntStem++)
			{
				D3DXVECTOR3 pos = INIT_D3DVEC3;
				float fScale = (float)(rand() % SCALE_RAND) * SCALE_NORMALIZE + SCALE_MIN;
				D3DXVECTOR3 scale = D3DXVECTOR3(fScale, fScale, fScale);
				float fRadius = fScale * SIZE;
				bool bSet = false;
				do
				{
					pos.x = (rand() % (int)AREA_SIZE) + (nWidth * AREA_SIZE) - AREA_START;
					pos.y = APPEAR_Y;
					pos.z = (rand() % (int)AREA_SIZE) + (nDepth * AREA_SIZE) - AREA_START;
					bSet = CollisionSetter(pos, fRadius);

				} while (bSet == false);
				CStem::Create(pos, scale, 0);
			}
		}
	}
	CManager::GetSound()->Play(CSound::SE_GROW);
#endif // ENABLE_LINE
}

//=============================
// 再生成処理
//=============================
void CStem::ResetResult(float fWidth, float fDepth)
{
	for (int nDepth = 0; nDepth < AREA_DEPTH; nDepth++)
	{
		if (nDepth < AREA_DEPTH - 1) continue;

		for (int nWidth = 0; nWidth < AREA_WIDTH; nWidth++)
		{
			int nNumStem = rand() % RAND_STEM + MIN_NUMSTEM;	// 1エリア当たりの最大設置数を設定

			for (int nCntStem = 0; nCntStem < nNumStem; nCntStem++)
			{
				D3DXVECTOR3 pos = INIT_D3DVEC3;
				float fScale = (float)(rand() % SCALE_RAND) * SCALE_NORMALIZE + SCALE_MIN;
				D3DXVECTOR3 scale = D3DXVECTOR3(fScale, fScale, fScale);
				float fRadius = fScale * SIZE;
				bool bSet = false;
				do
				{
					pos.x = (rand() % (int)AREA_SIZE) + (nWidth * AREA_SIZE) - AREA_START;
					pos.y = 0.0f;
					pos.z = (rand() % (int)AREA_SIZE) + (nDepth * AREA_SIZE) - AREA_START;
					bSet = CollisionSetter(pos, fRadius);

				} while (bSet == false);
				CStem::Create(pos, scale, 0);
			}
		}
	}
}

//=============================
// 再生成処理
//=============================
void CStem::ResetTutoral(float fWidth, float fDepth)
{
	for (int nDepth = 0; nDepth < AREA_DEPTH; nDepth++)
	{
		for (int nWidth = 0; nWidth < AREA_WIDTH; nWidth++)
		{
			int nNumStem = rand() % TUTORIAL_RAND + TUTORIAL_MIN;	// 1エリア当たりの最大設置数を設定

			for (int nCntStem = 0; nCntStem < nNumStem; nCntStem++)
			{
				D3DXVECTOR3 pos = INIT_D3DVEC3;
				float fScale = (float)(rand() % SCALE_RAND) * SCALE_NORMALIZE + SCALE_MIN;
				D3DXVECTOR3 scale = D3DXVECTOR3(fScale, fScale, fScale);
				float fRadius = fScale * SIZE;
				bool bSet = false;
				do
				{
					pos.x = (rand() % (int)AREA_SIZE) + (nWidth * AREA_SIZE) - AREA_START;
					pos.y = APPEAR_Y;
					pos.z = (rand() % (int)AREA_SIZE) + (nDepth * AREA_SIZE) - AREA_START;
					bSet = CollisionSetter(pos, fRadius);

				} while (bSet == false);
				CStem::Create(pos, scale, 0);
			}
		}
	}
	CManager::GetSound()->Play(CSound::SE_GROW);
}

//=============================
// タイトル処理
//=============================
void CStem::UpdateTitle(void)
{
	// フィールド情報を取得
	CTitle* pTitle = static_cast<CTitle*>(CManager::GetScene());
	CField* pField = pTitle->GetField();

	// 地面との判定処理
	CollisionField(pField);

	// ブロックとの判定処理
	CollisionBlock();

	// プレイヤーとの当たり判定
	CollisionPlayer(NULL);

	// ステート管理
	StateManager(pField);

	// 角度設定
	RotManager();
}

//=============================
// ゲーム処理
//=============================
void CStem::UpdateGame(void)
{
	// フィールド情報を取得
	CGame* pGame = static_cast<CGame*>(CManager::GetScene());
	CField* pField = pGame->GetField();

	// 地面との判定処理
	CollisionField(pField);

	// ブロックとの判定処理
	CollisionBlock();

	// プレイヤーとの当たり判定
	CollisionPlayer(pGame->GetPlayer());

	// ステート管理
	StateManager(pField);

	// 角度設定
	RotManager();
}

//=============================
// チュートリアル処理
//=============================
void CStem::UpdateTutoral(void)
{
	// フィールド情報を取得
	CTutorial* pTutorial = static_cast<CTutorial*>(CManager::GetScene());
	CField* pField = pTutorial->GetField();

	// 地面との判定処理
	CollisionField(pField);

	// ブロックとの判定処理
	CollisionBlock();

	// プレイヤーとの当たり判定
	CollisionPlayer(pTutorial->GetPlayer());

	// ステート管理
	StateManager(pField);

	// 角度設定
	RotManager();
}

//=============================
// リザルト処理
//=============================
void CStem::UpdateResult(void)
{
	// プレイヤーとの当たり判定
	CollisionPlayer(static_cast<CResult*>(CManager::GetScene())->GetPlayer());

	// 角度設定
	RotManager();
}

//=============================
// ランキング処理
//=============================
void CStem::UpdateRanking(void)
{
	// フィールド情報を取得
	CRanking* pRanking = static_cast<CRanking*>(CManager::GetScene());
	CField* pField = pRanking->GetField();

	// 地面との判定処理
	CollisionField(pField);

	// ブロックとの判定処理
	CollisionBlock();

	// プレイヤーとの当たり判定
	CollisionPlayer(pRanking->GetPlayer());

	// ステート管理
	StateManager(pField);

	// 角度設定
	RotManager();
}

//=============================
// メッシュフィールドとの判定
//=============================
void CStem::CollisionField(CField* pField)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();
	float fHeight = pField->GetHeight(D3DXVECTOR3(pos.x, pos.y + CObjectX::GetVtxMin().y * CObjectX::GetScale().y, pos.z));
	if ((pos.y + CObjectX::GetVtxMin().y * CObjectX::GetScale().y >= fHeight) || m_bLand == true)
	{ // 地面から浮いた場合
		pos.y = fHeight - CObjectX::GetVtxMin().y * CObjectX::GetScale().y;
		m_bLand = true;
		m_state = STATE_NONE;
		CManager::GetSound()->Stop(CSound::SE_GROW);
	}
	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// ブロックとの判定
//=============================
void CStem::CollisionBlock(void)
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
			pBlock->Collision(&pos, m_posOld, m_fSize, 0.0f, MARGINE);

			pObject = pObjectNext;	// NULL判定を行う
		}
	}

	CObjectX::SetPosition(pos);
}

//=============================
// 設置時のブロックとの判定
//=============================
bool CStem::CollisionSetter(D3DXVECTOR3 pos, float fSize)
{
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
			if (pBlock->SetCollision(&pos, fSize) == true)
			{
				return false;
			}

			pObject = pObjectNext;	// NULL判定を行う
		}
	}

	return true;
}

//=============================
// 壁との判定
//=============================
void CStem::CollisionWall(CWall* pWall)
{
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	D3DXVECTOR3 posWall = pWall->GetPosition();
	D3DXVECTOR3 rotWall = pWall->GetRotation();
	float fWidthWall = pWall->GetWidth();

	// 玉のサイズ分判定位置をずらす
	posWall.x += sinf(rotWall.y + D3DX_PI) * m_fSize;
	posWall.z += cosf(rotWall.y + D3DX_PI) * m_fSize;
	
	D3DXVECTOR3 posLeft, posRight;
	posLeft = posWall;
	posRight.x = posWall.x + sinf(rotWall.y + HALF_D3DXPI) * fWidthWall;
	posRight.y = posWall.y;
	posRight.z = posWall.z + cosf(rotWall.y + HALF_D3DXPI) * fWidthWall;
	
	D3DXVECTOR3 vecLine = posLeft - posRight;
	D3DXVECTOR3 vecToPos = posLeft - pos;
	if (CrossCollisionLeft(pos, posLeft, vecLine) == true)
	{ // 衝突
		vecToPos = pos - posLeft;	// 対象ベクトル
		D3DXVECTOR3 vecMove = pos - m_posOld;	// 移動ベクトル
		float fAllArea = (vecLine.z * vecMove.x) - (vecLine.x * vecMove.z);	// 全体面積
		float fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
		float fRate = fRateArea / fAllArea;	// 比率を求める
		pos.x = vecLine.x * fRate + posWall.x;
		pos.z = vecLine.z * fRate + posWall.z;
	}

	// 位置更新
	CObjectX::SetPosition(pos);
}

//=============================
// プレイヤーとの判定
//=============================
void CStem::CollisionPlayer(CPlayer* pPlayer)
{
	m_fSwayCounter += SWAY_ADD * (float)m_nSway;

	if ((m_fSwayCounter >= SWAY_ROT && m_nSway == 1) || (m_fSwayCounter <= -SWAY_ROT && m_nSway == -1))
	{
		m_nSway *= -1;
	}

	if (pPlayer == NULL)
	{ // 自動でそよぐ
		Swaying();
		return;	// 変化なし
	}

	D3DXVECTOR3 pos = CObjectX::GetPosition();
	D3DXVECTOR3 rot = CObjectX::GetRotation();
	D3DXVECTOR3 posPlayer = pPlayer->GetPosition();
	float fRadiusPlayer = pPlayer->GetSize() + COLL_SIZE;

	// プレイヤーとの法線を算出
	D3DXVECTOR3 vecToPlayer = posPlayer - pos;
	D3DXVec3Normalize(&vecToPlayer, &vecToPlayer);

	float fAngle = atan2f(-vecToPlayer.z, -vecToPlayer.x);
	float fAngleDef = m_rotDef.y;
	
	fAngle = AngleNormalize(fAngle + fAngleDef);

	// プレイヤーとの距離を算出
	float fDistance = sqrtf(((posPlayer.x - pos.x) * (posPlayer.x - pos.x)) + ((posPlayer.z - pos.z) * (posPlayer.z - pos.z)));
	if (fDistance >= fRadiusPlayer)
	{ // 自動でそよぐ
		Swaying();
		return;	// 変化なし
	}

	// プレイヤーとの位置に応じて角度を変更
	float fRate = 1.0f - (fDistance / fRadiusPlayer);
	m_rotDest.x = AngleNormalize(sinf(fAngle) * fRate);
	m_rotDest.z = -AngleNormalize(cosf(fAngle) * fRate);
}

//=============================
// 風にそよぐ処理
//=============================
void CStem::Swaying(void)
{
	float fAngleDef = m_rotDef.y;
	m_rotDest.x = AngleNormalize(sinf(fAngleDef) * m_fSwayCounter);
	m_rotDest.z = -AngleNormalize(cosf(fAngleDef) * m_fSwayCounter);
}

//=============================
// 角度管理
//=============================
void CStem::RotManager(void)
{
	D3DXVECTOR3 rot = CObjectX::GetRotation();

	float fRotDiffKey = AngleNormalize(m_rotDest.x - rot.x);	// 差分を計算
	rot.x += (fRotDiffKey)*CORRECTION_ROT;
	rot.x = AngleNormalize(rot.x);
	fRotDiffKey = AngleNormalize(m_rotDest.z - rot.z);	// 差分を計算
	rot.z += (fRotDiffKey)*CORRECTION_ROT;
	rot.z = AngleNormalize(rot.z);

	CObjectX::SetRotation(rot);
}

//=============================
// ステート処理
//=============================
void CStem::StateManager(CField* pField)
{
	if (m_state == STATE_NONE) return;
	D3DXVECTOR3 pos = CObjectX::GetPosition();

	// 成長
	if(CManager::GetMode() != CScene::MODE_GAME || (static_cast<CGame*>(CManager::GetScene())->GetEnablePause() == false))
	{
		pos.y += GROWING_UP;
		CObjectX::SetPosition(pos);
	}

	m_nStateCounter++;
	if (m_nStateCounter % PARTICLE_INTERVAL == 0)
	{
		CParticle::Create(D3DXVECTOR3(pos.x, pField->GetHeight(pos) + 5.0f, pos.z), CParticle::TYPE_SOIL, COLOR_DARKBROWN, 2);
		CParticle::Create(pos, CParticle::TYPE_DIGGER, COLOR_LIGHTBROWN, 2);
	}
}

//=============================
// モデル情報を設定
//=============================
void CStem::SetModelInfo(CStem* pStem)
{
#ifdef ENABLE_FILEX

#else
	if (m_modelInfo.bInfoSet == true) return;	// 設定済みであれば早期リターン

	m_modelInfo.vtxMin = pStem->GetVtxMin();	// モデル頂点情報の最小値を取得
	m_modelInfo.vtxMax = pStem->GetVtxMax();	// モデル頂点情報の最大値を取得
	m_modelInfo.pMesh = NULL;			// メッシュ情報
	m_modelInfo.pBuffMat = NULL;		// マテリアルデータへのポインタ
	m_modelInfo.dwNumMat = 0;	// マテリアルの数
	m_modelInfo.bScale = pStem->GetEnableScale();	// モデルの拡大情報を取得
	m_modelInfo.scl = pStem->GetScale();		// モデルの拡大率を取得

	D3DXLoadMeshFromX(&m_aModelName[0][0], D3DXMESH_SYSTEMMEM, CManager::GetRenderer()->GetDevice(), NULL, &m_modelInfo.pBuffMat, NULL, &m_modelInfo.dwNumMat, &m_modelInfo.pMesh);

	for (int nCntMat = 0; nCntMat < (int)m_modelInfo.dwNumMat; nCntMat++)
	{
		if (nCntMat < (int)m_modelInfo.dwNumMat)
		{
			m_modelInfo.aIdxTexture[nCntMat] = pStem->GetIdxTexture(nCntMat);
		}
		else
		{
			m_modelInfo.aIdxTexture[nCntMat] = -1;
		}
	}
	m_modelInfo.bInfoSet = true;	// 情報設定
#endif
}
