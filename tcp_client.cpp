//====================================================
// 通信処理のクラス化(クライアント側)[tcp_client.cpp]
// Create : 2026/05/13
//====================================================
//=====================================
// インクルードファイル
//=====================================
#include "tcp_client.h"

//=====================================
// コンストラクタ
//=====================================
CTCPClient::CTCPClient()
{
#ifdef ENABLE_ONLINE

	m_Sock = INVALID_SOCKET;
#endif
}

//=====================================
// デストラクタ
//=====================================
CTCPClient::~CTCPClient()
{

}

//=====================================
// 初期化処理
//=====================================
bool CTCPClient::Init(SOCKET socket)
{
#ifdef ENABLE_ONLINE
	m_Sock = socket;
#endif
	return true;
}

//=====================================
// 初期化処理
//=====================================
bool CTCPClient::Init(char* aIP, int nPort)
{
#ifdef ENABLE_ONLINE
	m_Sock = socket(AF_INET, SOCK_STREAM, 0);	// socket = ソケット作成関数
	if (m_Sock == INVALID_SOCKET)
	{ // ソケット作成に失敗
		return false;
	}

	struct sockaddr_in addr;		// 接続受付
	addr.sin_family = AF_INET;
	addr.sin_port = htons(nPort);	// 接続先ポート番号
	addr.sin_addr.S_un.S_addr = inet_addr(&aIP[0]);	// 接続先IPアドレス

	// サーバーに接続
	if (connect(m_Sock, (struct sockaddr*)&addr, sizeof(addr)) != 0)
	{ // 接続に失敗
		return false;
	}
	return true;
#endif

	return false;
}

//=====================================
// 終了処理
//=====================================
void CTCPClient::Uninit(void)
{
#ifdef ENABLE_ONLINE
	// 接続切断
	// サーバーとの接続を閉じる
	closesocket(m_Sock);
	m_Sock = INVALID_SOCKET;	// 初期化
#endif
}
