//==========================================
// 
// ランキングUI管理処理[ranking_ui.h]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
#ifndef _RANKING_UI_H_
#define _RANKING_UI_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "object.h"
#include "ranking_online.h"

//=============================
// マクロ定義
//=============================
#define RANING_HEIGHT	(20.0f)	// 隙間を空ける

//=============================
// 前方宣言
//=============================
class CNumber2D;	// 数字クラス

//=============================
// ランキングUIクラス
//=============================
class CRankingUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_RANKING = 0,	// RANKING
		TYPE_1ST,			// 1ST
		TYPE_2ND,			// 2ND
		TYPE_3RD,			// 3RD
		TYPE_4TH,			// 4TH
		TYPE_5TH,			// 5TH
		TYPE_YOURS,			// YOURS
		TYPE_MAX
	}TYPE;
	CRankingUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CRankingUI();
	static CRankingUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	void Set(void);
	D3DXVECTOR3 m_posHead;	// 生成基準位置
	CNumber2D* m_apNumber[DISP_RANKING][DIGIT_RANKING];	// 数字ポリゴン[プレイヤー自身のスコアも追加で表示]
	int m_aScore[DISP_RANKING];	// スコア格納
	int m_nLatest;	// 最新のスコア
	CPolygon2D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
};

#endif // !_RANKING_UI_H_
