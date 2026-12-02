//==========================================
// 
// トウモロコシ処理[corn.h]
// Author : Kajino Hiyori _Create2026/09/28~
// 
//==========================================
#ifndef _CORN_H_
#define _CORN_H_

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
#define MAX_CORN	(16)	// トウモロコシの種類の最大数

//=============================
// 前方宣言
//=============================
class CField;		// フィールドクラス
class CWall;	// 壁クラス

//=============================
// トウモロコシクラス
//=============================
class CCorn : public CObjectX
{
public:
	typedef enum
	{
		STATE_NONE = 0,		// 通常状態
		STATE_APEAR,		// 出現状態
		STATE_DAMAGENONE,	// ダメージ待機
		STATE_DAMAGE,		// ダメージ状態
		STATE_MAX
	}STATE;

	// 色の変更[出現時のみ適応]
	typedef enum
	{
		COLORCHANGER_NONE = -1,
		ADDBLUE,	// B++
		DISRED,		// R--
		ADDGREEN,	// G++
		DISBLUE,	// B--
		ADDRED,		// R++
		DISGREEN,	// G--
		COLORCHANGER_MAX
	}COLORCHANGER;

	CCorn(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CCorn();
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, int Type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	void SetSize(D3DXVECTOR3 scale) { CObjectX::SetScale(scale); }
	D3DXVECTOR3 GetScale(void) { return CObjectX::GetScale(); }
	float GetSize(void) { return m_fSize; }
	bool GetJump(void) { return m_bJump; }
	void SetState(STATE state) { m_state = state; m_nStateCounter = 0; }
	STATE GetState(void) { return m_state; }
	void SetTransportation(bool bTrans) { m_bTransportation = bTrans; }
	bool GetTransportation(void) { return m_bTransportation; }
	static CCorn* Create(D3DXVECTOR3 pos, int Type);
	static int GetNumAll(void) { return m_nNumAll; }
	static void LoadCornInfo(const char* pFileName);
	static void LoadScripts(const char* pFileName);
	void Release(void) { CObjectX::Release(); m_pShadow->Release(); }

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateResult(void);
	void CollisionField(CField* pField);
	void CollisionBlock(void);
	void UpdateState(void);
	void UpdateColor(void);
	void Move(void);
	void ColorChanger(void);
	void UpdateRotation(void);
	D3DXVECTOR3	m_posOld;			// モデルの1フレーム前の位置
	D3DXVECTOR3 m_posDest;			// 目的値
	D3DXVECTOR3	m_move;				// モデルの移動量
	STATE m_state;					// 状態
	int m_nStateCounter;			// ステートカウンター
	int m_nDestCounter;				// 目的地へのカウンター
	bool m_bJump;					// ジャンプフラグ
	float m_fSize;					// モデルの大きさ
	bool m_bColirChange;			// 色変更[true : 通常色 / false : 変更色]
	bool m_bTransportation;			// 運搬状態[true : 運搬中 / false : 待機中]
	CShadow* m_pShadow;				// 影情報
	COLORCHANGER	m_colorChenger;	// 色の自動変更
	static int m_nNumAll;			// トウモロコシの総数
	static char m_aModelName[MAX_CORN][MAX_STRING];	// モデル名
	static float m_aTypeScale[MAX_CORN];		// トウモロコシごとの拡大率
};

#endif