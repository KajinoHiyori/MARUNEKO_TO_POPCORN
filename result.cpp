//==========================================
// 
// ゲーム処理[result.h]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "object2D.h"
#include "result.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "player.h"
#include "field.h"
#include "wall.h"
#include "stem.h"
#include "corn.h"
#include "popcorn.h"
#include "loadscripts.h"
#include "ranking_online.h"
#include "ranking_offline.h"
#include "block.h"
#include "machine.h"
#include "timer.h"
#include "particle.h"
#include "meshcylinder.h"
#include "decoration.h"
#include "debugproc.h"
#include "popcornmanager.h"
#include "result_ui.h"

//=============================
// 静的メンバ変数宣言
//=============================
CPlayer* CResult::m_pPlayer = NULL;	// プレイヤーへのポインタ
CField* CResult::m_pField = NULL;	// フィールドへのポインタ
CWall* CResult::m_apWall[MAX_RESULTWALL] = {};	// 壁のポインタ
CResultUI* CResult::m_pResultUI = NULL;

//=============================
// マクロ定義
//=============================

//=============================
// コンストラクタ
//=============================
CResult::CResult(MODE mode) : CScene(mode)
{
	// 値のクリア
	m_state = STATE_NONE;
}

//=============================
// デストラクタ
//=============================
CResult::~CResult()
{
}

//=============================
// 初期化処理
//=============================
HRESULT CResult::Init(void)
{
	CManager::GetSound()->Play(CSound::BGM_RESULT);

	// ステート初期化
	m_state = STATE_STAGING;

	// プレイヤー生成
	if (m_pPlayer != NULL)return E_FAIL;
	// 使用されていない場合
	m_pPlayer = CPlayer::Create(RESULTSCRIPTS_PATH);

	// フィールド生成
	if (m_pField != NULL) return E_FAIL;
	// 使用されていない場合
	m_pField = CField::Create(INIT_D3DVEC3, INIT_D3DVEC3);

	// 壁の総数を読み取り
	int nNumWall = CWall::LoadNumAll(RESULTSCRIPTS_PATH);

	for (int nCntWall = 0; nCntWall < nNumWall; nCntWall++)
	{ // 壁を生成
		m_apWall[nCntWall] = NULL;
		m_apWall[nCntWall] = CWall::Create(RESULTSCRIPTS_PATH, nCntWall);
	}

	// リザルトUIの生成
	m_pResultUI = CResultUI::Create();

	// ブロック情報読み込み
	CBlock::LoadScripts(RESULTSCRIPTS_PATH);

	// 茎の生成
	CStem::ResetResult(m_pField->GetWidth(), m_pField->GetDepth());

	// 飾りを生成
	CDecoration::Create();

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CResult::Uninit(void)
{
	// 各ポインタのクリア
	m_pPlayer = NULL;	// プレイヤーへのポインタ
	m_pField = NULL;		// フィールドへのポインタ
	m_pResultUI = NULL;		// リザルトUIへのポインタ
	for (int nCntWall = 0; nCntWall < MAX_RESULTWALL; nCntWall++)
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
void CResult::Update(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	
	if ((pKeyboard->GetAnyTrigger() == true || pJoypad->GetAnyButton() == true) && CManager::GetFadeState() == CFade::STATE_FADENONE)
	{ // ランキングに遷移
		CManager::GetFade()->SetFade(CFade::TYPE_ALPHA, SCREEN_CENTER, COLOR_WHITE, CScene::MODE_RANKING);
		if (CManager::GetEnableObline() == true)
		{
			CManager::GetRankingOnline()->Set(CManager::GetPopcornManager()->GetScore());
		}
		else
		{
			CManager::GetRankingOffline()->Set(CManager::GetPopcornManager()->GetScore());
		}
		CManager::GetSound()->Play(CSound::SE_ENTER);
	}
}

//=============================
// 描画処理
//=============================
void CResult::Draw(void)
{
}