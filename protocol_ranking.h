//====================================================
// ランキング送受信プロトコル[protocol_ranking.h]
// Create : 2026/06/24
//====================================================
#ifndef _PROTOCOL_RANKING_H_
#define _PROTOCOL_RANKING_H_

//=====================================
// 通信定義
//=====================================
typedef enum
{
	COMMAND_TYPE_NONE = 0,
	COMMAND_TYPE_SET_RANKING,	// ランキング設定
	COMMAND_TYPE_GET_RANKING,	// ランキング取得
	COMMAND_TYPE_MAX
}COMMAND_TYPE;
#define SEND_DATA	(256)	// 送受信するデータ量
#define ONLINE_IP	("127.0.0.1")	// IP
#define ONLINE_PORT	(22333)			// ポート番号
#define MAX_RANKING		(5)	// ランキングに保存される最大数
#define DISP_RANKING	(MAX_RANKING + 1)	// 表示されるランキング数[上位MAX_RANKING個 + 自身のスコア]
#define DIGIT_RANKING	(8)	// ランキングの桁数

#endif
