//==========================================
// 
// チュートリアル処理[tutorial.h]
// Author : Kajino Hiyori _Create2026/06/29
// 
//==========================================
#ifndef _TUTORIAL_H_
#define _TUTORIAL_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"

//=============================
// マクロ定義
//=============================
#define MAX_TUTORIALWALL	(128)	// 壁の最大数

//=============================
// 前方宣言
//=============================
class CPlayer;		// プレイヤークラス
class CField;		// フィールドクラス
class CWall;		// 壁クラス
class CMachine;		// マシンクラス
class CTutorialUI;		// UIクラス

//=============================
// チュートリアルクラス
//=============================
class CTutorial : public CScene
{
public:
	CTutorial(MODE mode);
	~CTutorial();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static CPlayer* GetPlayer(void) { return m_pPlayer; }
	static CField* GetField(void) { return m_pField; }
	static CWall* GetWall(int nIdx){ return m_apWall[nIdx]; }
	static CMachine* GetMachine(void) { return m_pMachine; }
	static CTutorialUI* GetTutorialUI(void) { return m_pTutorialUI; }

private:
	static CPlayer* m_pPlayer;		// プレイヤークラスへのポインタ
	static CField* m_pField;		// フィールドへのポインタ
	static CWall* m_apWall[MAX_TUTORIALWALL];		// 壁へのポインタ
	static CMachine* m_pMachine;	// マシンクラスへのポインタ
	static CTutorialUI* m_pTutorialUI;		// UIへのポインタ
};
#endif