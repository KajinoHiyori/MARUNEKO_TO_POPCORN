//==========================================
// 
// ゲームUI管理処理[game_ui.h]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
#ifndef _GAME_UI_H_
#define _GAME_UI_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CNumber2D;	// 数字2Dクラス
class CPolygon2D;	// ポリゴン2Dクラス

//=============================
// ゲームUIクラス
//=============================
class CGameUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_GO = 0,	// GO
		TYPE_FINISH,	// FINISH
		TYPE_PRESSANY,	// Press Any key
		TYPE_MAX
	}TYPE;

	// 状態管理
	typedef enum
	{
		STATE_NONE = -1,	// ゲーム中
		STATE_STARTER,		// 開始
		STATE_FINISHER,		// 終了
		STATE_MAX
	}STATE;

	CGameUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CGameUI();
	static CGameUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	void SetState(STATE state) { m_state = state; }
	STATE GetState(void) { return m_state; }

private:
	void StateManager(void);
	void UpdateStarter(void);
	void UpdateFinisher(void);
	CPolygon2D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	CNumber2D* m_pNumber2D;		// 数字情報
	STATE m_state;	// 状態
	int m_nCountDown;	// カウントダウン
	int m_nCntState;	// ステート管理
	bool m_bDispNum;	// 数字の表示管理
	bool m_bDispGo;		// GOの表示管理
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
};

#endif // !_GAME_UI_H_
