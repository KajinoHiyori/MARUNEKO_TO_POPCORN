//========================================================
// 
// ポップコーン処理[popcornmanager.h]
// Author : Kajino Hiyori _Create2026/10/19
//
//========================================================
#ifndef _POPCORN_MANAGER_H_
#define	_POPCORN_MANAGER_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"

//=============================
// マクロ定義
//=============================
#define NUM_POPCORN	(99)	// 生産最大個数

//=============================
// 前方宣言
//=============================

//=============================
// ポップコーンクラス
//=============================
class CPopCornManager
{
public:
	static CPopCornManager* Create(void);
	CPopCornManager();
	~CPopCornManager();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	int GetFreshCorn(void) { return m_nFreshCorn; }
	int GetNormalCorn(void) { return m_nNormalCorn; }
	int GetDamageCorn(void) { return m_nDamageCorn; }
	int GetPopcorn(void) { return m_nPopcorn; }
	int GetConfectionary(void) { return m_nConfectionery; }
	int GetScore(void);
	void Reset(void);
	void AddFreshCorn(int nAdd);
	void AddNormalCorn(int nAdd);
	void AddDamageCorn(int nAdd);

private:
	void NumPopcornManager(void);
	int m_nFreshCorn;		// 採れたてで回収されたコーン数
	int m_nNormalCorn;		// 傷ナシで回収されたコーン数
	int m_nDamageCorn;		// 傷アリで回収されたコーン数
	int m_nPopcorn;			// ポップコーン総数
	int m_nConfectionery;	// 生産数管理
	int m_nScore;			// スコア
};
#endif
