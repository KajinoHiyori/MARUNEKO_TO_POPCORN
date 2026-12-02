//==========================================
// 
// ランキングUI管理処理[ranking_ui.cpp]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "number2D.h"
#include "polygon2D.h"
#include "ranking_ui.h"
#include "ranking_online.h"
#include "ranking_offline.h"
#include "texture.h"
#include "particleX.h"

//=============================
// マクロ定義
//=============================
#define RANKING_POS	(D3DXVECTOR3(SCREEN_CENTER.x, 75.0f, 0.0f))	// 題字位置
#define RANKING_RATE	(0.75f)	// 題字拡大率
#define RANKING_WIDTH	(350.0f * RANKING_RATE)	// 題字横幅
#define RANKING_HEIGHT	(50.0f * RANKING_RATE)		// 題字縦幅
#define RANK_POS		(D3DXVECTOR3(315.0f, 150.0f, 0.0f))	// 順位の表示位置
#define RANK_WIDTH		(250.0f)	// 順位の横幅
#define RANK_HEIGHT		(50.0f)		// 順位の縦幅

//=============================
// 静的メンバ変数宣言
//=============================
const char* CRankingUI::m_apFileName[CRankingUI::TYPE_MAX] =
{
	"data\\TEXTURE\\rankingUI\\ranking_txt000.png",	// RANKING
	"data\\TEXTURE\\rankingUI\\ranking_txt001.png",	// 1ST
	"data\\TEXTURE\\rankingUI\\ranking_txt002.png",	// 2ND
	"data\\TEXTURE\\rankingUI\\ranking_txt003.png",	// 3RD
	"data\\TEXTURE\\rankingUI\\ranking_txt004.png",	// 4TH
	"data\\TEXTURE\\rankingUI\\ranking_txt005.png",	// 5TH
	"data\\TEXTURE\\rankingUI\\ranking_txt006.png",	// YOURS
};


//=============================
// コンストラクタ
//=============================
CRankingUI::CRankingUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	m_posHead = INIT_D3DVEC3;
	for (int nCntRanking = 0; nCntRanking < DISP_RANKING; nCntRanking++)
	{
		for (int nCntDigit = 0; nCntDigit < DIGIT_RANKING; nCntDigit++)
		{
			m_apNumber[nCntRanking][nCntDigit] = NULL;
		}
	}
	memset(&m_aScore[0], 0, sizeof m_aScore);
	// 中身のクリア
	memset(&m_apPolygon[0], NULL, sizeof m_apPolygon);	// ポリゴン情報
}

//=============================
// デストラクタ
//=============================
CRankingUI::~CRankingUI()
{

}

//=============================
// ランキングデータ生成処理
//=============================
CRankingUI* CRankingUI::Create(void)
{
	CRankingUI* pRankingUI = NULL;	// オブジェクトへのポインタを用意
	if (pRankingUI == NULL)
	{ // NULLが設定できている場合
		pRankingUI = new CRankingUI;
		if (pRankingUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pRankingUI->Init();
			return pRankingUI;
		}
	}

	return NULL;	// 生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CRankingUI::Init(void)
{
	// ポリゴンの用意
	m_apPolygon[TYPE_RANKING] = CPolygon2D::Create(RANKING_POS, RANKING_WIDTH, RANKING_HEIGHT, COLOR_WHITE);

	for (int nCntRanking = 0; nCntRanking < MAX_RANKING + 1; nCntRanking++)
	{
		m_apPolygon[nCntRanking + 1] = CPolygon2D::Create(D3DXVECTOR3(RANK_POS.x, RANK_POS.y + nCntRanking * (NUMBER_HEIGHT + RANING_HEIGHT), 0.0f), RANK_WIDTH, NUMBER_HEIGHT, COLOR_WHITE, CPolygon2D::LEFT_TOP);
	}

	// テクスチャ指定
	CTexture* pTexture = CManager::GetTexture();
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] != NULL)
		{
			int nIdx = pTexture->Register(m_apFileName[nCntType]);
			m_apPolygon[nCntType]->SetTextureIdx(nIdx);
		}
	}

	// 生成基準位置を設定
	m_posHead = D3DXVECTOR3(565.0f, 150.0f, 0.0f);	// ランキングデータの表示位置

	// ランキングの用意
	Set();

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CRankingUI::Uninit(void)
{
	for (int nCntRanking = 0; nCntRanking < DISP_RANKING; nCntRanking++)
	{
		for (int nCntDigit = 0; nCntDigit < DIGIT_RANKING; nCntDigit++)
		{
			SAFE_UNINIT(m_apNumber[nCntRanking][nCntDigit]);
		}
	}

	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		SAFE_UNINIT(m_apPolygon[nCntType]);
	}
}

//=============================
// 更新処理
//=============================
void CRankingUI::Update(void)
{
	// ランダムでパーティクルを生成
	CParticleX::RandomPopcorn();
}

//=============================
// 描画処理
//=============================
void CRankingUI::Draw(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		// ポリゴンの描画処理
		if (m_apPolygon[nCntType] == NULL) continue;
		m_apPolygon[nCntType]->Draw();
	}

	for (int nCntRanking = 0; nCntRanking < DISP_RANKING; nCntRanking++)
	{
		for (int nCntDigit = 0; nCntDigit < DIGIT_RANKING; nCntDigit++)
		{
			// 数字の描画
			if (m_apNumber[nCntRanking][nCntDigit] == NULL)continue;
			m_apNumber[nCntRanking][nCntDigit]->Draw();
		}
	}
}

//=============================
// 表示準備
//=============================
void CRankingUI::Set(void)
{
	int aData[DISP_RANKING] = {};

	// 数字を獲得
	if (CManager::GetEnableObline() == true)
	{
		CManager::GetRankingOnline()->Get(&aData[0]);
	}
	else
	{
		CManager::GetRankingOffline()->Get(&aData[0]);
	}
	
	// 数字を格納
	for (int nRanking = 0; nRanking < MAX_RANKING + 1; nRanking++)
	{
		m_aScore[nRanking] = aData[nRanking];
	}

	for (int nCntRanking = 0; nCntRanking < DISP_RANKING; nCntRanking++)
	{
		for (int nCntDigit = 0; nCntDigit < DIGIT_RANKING; nCntDigit++)
		{
			int TecU = 0;
			if (nCntDigit == DIGIT_RANKING - 1)
			{
				TecU = m_aScore[nCntRanking] % 10 / 1;
			}
			else
			{
				float fNumX = powf(static_cast <float>(10), static_cast <float>(DIGIT_RANKING - nCntDigit));		// 剰余算
				float fNumY = powf(static_cast <float>(10), static_cast <float>(DIGIT_RANKING - nCntDigit - 1));	// 除算
				TecU = m_aScore[nCntRanking] % static_cast<int>(fNumX) / static_cast<int>(fNumY);
			}

			// 数字ポリゴンの用意
			if (m_apNumber[nCntRanking][nCntDigit] == NULL)
			{
				m_apNumber[nCntRanking][nCntDigit] = CNumber2D::Create(D3DXVECTOR3(m_posHead.x + nCntDigit * NUMBER_WIDTH, m_posHead.y + nCntRanking * (NUMBER_HEIGHT + RANING_HEIGHT), m_posHead.z), TecU);

				// 自身と同じスコア&&0でない場合色を付ける
				if (m_aScore[nCntRanking] == m_aScore[MAX_RANKING] && m_aScore[nCntRanking] != 0)
				{
					m_apNumber[nCntRanking][nCntDigit]->SetColor(COLOR_ORANGE);
				}
				else
				{
					m_apNumber[nCntRanking][nCntDigit]->SetColor(COLOR_CYAN);
				}
			}
		}
	}
}
