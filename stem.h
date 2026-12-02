//==========================================
// 
// トウモロコシの茎処理[stem.h]
// Author : Kajino Hiyori _Create2026/09/28~
// 
//==========================================
#ifndef _STEM_H_
#define _STEM_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "loadscripts.h"

//=============================
// マクロ定義
//=============================
#define MAX_STEM	(16)	// トウモロコシの茎の種類の最大数
#define ENABLE_LINE		// ライン状にオブジェクト配置
#undef	ENABLE_LINE		// ENABLE_STAGESETを無効化

//=============================
// 前方宣言
//=============================
class CField;		// フィールドクラス
class CWall;	// 壁クラス
class CPlayer;	// プレイヤークラス

//=============================
// トウモロコシの茎クラス
//=============================
class CStem : public CObjectX
{
public:
#ifndef ENABLE_FILEX
	// モデル情報
	typedef struct
	{
		bool			bInfoSet;	// 情報の設定情報
		D3DXVECTOR3		vtxMin;		// モデルの大きさ(最小)
		D3DXVECTOR3		vtxMax;		// モデルの大きさ(最大)
		LPD3DXMESH		pMesh;		// メッシュ(頂点情報)へのポインタ
		LPD3DXBUFFER	pBuffMat;	// マテリアルへのポインタ
		DWORD			dwNumMat;	// マテリアルの数
		bool			bScale;		// スケール変更を行うかを管理
		D3DXVECTOR3		scl;		// 拡大率
		int				aIdxTexture[MAX_MAT];	// テクスチャインデックス
	}MODELINFO;
#endif
	// 状態管理
	typedef enum
	{
		STATE_NONE = 0,	// 通常状態
		STATE_APPEAR,	// 出現
		STATE_MAX
	}STATE;

	CStem(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CStem();
	static CStem* Create(D3DXVECTOR3 pos, D3DXVECTOR3 scale, int Type);
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 scale, int Type);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { CObjectX::SetPosition(pos); }
	D3DXVECTOR3 GetPosition(void) { return CObjectX::GetPosition(); }
	void SetSize(D3DXVECTOR3 scale) { CObjectX::SetScale(scale); }
	D3DXVECTOR3 GetScale(void) { return CObjectX::GetScale(); }
	float GetSize(void) { return m_fSize; }
	STATE GetState(void) { return m_state; }
	static int GetNumAll(void) { return m_nNumAll; }
	static void LoadStemInfo(const char* pFileName);
	static void LoadSetting(const char* pFileName, float fWidth, float fDepth);
	static void LoadScripts(const char* pFileName, float fWidth, float fDepth);
	static void Reset(float fWidth, float fDepth);
	static void ResetResult(float fWidth, float fDepth);
	static void ResetTutoral(float fWidth, float fDepth);

private:
	void UpdateTitle(void);
	void UpdateGame(void);
	void UpdateTutoral(void);
	void UpdateResult(void);
	void UpdateRanking(void);
	void CollisionField(CField* pField);
	void CollisionBlock(void);
	void CollisionWall(CWall* pWall);
	void CollisionPlayer(CPlayer* pPlayer);
	void Swaying(void);
	void RotManager(void);
	void StateManager(CField* pField);
	static void SetModelInfo(CStem* pStem);
	static bool CollisionSetter(D3DXVECTOR3 pos, float fSize);
	D3DXVECTOR3	m_posOld;			// モデルの1フレーム前の位置
	D3DXVECTOR3	m_move;				// モデルの移動量
	D3DXVECTOR3 m_rotDef;			// 設定時の角度
	D3DXVECTOR3 m_rotDest;			// 目的の角度
	float m_fSize;					// モデルの大きさ
	float m_fSwayCounter;			// そよぐ間隔を管理
	int m_nSway;					// そよぎ状態管理
	STATE m_state;					// ステート管理
	int m_nStateCounter;			// ステートカウンター
	bool m_bLand;					// 接地判定
	static int m_nLine;			// 列管理
	static int m_nNumAll;		// トウモロコシの茎の総数
	static char m_aModelName[MAX_STEM][MAX_STRING];	// モデル名
	static float m_aTypeScale[MAX_STEM];		// トウモロコシの茎ごとの拡大率
#ifndef ENABLE_FILEX
	static MODELINFO m_modelInfo;				// モデル情報
#endif
};

#endif