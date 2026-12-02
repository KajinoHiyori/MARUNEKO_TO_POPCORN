//==========================================
// 
// ランキングデータ管理処理[ranking_online.h]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
#ifndef _RANKING_ONLINE_H_
#define _RANKING_ONLINE_H_
//=============================
// インクルードファイル
//=============================
#include "main.h"
#include "manager.h"
#include "protocol_ranking.h"

//=============================
// マクロ定義
//=============================


//=============================
// 前方宣言
//=============================
class CTCPClient;	// クライアントクラス

//=============================
// ランキングクラス
//=============================
class CRankingOnline
{
public:
	CRankingOnline(void);
	~CRankingOnline();
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	void Set(int nData);
	void Get(int* pData);
	static CTCPClient* GetTcpClient(void) { return m_pTcpCliant; }

private:
	bool Connect(void);
	int m_aScore[DISP_RANKING];		// スコアを格納
	static CTCPClient* m_pTcpCliant;	// クライアントクラス
};
#endif