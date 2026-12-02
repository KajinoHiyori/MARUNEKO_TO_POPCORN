//==========================================
// 
// ランキングデータ管理処理[ranking_online.h]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "tcp_client.h"
#include "ranking_online.h"
#include "protocol_ranking.h"
#include "input.h"

//=============================
// マクロ定義
//=============================

//=============================
// 静的メンバ変数
//=============================
CTCPClient* CRankingOnline::m_pTcpCliant = NULL;	// クライアントクラス

//=============================
// コンストラクタ
//=============================
CRankingOnline::CRankingOnline(void)
{
	memset(&m_aScore[0], 0, sizeof m_aScore);
}

//=============================
// デストラクタ
//=============================
CRankingOnline::~CRankingOnline()
{

}

//=============================
// 初期化処理
//=============================
HRESULT CRankingOnline::Init(void)
{
	// クライアントの設定
	if (m_pTcpCliant == NULL)
	{
		m_pTcpCliant = new CTCPClient;
		if (m_pTcpCliant != NULL)
		{
			if (Connect() == false)
			{
				return E_FAIL;
			}
		}
	}
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CRankingOnline::Uninit(void)
{
	// クライアントの破棄
	SAFE_UNINIT(m_pTcpCliant);
}

//=============================
// 更新処理
//=============================
void CRankingOnline::Update(void)
{

}

//=============================
// 描画処理
//=============================
void CRankingOnline::Draw(void)
{

}

//=============================
// ランキングを設定
//=============================
void CRankingOnline::Set(int nData)
{
	if (Connect() == false)
	{ // 再接続判定
		return;
	}

	int nSize = (sizeof(char) + sizeof(int));
	char type = COMMAND_TYPE_SET_RANKING;

	// char配列に格納
	char aChar[SEND_DATA];
	memset(&aChar[0], 0, sizeof aChar);
	aChar[0] = type;

	// int型変数
	int Score = nData;
	int change = htonl(Score);
	memcpy(&aChar[1], &change, sizeof(int));

	// ランキングデータを送信
	m_pTcpCliant->Send(&aChar[0], sizeof nSize);
}

//=============================
// ランキング取得
//=============================
void CRankingOnline::Get(int* pData)
{
	if (Connect() == false)
	{ // 再接続判定
		return;
	}

	// 初期化処理
	char Type = COMMAND_TYPE_GET_RANKING;
	m_pTcpCliant->Send(&Type, sizeof Type);	// ランキング情報の取得を送信
	memset(&m_aScore[0], 0, DISP_RANKING);
	m_pTcpCliant->Recv(&m_aScore[0], DISP_RANKING);	// ランキングの受信

	for (int nCntRanking = 0; nCntRanking < DISP_RANKING; nCntRanking++)
	{ // 変換
		m_aScore[nCntRanking] = ntohl(m_aScore[nCntRanking]);
	}

	for (int nCntRanking = 0; nCntRanking < DISP_RANKING; nCntRanking++, pData++)
	{ // データ格納
		*pData = m_aScore[nCntRanking];
	}
}

//=============================
// 接続処理
//=============================
bool CRankingOnline::Connect(void)
{

	char aIP[MAX_IP] = {};
	strcpy(&aIP[0], ONLINE_IP);
	int nPort = ONLINE_PORT;
	// 初期化処理
	bool bConnect = m_pTcpCliant->Init(&aIP[0], nPort);
	return bConnect;
}
