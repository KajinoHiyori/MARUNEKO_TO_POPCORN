//==========================================
// 
// リザルトUI管理処理[result_ui.h]
// Author : Kajino Hiyori _Create2026/10/28
// 
//==========================================
#ifndef _RESULT_UI_H_
#define _RESULT_UI_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "corn.h"
#include "ranking_online.h"

//=============================
// マクロ定義
//=============================
#define NUMCORN_DIGIT		(4)	// コーンの幅
#define NUMPOPCORN_DIGIT	(3)	// ポップコーンの幅

//=============================
// 前方宣言
//=============================
class CNumber3D;	// 数字クラス
class CPopcorn;		// ポップコーンクラス
class CPolygonField;	// 地面と平行なポリゴン

//=============================
// ランキングUIクラス
//=============================
class CResultUI : public CObject
{
public:
	typedef enum
	{
		CORNTYPE_APPEAR = 0,	// 採れたて
		CORNTYPE_NOMAL,			// 傷ナシ
		CORNTYPE_DAMAGE,		// 傷アリ
		CORNTYPE_MAX
	}CORNTYPE;
	CResultUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CResultUI();
	static CResultUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void SetCorn(void);
	void SetPopcorn(void);
	void SetScore(void);
	CCorn* m_apCorn[CORNTYPE_MAX];	// コーン総数
	CNumber3D*	m_apNumCorn[CORNTYPE_MAX][NUMCORN_DIGIT];	// コーン数
	CPopcorn* m_pPopcorn;	// ポップコーン
	CNumber3D*	m_apNumPopcorn[NUMPOPCORN_DIGIT];	// ポップコーン数
	CPolygonField* m_pScore;	// スコアポリゴン
	CNumber3D* m_apScore[DIGIT_RANKING];	// スコア情報
	static const char* m_pScorePath;	// スコアテクスチャのパス
};

#endif // !_RESULT_UI_H_