//====================================================
// 通信処理のクラス化(クライアント側)[tcp_client.h]
// Create : 2026/05/13
//====================================================
#ifndef _TCP_CLIENT_H_
#define _TCP_CLIENT_H_

//=====================================
// インクルードファイル
//=====================================
#include "main.h"
#include "manager.h"

//=====================================
// マクロ定義
//=====================================
#define MAX_IP	(64)	// IPアドレス格納時の最大文字数

//=====================================
// TCP送受信クラス
//=====================================
class CTCPClient
{
public:
	CTCPClient();
	~CTCPClient();
	bool Init(SOCKET socket);
	bool Init(char* aIP, int nPort);
	template <class T> int Send(T* data, int nNum);
	template <class T> bool Recv(T* pData, int nNum);
	void Uninit(void);
	bool Connect(void);

private:
	SOCKET m_Sock;				// 通信用ソケット
};

//=====================================
// 送信処理
//=====================================
template <class T> int CTCPClient::Send(T* data, int nNum)
{
#ifdef ENABLE_ONLINE
	const char* pData = (const char*)data;	// pDataには値のアドレスが文字列として格納されている

	int nScore = 0;
	memcpy(&nScore, &pData[1], sizeof(int));
	nScore = ntohl(nScore);
	char a = pData[0];

	if (m_Sock != INVALID_SOCKET)
	{ // 接続中
		int nSendByte = send(m_Sock, pData, sizeof(int) * 2, 0);		// 接続先に送信
		return nSendByte;
	}
	else
	{ // 切断
		return 0;
	}
#endif // ENABLE_ONLINE
	
	return 0;
}

//=====================================
// 受信処理
//=====================================
template <class T> bool CTCPClient::Recv(T* pData, int nNum)
{
#ifdef ENABLE_ONLINE
	// データの受信
	char* pChar = NULL;
	pChar = new char[sizeof(T) * nNum];
	int nRecvByte = 0;

	if (m_Sock != INVALID_SOCKET)
	{ // 接続中
		// recv(ソケットディスクリプタ, 受信データ格納先, 格納先バイト数, フラグ)				
		nRecvByte = recv(m_Sock, pChar, sizeof(T) * nNum, 0);	// データ受信待機
		if (nRecvByte < 0)
		{ // 受信失敗
			SAFE_DELETE_PLURAL(pChar);
			return false;
		}
		memcpy(pData, pChar, sizeof(T) * nNum);	// バイトコピー
		SAFE_DELETE_PLURAL(pChar);
		return true;
	}
	else
	{ // 切断
		SAFE_DELETE_PLURAL(pChar);
		return false;
	}
#endif
	return false;
}

#endif // !_TCP_CLIENT_H_
