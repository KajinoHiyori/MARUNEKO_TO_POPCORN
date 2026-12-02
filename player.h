//==========================================
// 
// プレイヤー処理[player.h]
// Author : Kajino Hiyori _Create2026/09/28~
// 
//==========================================
#ifndef _PLAYER_H_
#define _PLAYER_H_

//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "objectX.h"
#include "sound.h"

//=============================
// マクロ定義
//=============================

//=============================
// 前方宣言
//=============================
class CField;		// フィールドクラス
class CWall;	// 壁クラス
class CShadow;	// 影クラス

//=============================
// プレイヤークラス
//=============================
class CPlayer : public CObjectX
{
public:
	// プレイヤーの状態
	typedef enum
	{
		STATE_NONE = 0,	// 通常状態
		STATE_MAX
	}STATE;

	// プレイヤーのジャンプ状態管理
	typedef enum
	{
		JUMPSTATE_NONE = 0,		// ジャンプ中でない
		JUMPSTATE_SHORT,		// 小ジャンプ
		JUMPSTATE_MIDDLE,		// 中ジャンプ
		JUMPSTATE_FULL,			// 大ジャンプ
		JUMPSTATE_MAX
	}JUMPSTATE;

	CPlayer(CObject::PRIORITY priority = CObject::PRIORITY_CHARACTOR);
	~CPlayer();
	HRESULT Init(void) { return E_FAIL; }
	HRESULT Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	HRESULT Init(const char* pFilePath);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void SetPosition(D3DXVECTOR3 pos) { m_pos = pos; }
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	float GetSize(void) { return m_fSize; }
	float GetDentRadius(void) { return m_fDentRadius; }
	static CPlayer* Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot);
	static CPlayer* Create(const char* pFilePath);
	static int GetNumAll(void) { return m_nNumAll; }

private:
	void UpdateTutorial(void);
	void UpdateGame(void);
	void UpdateResult(void);
	void UpdateRanking(void);
	void CollisionField(CField* pField, bool bPause = false);
	void GradientManager(D3DXVECTOR3 nor);
	void CollisionWall(CWall* pWall);
	void CollisionStem(void);
	void CollisionCorn(void);
	void CollisionBlock(void);
	void Move(void);
	void Jump(CField* pField);
	void Scale(void);
	void Rotate(void);
	void AutoRotate(void);
	HRESULT LoadScripts(const char* pFileName);
	static void CornSoundManager(void);
	static void CornSoundPlay(void);
	D3DXMATRIX m_mtxRot;			// 回転マトリックス
	D3DXQUATERNION m_quat;			// クォータニオン
	D3DXVECTOR3 m_vecAxis;			// 回転軸
	D3DXVECTOR3 m_vecAxisOld;		// 1フレーム前の回転軸
	D3DXVECTOR3 m_vecAxisDest;		// 回転軸目的値
	D3DXVECTOR3 m_vecAxisDestOld;	// 回転軸目的値
	float m_fValueRot;				// 回転角(回転量)
	float m_fMaxValueRot;			// 回転角最大値
	D3DXVECTOR3 m_scl;				// 拡大率
	float m_fSize;					// 拡大時のサイズ
	D3DXVECTOR3 m_pos;				// 位置
	D3DXVECTOR3	m_posOld;			// モデルの1フレーム前の位置
	D3DXVECTOR3	m_move;				// モデルの移動量
	STATE m_state;					// プレイヤーの状態
	bool m_bJump;					// ジャンプフラグ
	bool m_bJumpOld;				// ジャンプフラグ
	JUMPSTATE	m_jumpState;		// ジャンプステート
	float m_fDentRadius;			// 凹ませる半径
	float m_fDentDepth;				// 凹みの深度
	bool m_bReverse;				// 反転時の回転方向管理
	int m_nJumpCounter;				// ジャンプカウンター
	int m_nMaxJump;					// ジャンプ値の設定
	CShadow* m_pShadow;				// 影情報
	float m_fAuto;					// 自動旋回
	static int m_nNumAll;			// プレイヤーの総数
	static bool m_bSoundUse[NUM_CORNSOUND];	// サウンドの使用状況
	static int m_nSoundCounter[NUM_CORNSOUND];	// サウンドの使用状況
};

#endif