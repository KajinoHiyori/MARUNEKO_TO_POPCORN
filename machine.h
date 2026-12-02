//========================================================
// 
// 回収マシン処理[machine.h]
// Author : Kajino Hiyori _Create2026/10/19
//
//========================================================
#ifndef _MACHINE_H_
#define	_MACHINE_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CField;	// フィールドクラス

//=============================
// 回収マシンクラス
//=============================
class CMachine : public CObjectX
{
public:
	typedef enum
	{
		STATE_WAIT = -1,	// 待機中
		STATE_DOWN,		// 降下中
		STATE_LEFT,		// 左へ移動[収穫判定アリ]
		STATE_UP,		// 上昇中
		STATE_RIGHT,	// 右へ移動
		STATE_MAX
	}STATE;
	static CMachine* Create(void);
	CMachine(CObject::PRIORITY priority = CObject::PRIORITY_EVENTS);
	~CMachine();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	void CollisionCorn(void);
	void StateManager(void);
	void UpdateStateWait(void);
	void UpdateStateDown(void);
	void UpdateStateLeft(void);
	void UpdateStateUp(void);
	void UpdateStateRight(void);
	void Move(void);
	static const char* m_pFileName;	// 共有モデル名
	static int m_nNumAll;	// 総数
	D3DXVECTOR3 m_move;	// 移動量
	STATE m_state;		// ステート管理
	int m_nStateCounter;	// ステートカウンター
	int m_nTime;		// 処理時間
	float m_fWidth;		// 幅
	float m_fDepth;	// 奥行き
	D3DXVECTOR3 m_posDest;	// 次の目的地を設定
	D3DXVECTOR3 m_aPoint[STATE_MAX];	// 各目的地のポイントを設定
};
#endif
