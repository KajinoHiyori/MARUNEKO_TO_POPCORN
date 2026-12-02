//==========================================
// 
// 飾り処理[smoke.h]
// Author : Kajino Hiyori _Create2026/10/27~
// 
//==========================================
#ifndef _DECORATION_H_
#define _DECORATION_H_
//=============================
// インクルードファイル
//=============================
#include "object.h"
#include "main.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CPolygon3D;	// ポリゴンクラス
class CObjectX;		// オブジェクトクラス

//=============================
// 飾りクラス
//=============================
class CDecoration : public CObject
{
public:
	CDecoration(CObject::PRIORITY priority = PRIORITY_EVENTS);
	~CDecoration();
	static CDecoration* Create(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) {}
private:
	// 板ポリゴンの飾りの種類
	typedef enum
	{
		POLYGON3D_WALLLEFT = 0,	// 左の壁
		POLYGON3D_WALLRIGHT,	// 右の壁
		POLYGON3D_PILLARLEFT,	// 左の柱
		POLYGON3D_PILLARRIGHT,	// 右の柱
		POLYGON3D_MAX
	}POLYGON3D;
	CPolygon3D* m_apPolygon3D[POLYGON3D_MAX];	// 板ポリゴン情報
	static const char* m_apPolygonName[POLYGON3D_MAX];	// ポリゴンテクスチャ情報

	// モデルの飾りの種類
	typedef enum
	{
		MODELX_SHELF = 0,	// 棚
		MODELX_MAX
	}MODELX;
	CObjectX* m_apObjX[MODELX_MAX];	// モデル情報
	static const char* m_apModelName[MODELX_MAX];	// モデルパス情報
};

#endif // !_DECORATION_H_