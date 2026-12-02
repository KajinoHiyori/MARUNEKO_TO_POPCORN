//==========================================
// 
// ゲームUI管理処理[game_ui.cpp]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "number2D.h"
#include "polygon2D.h"
#include "game_ui.h"
#include "manager.h"
#include "texture.h"
#include "input.h"
#include "fade.h"
#include "game.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================
#define COUNTDOWN_START	(3)		// カウントダウン開始
#define COUNTDOWN_FRAME	(66)	// カウントダウン間隔
#define GO_RATE			(1.9f)	// GOの拡大率
#define GO_WIDTH		(150.0f * GO_RATE)	// GOの横幅
#define GO_HEIGHT		(55.0f * GO_RATE)	// GOの縦幅
#define GO_POS			(SCREEN_CENTER)		// GOの位置
#define FINISH_RATE		(GO_RATE)	// FINISHの拡大率
#define FINISH_WIDTH	(350.0f * FINISH_RATE)	// FINISHの横幅
#define FINISH_HEIGHT	(55.0f * FINISH_RATE)	// FINISHの縦幅
#define FINISH_POS		(SCREEN_CENTER)	// FINISHの位置
#define NUMBER_SIZE		(GO_HEIGHT * 5.0f)	// 数字のサイズ
#define NUMBER_POS		(D3DXVECTOR3(SCREEN_CENTER.x - NUMBER_SIZE*0.5f, SCREEN_CENTER.y - NUMBER_SIZE*0.5f, 0.0f))	// 数字の位置
#define START_RATE		(0.75f)	// startの拡大率
#define START_WIDTH		(400.0f * START_RATE)	// startの幅
#define START_HEIGHT	(65.0f * START_RATE)	// startの高さ
#define START_POS		(D3DXVECTOR3(900.0f, 550.0f, 0.0f))	// startの位置

//=============================
// 静的メンバ変数宣言
//=============================
const char* CGameUI::m_apFileName[CGameUI::TYPE_MAX] =
{
	"data\\TEXTURE\\gameUI\\countdown.png",		// GO
	"data\\TEXTURE\\gameUI\\finish.png",		// FINISH
	"data\\TEXTURE\\titleUI\\start.png",		// any
};


//=============================
// コンストラクタ
//=============================
CGameUI::CGameUI(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	for (int nCntGame = 0; nCntGame < TYPE_MAX; nCntGame++)
	{
		m_apPolygon[nCntGame] = NULL;
	}
	m_pNumber2D = NULL;
	m_state = STATE_STARTER;
	m_nCountDown = 0;
	m_nCntState = 0;
	m_bDispNum = false;	// 数字の表示管理
	m_bDispGo = false;		// GOの表示管理
}

//=============================
// デストラクタ
//=============================
CGameUI::~CGameUI()
{

}

//=============================
// ゲームデータ生成処理
//=============================
CGameUI* CGameUI::Create(void)
{
	CGameUI* pGameUI = NULL;	// オブジェクトへのポインタを用意
	if (pGameUI == NULL)
	{ // NULLが設定できている場合
		pGameUI = new CGameUI;
		if (pGameUI != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pGameUI->Init();
			return pGameUI;
		}
	}

	return NULL;	// 生成に失敗
}

//=============================
// 初期化処理
//=============================
HRESULT CGameUI::Init(void)
{
	for (int nCntPolygon = 0; nCntPolygon < TYPE_MAX; nCntPolygon++)
	{
		if (m_apPolygon[nCntPolygon] != NULL) continue;
		switch (nCntPolygon)
		{
		case TYPE_GO:	// 開始
			m_apPolygon[nCntPolygon] = CPolygon2D::Create(GO_POS, GO_WIDTH, GO_HEIGHT, COLOR_YELLOW);
			break;

		case TYPE_FINISH:	// 終了
			m_apPolygon[nCntPolygon] = CPolygon2D::Create(FINISH_POS, FINISH_WIDTH, FINISH_HEIGHT, COLOR_GREEN);
			break;

		case TYPE_PRESSANY:	// any
			m_apPolygon[nCntPolygon] = CPolygon2D::Create(START_POS, START_WIDTH, START_HEIGHT, COLOR_YELLOW);
			break;
		}
		m_apPolygon[nCntPolygon]->SetTextureIdx(CManager::GetTexture()->Register(m_apFileName[nCntPolygon]));
	}

	if (m_pNumber2D != NULL) return E_FAIL;
	m_pNumber2D = CNumber2D::Create(NUMBER_POS, COUNTDOWN_START, NUMBER_SIZE);
	m_bDispNum = true;
	m_nCountDown = COUNTDOWN_START;

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CGameUI::Uninit(void)
{
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		SAFE_UNINIT(m_apPolygon[nCntType]);
	}

	SAFE_UNINIT(m_pNumber2D);
}

//=============================
// 更新処理
//=============================
void CGameUI::Update(void)
{
	if (static_cast<CGame*>(CManager::GetScene())->GetEnablePause() == true)return;

	// ステート管理
	StateManager();
}

//=============================
// 描画処理
//=============================
void CGameUI::Draw(void)
{
	if (m_pNumber2D == NULL || m_state == STATE_NONE) return;
	if (m_bDispNum == true)
	{
		m_pNumber2D->Draw();
	}
	for (int nCntType = 0; nCntType < TYPE_MAX; nCntType++)
	{
		if (m_apPolygon[nCntType] == NULL) continue;

		switch (m_state)
		{
		case STATE_STARTER:
			if (m_bDispGo == true)
			{
				m_apPolygon[TYPE_GO]->Draw();
			}
			break;

		case STATE_FINISHER:
			m_apPolygon[TYPE_FINISH]->Draw();
			break;
		}
	}

	if (static_cast<CGame*>(CManager::GetScene())->GetState() == CGame::STATE_END)
	{
		m_apPolygon[TYPE_PRESSANY]->Draw();
	}
}

//=============================
// ステート管理
//=============================
void CGameUI::StateManager(void)
{
	switch (m_state)
	{
	case STATE_STARTER:	// 開始
		UpdateStarter();
		break;

	case STATE_FINISHER:	// 終了
		UpdateFinisher();
		break;
	}
}

//=============================
// 開始処理
//=============================
void CGameUI::UpdateStarter(void)
{
	if (CManager::GetFadeState() != CFade::STATE_FADENONE) return;
	m_nCntState++;
	if (m_nCntState < COUNTDOWN_FRAME) return;
	m_nCntState = 0;
	m_nCountDown--;
	if (m_nCountDown > 0)
	{
		m_pNumber2D->SetNum(m_nCountDown);
		CManager::GetSound()->Play(CSound::SE_COUNTDOWN);
	}
	else if (m_nCountDown == 0)
	{
		m_bDispNum = false;
		m_bDispGo = true;
		CManager::GetSound()->Play(CSound::SE_GO);
	}
	else
	{
		static_cast<CGame*>(CManager::GetScene())->SetState(CGame::STATE_GAMING);
		m_state = STATE_NONE;
		// BGMを再生
		CManager::GetSound()->Play(CSound::BGM_GAME);
	}
}

//=============================
// 終了処理
//=============================
void CGameUI::UpdateFinisher(void)
{

}