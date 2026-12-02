//==========================================
// 
// タイトルUI管理処理[title_ui.cpp]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "number2D.h"
#include "polygon2D.h"
#include "title_ui.h"
#include "manager.h"
#include "texture.h"
#include "input.h"
#include "particleX.h"

//=============================
// マクロ定義
//=============================
#define LOGO_RATE		(0.75f)	// ロゴの拡大率
#define LOGO_WIDTH		(506.0f * LOGO_RATE)	// ロゴの幅
#define LOGO_HEIGHT		(223.0f * LOGO_RATE)	// ロゴの高さ
#define LOGO_POS		(D3DXVECTOR3(SCREEN_CENTER.x, SCREEN_HEIGHT + LOGO_HEIGHT, 0.0f))	// ロゴの位置
#define START_RATE		(0.75f)	// startの拡大率
#define START_WIDTH		(400.0f * START_RATE)	// startの幅
#define START_HEIGHT	(65.0f * START_RATE)	// startの高さ
#define START_SPACE		(350.0f)	// LOGOとの隙間
#define START_POS		(D3DXVECTOR3(SCREEN_CENTER.x, LOGO_POS.y + START_SPACE, 0.0f))	// startの位置
#define MOVE_Y			(2.5f)	// 出現スピード
#define LOGO_DESTY		(LOGO_HEIGHT + 30.0f)	// ロゴ目的値Y
#define START_DESTY		(LOGO_DESTY + START_SPACE)	// ロゴ目的値Y

//=============================
// 静的メンバ変数宣言
//=============================
const char* CTitleUI::m_apFileName[CTitleUI::TYPE_MAX] =
{
	"data\\TEXTURE\\titleUI\\logo.png",		// TITLE
	"data\\TEXTURE\\titleUI\\start.png",	// START
};


//=============================
// コンストラクタ
//=============================
CTitleUI::CTitleUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	for (int nCntTitle = 0; nCntTitle < TYPE_MAX; nCntTitle++)
	{
		m_apPolygon[nCntTitle] = NULL;
	}
	m_state = STATE_APPEAR;
	m_nCntState = 0;
}

//=============================
// デストラクタ
//=============================
CTitleUI::~CTitleUI()
{

}

//=============================
// タイトルデータ生成処理
//=============================
CTitleUI* CTitleUI::Create(void)
{
	CTitleUI* pTitleUI = NULL;	// オブジェクトへのポインタを用意
	if (pTitleUI == NULL)
	{ // NULLが設定できている場合
		pTitleUI = new CTitleUI;
		if (pTitleUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pTitleUI->Init();
			return pTitleUI;
		}
	}

	return NULL;	// 生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CTitleUI::Init(void)
{
	for (int nCntPolygon = 0; nCntPolygon < TYPE_MAX; nCntPolygon++)
	{
		if (m_apPolygon[nCntPolygon] != NULL) continue;

		// ポリゴンの用意
		switch (nCntPolygon)
		{
		case TYPE_LOGO:	// ロゴ
			m_apPolygon[nCntPolygon] = CPolygon2D::Create(LOGO_POS, LOGO_WIDTH, LOGO_HEIGHT, COLOR_WHITE);
			break;

		case TYPE_START:	// start
			m_apPolygon[nCntPolygon] = CPolygon2D::Create(START_POS, START_WIDTH, START_HEIGHT, COLOR_WHITE);
		}
		m_apPolygon[nCntPolygon]->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[nCntPolygon]));
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CTitleUI::Uninit(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		SAFE_UNINIT(m_apPolygon[nCntType]);
	}
}

//=============================
// 更新処理
//=============================
void CTitleUI::Update(void)
{
	// ステート管理
	StateManager();

	// ランダムでパーティクルを生成
	CParticleX::RandomPopcorn();
}

//=============================
// 描画処理
//=============================
void CTitleUI::Draw(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		// ポリゴンの描画処理
		if (m_apPolygon[nCntType] == NULL) continue;
		m_apPolygon[nCntType]->Draw();
	}
}

//=============================
// ステート管理
//=============================
void CTitleUI::StateManager(void)
{
	switch (m_state)
	{
	case STATE_APPEAR:	// 出現
		UpdateAppear();
		break;

	case STATE_WAIT:	// 待機

		break;
	}
}

//=============================
// 出現処理
//=============================
void CTitleUI::UpdateAppear(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] == NULL) continue;
		D3DXVECTOR3 pos = m_apPolygon[nCntType]->GetPosition();
		pos.y -= MOVE_Y;
		if (pos.y < LOGO_DESTY)
		{
			m_state = STATE_WAIT;
		}
		m_apPolygon[nCntType]->SetPosition(pos);
	}

	if (CManager::GetInputKeyboard()->GetAnyTrigger() == true
		|| CManager::GetInputJoypad()->GetAnyButton() == true)
	{
		m_state = STATE_WAIT;
		D3DXVECTOR3 pos = m_apPolygon[TYPE_LOGO]->GetPosition();
		pos.y = LOGO_DESTY;
		m_apPolygon[TYPE_LOGO]->SetPosition(pos);
		pos = m_apPolygon[TYPE_START]->GetPosition();
		pos.y = START_DESTY;
		m_apPolygon[TYPE_START]->SetPosition(pos);
	}
}