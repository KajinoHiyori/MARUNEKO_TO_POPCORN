//==========================================
// 
// チュートリアルUI管理処理[tutorial_ui.cpp]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "polygon3D.h"
#include "tutorial_ui.h"
#include "manager.h"
#include "texture.h"
#include "input.h"
#include "fade.h"
#include "tutorial.h"

//=============================
// マクロ定義
//=============================
#define UI_RATE		(0.3f)	// 拡大率
#define UI_WIDTH	(300.0f * UI_RATE)	// 幅
#define UI_HEIGHT	(200.0f * UI_RATE)	// 高さ
#define UI_POS000	(D3DXVECTOR3(-100.0f, 50.f, 200.0f))	// UI000の位置
#define UI_POS001	(D3DXVECTOR3(100.0f, 50.f, -100.0f))	// UI001の位置
#define UI_POS002	(D3DXVECTOR3(-300.0f, 150.f, -320.0f))	// UI002の位置
#define UI_POS003	(D3DXVECTOR3(330.0f, 100.f, 170.0f))	// UI003の位置
#define UI_POS004	(D3DXVECTOR3(250.0f, 100.f, -450.0f))	// UI004の位置

//=============================
// 静的メンバ変数宣言
//=============================
const char* CTutorialUI::m_apFileName[CTutorialUI::TYPE_MAX] =
{
	"data\\TEXTURE\\tutorialUI\\tutorialUI_000.png",	// 000
	"data\\TEXTURE\\tutorialUI\\tutorialUI_001.png",	// 001
	"data\\TEXTURE\\tutorialUI\\tutorialUI_002.png",	// 002
	"data\\TEXTURE\\tutorialUI\\tutorialUI_003.png",	// 003
	"data\\TEXTURE\\tutorialUI\\tutorialUI_004.png",	// 004
};


//=============================
// コンストラクタ
//=============================
CTutorialUI::CTutorialUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	for (int nCntTutorial = 0; nCntTutorial < TYPE_MAX; nCntTutorial++)
	{
		m_apPolygon[nCntTutorial] = NULL;
	}
}

//=============================
// デストラクタ
//=============================
CTutorialUI::~CTutorialUI()
{

}

//=============================
// チュートリアルデータ生成処理
//=============================
CTutorialUI* CTutorialUI::Create(void)
{
	CTutorialUI* pTutorialUI = NULL;	// オブジェクトへのポインタを用意
	if (pTutorialUI == NULL)
	{ // NULLが設定できている場合
		pTutorialUI = new CTutorialUI;
		if (pTutorialUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pTutorialUI->Init();
			return pTutorialUI;
		}
	}

	return NULL;	// 生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CTutorialUI::Init(void)
{
	for (int nCntPolygon = 0; nCntPolygon < TYPE_MAX; nCntPolygon++)
	{
		if (m_apPolygon[nCntPolygon] != NULL) continue;
		switch (nCntPolygon)
		{
		case TYPE_000:	// 000
			m_apPolygon[nCntPolygon] = CPolygon3D::Create(UI_POS000, INIT_D3DVEC3, COLOR_WHITE, UI_WIDTH, UI_HEIGHT);
			break;

		case TYPE_001:	// 001
			m_apPolygon[nCntPolygon] = CPolygon3D::Create(UI_POS001, INIT_D3DVEC3, COLOR_WHITE, UI_WIDTH, UI_HEIGHT);
			break;

		case TYPE_002:	// 002
			m_apPolygon[nCntPolygon] = CPolygon3D::Create(UI_POS002, INIT_D3DVEC3, COLOR_WHITE, UI_WIDTH, UI_HEIGHT);
			break;

		case TYPE_003:	// 003
			m_apPolygon[nCntPolygon] = CPolygon3D::Create(UI_POS003, INIT_D3DVEC3, COLOR_WHITE, UI_WIDTH, UI_HEIGHT);
			break;

		case TYPE_004:	// 004
			m_apPolygon[nCntPolygon] = CPolygon3D::Create(UI_POS004, INIT_D3DVEC3, COLOR_WHITE, UI_WIDTH, UI_HEIGHT);
			break;
		}
		m_apPolygon[nCntPolygon]->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[nCntPolygon]));
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CTutorialUI::Uninit(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		SAFE_UNINIT(m_apPolygon[nCntType]);
	}
}

//=============================
// 更新処理
//=============================
void CTutorialUI::Update(void)
{
}

//=============================
// 描画処理
//=============================
void CTutorialUI::Draw(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] == NULL) continue;
		m_apPolygon[nCntType]->Draw();
	}
}