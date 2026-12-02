//========================================================
// 
// ポップコーン処理[rightplayer.cpp]
// Author : Kajino Hiyori _Create2026/06/02
//
//========================================================
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "popcornmanager.h"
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
#include "popcorn.h"

//=============================
// マクロ定義
//=============================
#define MAKE_POPCORN		(50)	// ポップコーン生産基準
#define FRESHCORN_SCORE		(3)		// 採れたてコーンのスコア
#define NORMALCORN_SCORE	(2)		// 傷ナシコーンのスコア
#define DAMAGECORN_SCORE	(1)		// 傷アリコーンのスコア
#define MUL_SCORE			(100)	// スコア用に値を乗算
#define POPCORN_SCORE		(5000)	// ポップコーンのスコア
#define POPCORN_POS			(D3DXVECTOR3(500.0f, POPCORN_HEIGHT, POPCORN_DEPTH))

//=============================
// 静的メンバ変数宣言
//=============================


//=============================
// コンストラクタ
//=============================
CPopCornManager::CPopCornManager()
{
	// 値のクリア
	m_nFreshCorn = 0;	// 採れたてで回収されたコーン数
	m_nNormalCorn = 0;	// 傷ナシで回収されたコーン数
	m_nDamageCorn = 0;	// 傷アリで回収されたコーン数
	m_nPopcorn = 0;		// ポップコーン総数
	m_nConfectionery = 0;	// 生産数管理
	m_nScore = 0;		// スコア
}

//=============================
// デストラクタ
//=============================
CPopCornManager::~CPopCornManager()
{

}

//=============================
// ポップコーン生成処理
//=============================
CPopCornManager* CPopCornManager::Create(void)
{
	CPopCornManager* pPopCorn = NULL;	// オブジェクトへのポインタを用意
	if (pPopCorn == NULL)
	{ // NULLが設定できている場合
		pPopCorn = new CPopCornManager;
		if (pPopCorn != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pPopCorn->Init();

			return pPopCorn;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CPopCornManager::Init(void)
{
	// 値のクリア
	m_nFreshCorn = 0;	// 採れたてで回収されたコーン数
	m_nNormalCorn = 0;	// 傷ナシで回収されたコーン数
	m_nDamageCorn = 0;	// 傷アリで回収されたコーン数
	m_nPopcorn = 0;		// ポップコーン総数
	m_nConfectionery = 0;	// 生産数管理
	m_nScore = 0;		// スコア
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CPopCornManager::Uninit(void)
{
	
}

//=============================
// 更新処理
//=============================
void CPopCornManager::Update(void)
{
	
}

//=============================
// 描画処理
//=============================
void CPopCornManager::Draw(void)
{
}

//=============================
// スコア取得
//=============================
int CPopCornManager::GetScore(void)
{
	m_nScore = 0;
	m_nScore += m_nFreshCorn * FRESHCORN_SCORE * MUL_SCORE;
	m_nScore += m_nNormalCorn * NORMALCORN_SCORE * MUL_SCORE;
	m_nScore += m_nDamageCorn * DAMAGECORN_SCORE * MUL_SCORE;
	m_nScore += m_nPopcorn * POPCORN_SCORE;
	return m_nScore;
}

//=============================
// 数値クリア処理
//=============================
void CPopCornManager::Reset(void) 
{
	m_nFreshCorn = 0;
	m_nNormalCorn = 0; 
	m_nDamageCorn = 0; 
	m_nPopcorn = 0; 
	m_nConfectionery = 0;
	m_nScore = 0;
}

//=============================
// 新鮮なコーンを追加
//=============================
void CPopCornManager::AddFreshCorn(int nAdd) 
{
	m_nFreshCorn += nAdd; 
	// 数値管理処理
	NumPopcornManager();
}

//=============================
// 傷ナシコーンを追加
//=============================
void CPopCornManager::AddNormalCorn(int nAdd) 
{
	m_nNormalCorn += nAdd; 
	// 数値管理処理
	NumPopcornManager();
}

//=============================
// 傷アリコーンを追加
//=============================
void CPopCornManager::AddDamageCorn(int nAdd) 
{
	m_nDamageCorn += nAdd; 
	// 数値管理処理
	NumPopcornManager();
}

//=============================
// 数値管理処理
//=============================
void CPopCornManager::NumPopcornManager(void)
{
	m_nConfectionery = m_nFreshCorn * FRESHCORN_SCORE + m_nNormalCorn * NORMALCORN_SCORE + m_nDamageCorn * DAMAGECORN_SCORE;
	if (m_nConfectionery < MAKE_POPCORN * (m_nPopcorn + 1))return;
	// ポップコーン生産値に到達
	m_nConfectionery -= MAKE_POPCORN * (m_nPopcorn + 1);
	m_nPopcorn++;
	CPopcorn::Create(POPCORN_POS, 0);
}
