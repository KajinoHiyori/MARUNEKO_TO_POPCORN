//==========================================
// 
// リザルト処理[result.h]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
#ifndef _RESULT_H_
#define _RESULT_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"

//=============================
// マクロ定義
//=============================
#define MAX_RESULTWALL	(128)	// 壁の最大数

//=============================
// 前方宣言
//=============================
class CPlayer;		// プレイヤークラス
class CField;		// フィールドクラス
class CWall;		// 壁クラス
class CResultUI;	// リザルトUIクラス

//=============================
// リザルトクラス
//=============================
class CResult : public CScene
{
public:
	// リザルトの状態
	typedef enum 
	{
		STATE_NONE = 0,	// 初期化
		STATE_STAGING,	// 演出
		STATE_DISP,		// 表示
		STATE_MAX
	}STATE;

	CResult(MODE mode);
	~CResult();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetState(STATE state) { m_state = state; }
	STATE GetState(void) { return m_state; }
	static CPlayer* GetPlayer(void) { return m_pPlayer; }
	static CField* GetField(void) { return m_pField; }
	static CWall* GetWall(int nIdx){ return m_apWall[nIdx]; }
	static CResultUI* GetResultUI(void) { return m_pResultUI; }

private:
	static CPlayer* m_pPlayer;		// プレイヤークラスへのポインタ
	static CField* m_pField;		// フィールドへのポインタ
	static CWall* m_apWall[MAX_RESULTWALL];		// 壁へのポインタ
	static CResultUI* m_pResultUI;	// リザルトUI
	STATE m_state;					// 状態管理
};
#endif