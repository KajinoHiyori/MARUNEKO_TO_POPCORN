//==========================================
// 
// タイトルUI管理処理[title_ui.h]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
#ifndef _TITLE_UI_H_
#define _TITLE_UI_H_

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
class CPolygon2D;	// ポリゴン2Dクラス

//=============================
// タイトルUIクラス
//=============================
class CTitleUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_LOGO = 0,	// TITLE
		TYPE_START,		// START
		TYPE_MAX
	}TYPE;

	// 状態管理
	typedef enum
	{
		STATE_APPEAR = 0,	// 出現
		STATE_WAIT,			// 待機
		STATE_MAX
	}STATE;

	CTitleUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CTitleUI();
	static CTitleUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
	STATE GetState(void) { return m_state; }

private:
	void StateManager(void);
	void UpdateAppear(void);
	CPolygon2D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	STATE m_state;	// 状態
	int m_nCntState;	// ステート管理
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
};

#endif // !_TITLE_UI_H_
