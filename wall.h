//==========================================
// 
// 壁処理[wall.h]
// Author : Kajino Hiyori _Create2026/09/28~
// 
//==========================================
#ifndef _WALL_H_
#define _WALL_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectWall.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================

//=============================
// 壁クラス
//=============================
class CWall : public CObjectWall
{
public:
	CWall(CObject::PRIORITY priority = CObject::PRIORITY_FIELD);
	~CWall();
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fHeight);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectWall::SetPosition(pos); }
	float GetWidth(void) { return CObjectWall::GetWidth(); }
	static CWall* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fHeight);
	static CWall* Create(const char* pFileName, int nIdx);
	static int LoadNumAll(const char* pFileName);
	HRESULT LoadScripts(const char* pFileName, int nIdx);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	static int m_nNumAll;	// 壁の総数
};

#endif