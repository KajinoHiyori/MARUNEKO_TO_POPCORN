//==========================================
// 
// ゲーム処理[tutorial.h]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "tutorial.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "player.h"
#include "field.h"
#include "wall.h"
#include "stem.h"
#include "corn.h"
#include "loadscripts.h"
#include "ranking_online.h"
#include "block.h"
#include "machine.h"
#include "particle.h"
#include "meshcylinder.h"
#include "decoration.h"
#include "debugproc.h"
#include "popcornmanager.h"
#include "popcorn.h"
#include "tutorial_ui.h"

//=============================
// 静的メンバ変数宣言
//=============================
CPlayer* CTutorial::m_pPlayer = NULL;	// プレイヤーへのポインタ
CField* CTutorial::m_pField = NULL;	// フィールドへのポインタ
CWall* CTutorial::m_apWall[MAX_TUTORIALWALL] = {};	// 壁のポインタ
CMachine* CTutorial::m_pMachine = NULL;	// マシンへのポインタ
CTutorialUI* CTutorial::m_pTutorialUI = NULL;	// UIへのポインタ

//=============================
// マクロ定義
//=============================
#define TIMER_POS	(D3DXVECTOR3(10.0f, 10.0f, 0.0f))	// タイマー生成位置
#define TUTORIAL_TIME	(60)	// ゲーム時間

//=============================
// コンストラクタ
//=============================
CTutorial::CTutorial(MODE mode) : CScene(mode)
{
}

//=============================
// デストラクタ
//=============================
CTutorial::~CTutorial()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CTutorial::Init(void)
{
	// プレイヤー生成
	if (m_pPlayer != NULL)return E_FAIL;
	// 使用されていない場合
	m_pPlayer = CPlayer::Create(TUTORIALSCRIPTS_PATH);

	// フィールド生成
	if (m_pField != NULL) return E_FAIL;
	// 使用されていない場合
	m_pField = CField::Create(INIT_D3DVEC3, INIT_D3DVEC3);

	// 壁の総数を読み取り
	int nNumWall = CWall::LoadNumAll(TUTORIALSCRIPTS_PATH);

	for (int nCntWall = 0; nCntWall < nNumWall; nCntWall++)
	{ // 壁を生成
		m_apWall[nCntWall] = NULL;
		m_apWall[nCntWall] = CWall::Create(TUTORIALSCRIPTS_PATH, nCntWall);
	}

	// 回収マシンを生成
	if (m_pMachine != NULL) return E_FAIL;
	m_pMachine = CMachine::Create();

	// UIを生成
	if (m_pTutorialUI != NULL) return E_FAIL;
	m_pTutorialUI = CTutorialUI::Create();

	// トウモロコシ情報を読み込み
	CCorn::LoadScripts(TUTORIALSCRIPTS_PATH);
	
	// ポップコーン情報読み込み
	CPopcorn::LoadScripts(TUTORIALSCRIPTS_PATH);

	// BGMを再生
	CManager::GetSound()->Play(CSound::BGM_TUTORIAL);

	// ブロック情報読み込み
	CBlock::LoadScripts(TUTORIALSCRIPTS_PATH);

	// 茎情報読み込み
	float fWidth = m_pField->GetWidth();
	float fDepth = m_pField->GetDepth();
	CStem::ResetTutoral(fWidth, fDepth);

	// 飾りを生成
	CDecoration::Create();

	// ポップコーン管理のクリア
	CManager::GetPopcornManager()->Reset();

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CTutorial::Uninit(void)
{
	// 各ポインタのクリア
	m_pPlayer = NULL;	// プレイヤーへのポインタ
	m_pField = NULL;		// フィールドへのポインタ
	m_pMachine = NULL;		// マシンへのポインタ
	m_pTutorialUI = NULL;		// UIへのポインタ
	for (int nCntWall = 0; nCntWall < MAX_TUTORIALWALL; nCntWall++)
	{
		if (m_apWall[nCntWall] != NULL)
		{
			m_apWall[nCntWall] = NULL;
		}
	}
}

//=============================
// 更新処理
//=============================
void CTutorial::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	
	
	if ((pKeyboard->GetTrigger(DIK_RETURN) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_X) == true) && CManager::GetFadeState() == CFade::STATE_FADENONE)
	{ // ゲームに遷移
		CManager::GetFade()->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_WHITE, CScene::MODE_GAME);
		CManager::GetSound()->Play(CSound::SE_ENTER);
	}

	if (CStem::GetNumAll() == 0)
	{
		float fWidth = m_pField->GetWidth();
		float fDepth = m_pField->GetDepth();
		// 再生成処理
		CStem::ResetTutoral(fWidth, fDepth);
	}

	CManager::GetDebugProc()->Print("NumStem %d\n", CStem::GetNumAll());
}

//=============================
// 描画処理
//=============================
void CTutorial::Draw(void)
{
}