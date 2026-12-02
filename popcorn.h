//==========================================
// 
// ポップコーン処理[popcorn.h]
// Author : Kajino Hiyori _Create2026/09/28~
// 
//==========================================
#ifndef _POPCORN_H_
#define _POPCORN_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"
#include "shadow.h"

//=============================
// マクロ定義
//=============================
#define MAX_POPCORN	(16)	// ポップコーンの種類の最大数
#define POPCORN_HEIGHT		(-125.0f)	// ポップコーン高度
#define POPCORN_DEPTH		(-550.0f)	// ポップコーン奥行き

//=============================
// 前方宣言
//=============================
class CField;		// フィールドクラス
class CWall;	// 壁クラス

//=============================
// ポップコーンクラス
//=============================
class CPopcorn : public CObjectX
{
public:
	typedef enum
	{
		STATE_NONE = 0,		// 通常状態
		STATE_APEAR,		// 出現状態
		STATE_MAX
	}STATE;

	CPopcorn(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CPopcorn();
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, int Type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	void SetSize(D3DXVECTOR3 scale) { CObjectX::SetScale(scale); }
	D3DXVECTOR3 GetScale(void) { return CObjectX::GetScale(); }
	void SetState(STATE state) { m_state = state; m_nStateCounter = 0; }
	STATE GetState(void) { return m_state; }
	static CPopcorn* Create(D3DXVECTOR3 pos, int Type);
	static int GetNumAll(void) { return m_nNumAll; }
	static void LoadPopcornInfo(const char* pFileName);
	static void LoadScripts(const char* pFileName);

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	void Move(void);
	D3DXVECTOR3	m_posOld;			// モデルの1フレーム前の位置
	D3DXVECTOR3	m_move;				// モデルの移動量
	D3DXVECTOR3 m_posDest;			// 目的地
	STATE m_state;					// 状態
	int m_nStateCounter;			// ステートカウンター
	static int m_nNumAll;			// ポップコーンの総数
	static char m_aModelName[MAX_POPCORN][MAX_STRING];	// モデル名
	static float m_aTypeScale[MAX_POPCORN];		// ポップコーンごとの拡大率
};

#endif