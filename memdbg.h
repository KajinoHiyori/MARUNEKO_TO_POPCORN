//==========================================
// 
// メモリリーク管理処理[memdbg.h]
// Author : Kajino Hiyori _Create2026/10/07
// 
//==========================================
#define _CRTDBG_MAP_ALLOC        // メモリリーク検知範囲拡大マクロ
#include <stdlib.h>
#include <crtdbg.h>
#define new new(_NORMAL_BLOCK, FILE, LINE)        // メモリリーク検知new
