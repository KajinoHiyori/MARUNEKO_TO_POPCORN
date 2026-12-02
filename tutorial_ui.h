//==========================================
// 
// チュートリアルUI管理処理[tutorial_ui.h]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
#ifndef _TUTORIAL_UI_H_
#define _TUTORIAL_UI_H_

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
class CPolygon3D;	// ポリゴン2Dクラス

//=============================
// チュートリアルUIクラス
//=============================
class CTutorialUI : public CObject
{
public:
	// UIの種類
	typedef enum
	{
		TYPE_000 = 0,	// 000
		TYPE_001,	// 001
		TYPE_002,	// 002
		TYPE_003,	// 003
		TYPE_004,	// 004
		TYPE_MAX
	}TYPE;

	CTutorialUI(CObject::PRIORITY priority = CObject::PRIORITY_UI);
	~CTutorialUI();
	static CTutorialUI* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}

private:
	CPolygon3D* m_apPolygon[TYPE_MAX];	// ポリゴン情報
	static const char* m_apFileName[TYPE_MAX];	// 共有テクスチャ名
};

#endif // !_TUTORIAL_UI_H_
