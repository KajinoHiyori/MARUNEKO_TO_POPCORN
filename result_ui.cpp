//==========================================
// 
// ランキングUI管理処理[result_ui.cpp]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "number3D.h"
#include "popcorn.h"
#include "result_ui.h"
#include "manager.h"
#include "renderer.h"
#include "popcornmanager.h"
#include "polygonField.h"
#include "texture.h"
#include "result_ui.h"
#include "particleX.h"

//=============================
// マクロ定義
//=============================
#define NUMBER_SIZE			(20.0f)	// 数字のサイズ
#define CORN_SIZE			(3.0f)	// 拡大率
#define CORN_SCALE			(D3DXVECTOR3(CORN_SIZE, CORN_SIZE, CORN_SIZE))	// コーンスケール
#define POPCORN_SIZE		(1.5f)	// ポップコーン拡大率
#define POPCORN_SCALE		(D3DXVECTOR3(POPCORN_SIZE, POPCORN_SIZE, POPCORN_SIZE))	// コーンスケール
#define CORN_POS(x)			(D3DXVECTOR3(-400.0f, 300.0f - NUMBER_SIZE * 6.0f * x, 0.0f))	// コーンの位置
#define POPCORN_POS			(D3DXVECTOR3(150.0f, 300.0f - NUMBER_SIZE * 11.0f, 0.0f))	// ポップコーンの位置
#define NUMBER_POS(x)		(D3DXVECTOR3(NUMBER_SIZE * (x + 1.0f), NUMBER_SIZE*0.5f, 0.0f))	// 数字の位置
#define POPNUMBER_POS(x)	(D3DXVECTOR3(NUMBER_SIZE * (x + 2.0f), NUMBER_SIZE*2.5f, 0.0f))	// 数字の位置
#define	MARGINE				(15.0f)	// 数字とコーンの間の余白
#define SCORE_POS			(D3DXVECTOR3(0.0f, 1.0f, -250.0f))	// スコア位置
#define SCORE_RATE			(0.75f)	// 題字拡大率
#define SCORE_WIDTH			(350.0f * SCORE_RATE)	// 題字横幅
#define SCORE_HEIGHT		(50.0f * SCORE_RATE)		// 題字縦幅
#define SCORENUM_SIZE		(40.0f)	// スコア用数字のサイズ
#define SCORENUMBER_POS(x)	(D3DXVECTOR3(SCORENUM_SIZE * (x - DIGIT_RANKING/2.0f), SCORENUM_SIZE * 2.0f, 0.0f))	// 数字の位置

//=============================
// 静的メンバ変数宣言
//=============================
const char* CResultUI::m_pScorePath = "data\\TEXTURE\\score.png";

//=============================
// コンストラクタ
//=============================
CResultUI::CResultUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	for (int nCntType = 0; nCntType < CORNTYPE_MAX; nCntType++)
	{
		m_apCorn[nCntType] = NULL;
		for (int nCntDigit = 0; nCntDigit < NUMCORN_DIGIT; nCntDigit++)
		{
			m_apNumCorn[nCntType][nCntDigit] = NULL;
		}
	}
	m_pPopcorn = NULL;
	for (int nCntDigit = 0; nCntDigit < NUMPOPCORN_DIGIT; nCntDigit++)
	{
		m_apNumPopcorn[nCntDigit] = NULL;
	}
	m_pScore = NULL;
	for (int nCntDigit = 0; nCntDigit < DIGIT_RANKING; nCntDigit++)
	{
		m_apScore[nCntDigit] = NULL;
	}
}

//=============================
// デストラクタ
//=============================
CResultUI::~CResultUI()
{

}

//=============================
// ランキングデータ生成処理
//=============================
CResultUI* CResultUI::Create(void)
{
	CResultUI* pResultUI = NULL;	// オブジェクトへのポインタを用意
	if (pResultUI == NULL)
	{ // NULLが設定できている場合
		pResultUI = new CResultUI;
		if (pResultUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pResultUI->Init();
			return pResultUI;
		}
	}

	return NULL;	// 生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CResultUI::Init(void)
{
	// コーン生成
	SetCorn();

	// ポップコーン生成
	SetPopcorn();

	// スコア生成
	SetScore();

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CResultUI::Uninit(void)
{
	// 値のクリア
	for (int nCntType = 0; nCntType < CORNTYPE_MAX; nCntType++)
	{
		if (m_apCorn[nCntType] != NULL)
		{
			m_apCorn[nCntType] = NULL;
		}
		
		for (int nCntDigit = 0; nCntDigit < NUMCORN_DIGIT; nCntDigit++)
		{
			SAFE_UNINIT(m_apNumCorn[nCntType][nCntDigit]);
		}
	}

	for (int nCntDigit = 0; nCntDigit < NUMPOPCORN_DIGIT; nCntDigit++)
	{
		SAFE_UNINIT(m_apNumPopcorn[nCntDigit]);
	}

	if (m_pScore != NULL)
	{
		SAFE_UNINIT(m_pScore);
	}

	for (int nCntDigit = 0; nCntDigit < DIGIT_RANKING; nCntDigit++)
	{
		SAFE_UNINIT(m_apScore[nCntDigit]);
	}
}

//=============================
// 更新処理
//=============================
void CResultUI::Update(void)
{	
	// ランダムでパーティクルを生成
	CParticleX::RandomPopcorn();
}

//=============================
// 描画処理
//=============================
void CResultUI::Draw(void)
{
	// ライトをオフにする
	CManager::GetRenderer()->GetDevice()->SetRenderState(D3DRS_LIGHTING, FALSE);

	// 数字の描画処理
	for (int nCntType = 0; nCntType < CORNTYPE_MAX; nCntType++)
	{
		if (m_apCorn[nCntType] == NULL)continue;
		
		for (int nCntDigit = 0; nCntDigit < NUMCORN_DIGIT; nCntDigit++)
		{
			if (m_apNumCorn[nCntType][nCntDigit] == NULL) continue;
			m_apNumCorn[nCntType][nCntDigit]->Draw(m_apCorn[nCntType]->GetMtxWorld());
		}
	}

	if (m_pPopcorn == NULL) return;

	for (int nCntDigit = 0; nCntDigit < NUMPOPCORN_DIGIT; nCntDigit++)
	{
		if (m_apNumPopcorn[nCntDigit] == NULL) continue;
		m_apNumPopcorn[nCntDigit]->Draw(m_pPopcorn->GetMtxWorld());
	}

	// スコアの描画==========================================
	if (m_pScore != NULL)
	{
		m_pScore->Draw();
	}
	for (int nCntDigit = 0; nCntDigit < DIGIT_RANKING; nCntDigit++)
	{
		if (m_apScore[nCntDigit] == NULL) continue;
		m_apScore[nCntDigit]->Draw(m_pScore->GetMtxWorld());
	}

	// ライトをオンにする
	CManager::GetRenderer()->GetDevice()->SetRenderState(D3DRS_LIGHTING, TRUE);
}

//=============================
// コーン生成
//=============================
void CResultUI::SetCorn(void)
{
	CPopCornManager* pPopcornManager = CManager::GetPopcornManager();

	for (int nCntType = 0; nCntType < CORNTYPE_MAX; nCntType++)
	{
		if (m_apCorn[nCntType] != NULL) continue;
		
		int nData = 0;	// 数を取得
		CCorn::STATE state = CCorn::STATE_NONE;	// コーンのステート

		// 表示する値を設定
		switch (nCntType)
		{
		case CORNTYPE_APPEAR:	// 採れたて
			nData = pPopcornManager->GetFreshCorn();
			state = CCorn::STATE_APEAR;
			break;

		case CORNTYPE_NOMAL:	// 傷ナシ
			nData = pPopcornManager->GetNormalCorn();
			state = CCorn::STATE_NONE;
			break;

		case CORNTYPE_DAMAGE:	// 傷アリ
			nData = pPopcornManager->GetDamageCorn();
			state = CCorn::STATE_DAMAGENONE;
			break;
		}

		// コーン生成
		m_apCorn[nCntType] = CCorn::Create(CORN_POS(nCntType), 0);
		m_apCorn[nCntType]->SetScale(CORN_SCALE);
		m_apCorn[nCntType]->SetState(state);
		
		for (int nCntDigit = 0; nCntDigit < NUMCORN_DIGIT; nCntDigit++)
		{ // 数字生成
			if (m_apNumCorn[nCntType][nCntDigit] != NULL) continue;
			int nTecU = CNumber3D::SetTecU(NUMCORN_DIGIT, nData, nCntDigit);
			m_apNumCorn[nCntType][nCntDigit] = CNumber3D::Create(NUMBER_POS(nCntDigit), COLOR_WHITE, NUMBER_SIZE, NUMBER_SIZE, nTecU);
		}
	}
}

//=============================
// ポップコーン生成
//=============================
void CResultUI::SetPopcorn(void)
{
	if (m_pPopcorn != NULL) return;
	m_pPopcorn = CPopcorn::Create(POPCORN_POS, 1);
	m_pPopcorn->SetScale(CORN_SCALE);
	int nData = CManager::GetPopcornManager()->GetPopcorn();
	for (int nCntDigit = 0; nCntDigit < NUMPOPCORN_DIGIT; nCntDigit++)
	{
		if (m_apNumPopcorn[nCntDigit] != NULL) continue;
		int nTecU = CNumber3D::SetTecU(NUMPOPCORN_DIGIT, nData, nCntDigit);
		m_apNumPopcorn[nCntDigit] = CNumber3D::Create(POPNUMBER_POS(nCntDigit), COLOR_WHITE, NUMBER_SIZE, NUMBER_SIZE, nTecU);
	}
}

//=============================
// スコア生成
//=============================
void CResultUI::SetScore(void)
{
	if (m_pScore != NULL) return;
	m_pScore = CPolygonField::Create(SCORE_POS, INIT_D3DVEC3, COLOR_WHITE, SCORE_WIDTH, SCORE_HEIGHT);
	m_pScore->SetTextureIdx(CManager::GetTexture()->Register(m_pScorePath));
	int nScore = CManager::GetPopcornManager()->CPopCornManager::GetScore();
	for (int nCntDigit = 0; nCntDigit < DIGIT_RANKING; nCntDigit++)
	{
		if (m_apScore[nCntDigit] != NULL) continue;
		int nTecU = CNumber3D::SetTecU(DIGIT_RANKING, nScore, nCntDigit);
		m_apScore[nCntDigit] = CNumber3D::Create(SCORENUMBER_POS(nCntDigit), COLOR_WHITE, SCORENUM_SIZE, SCORENUM_SIZE, nTecU);
	}
}