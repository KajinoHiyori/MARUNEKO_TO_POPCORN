//==========================================
// 
// タイトル処理[title.h]
// Author : Kajino Hiyori _Create2026/07/30
// 
//==========================================
#ifndef _TITLE_H_
#define _TITLE_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"

//=============================
// マクロ定義
//=============================
#define MAX_TITLEWALL	(128)	// 壁の最大数

//=============================
// 前方宣言
//=============================
class CTitleUI;	// タイトルUIクラス
class CField;		// フィールドクラス
class CWall;		// 壁クラス

//=============================
// タイトルクラス
//=============================
class CTitle : public CScene
{
public:
	CTitle(MODE mode);
	~CTitle();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	static CField* GetField(void) { return m_pField; }
	static CWall* GetWall(int nIdx) { return m_apWall[nIdx]; }
	static CTitleUI* GetTitleUI(void) { return m_pTitleUI; }

private:
	static CField* m_pField;		// フィールドへのポインタ
	static CWall* m_apWall[MAX_TITLEWALL];		// 壁へのポインタ
	static CTitleUI* m_pTitleUI;	// タイトルUIへのポインタ
	int m_nCounter;		// 次に遷移するまでの間隔をカウント
};
#endif