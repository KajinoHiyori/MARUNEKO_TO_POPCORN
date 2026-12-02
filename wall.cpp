//==========================================
// 
// 壁処理[wall.h]
// Author : Kajino Hiyori _Create2026/09/28~
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "input.h"
#include "manager.h"
#include "renderer.h"
#include "texture.h"
#include "scene.h"
#include "game.h"
#include "wall.h"
#include "camera.h"
#include "debugproc.h"
#include "loadscripts.h"

//=============================
// マクロ定義
//=============================
#define WALL_SIZE			(300.0f)						// 壁サイズ
#define SCROLL_00			(0.001f)	// レイヤー0のスクロール速度
#define SCROLL_01			(0.0005f)	// レイヤー1のスクロール速度
#define WALL_TEXTURE		("data\\TEXTURE\\wall000.jpg")	// 壁テクスチャ
#define NUMWALL				("NUMWALL")	// NUMWALL
#define WALLSET				("WALLSET")	// WALLSET
#define END_WALLSET			("END_WALLSET")	// END_WALLSET
#define INDEX				("INDEX")	// INDEX
#define TEXTURENAME			("TEXTURENAME")	// TEXTURENAME
#define POS					("POS")		// POS
#define ROT					("ROT")		// ROT
#define WIDTH				("WIDTH")	// WIDTH
#define HEIGHT				("HEIGHT")	// HEIGHT

//=============================
// 静的メンバ変数宣言
//=============================
int CWall::m_nNumAll = 0;

//=============================
// コンストラクタ
//=============================
CWall::CWall(CObject::PRIORITY priority): CObjectWall(priority)
{
	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CWall::~CWall()
{

}

//=============================
// 壁生成処理
//=============================
CWall* CWall::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fHeight)
{
	CWall* pWall = NULL;

	if (pWall == NULL)
	{
		pWall = new CWall;	// インスタンス生成
		
		if (pWall != NULL)
		{ // インスタンス生成に成功
			// 壁の初期化処理
			pWall->Init(pos, rot, fWidth, fHeight);

			return pWall;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 壁生成処理
//=============================
CWall* CWall::Create(const char* pFileName, int nIdx)
{
	CWall* pWall = NULL;

	if (pWall == NULL)
	{
		pWall = new CWall;	// インスタンス生成

		if (pWall != NULL)
		{ // インスタンス生成に成功
			// スクリプト読み込み
			pWall->LoadScripts(pFileName, nIdx);

			return pWall;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}


//=============================
// 初期化処理
//=============================
HRESULT CWall::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot, float fWidth, float fHeight)
{
	// オブジェクトにタイプを指定
	CObjectWall::Init(pos, rot, COLOR_WHITE, fWidth, fHeight, CObjectWall::LEFT_BUTTON);
	CObjectWall::SetType(CObject::TYPE_WALL);
	
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CWall::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// 3Dオブジェクトの終了処理
	CObjectWall::Uninit();
}

//=============================
// 更新処理
//=============================
void CWall::Update(void)
{
	// 3Dオブジェクトの更新処理
	CObjectWall::Update();
}

//=============================
// 描画処理
//=============================
void CWall::Draw(void)
{
	// 3Dオブジェクトの描画処理
	CObjectWall::Draw();
}
//=============================
// 壁の総数を取得
//=============================
int CWall::LoadNumAll(const char* pFileName)
{
	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]
	int nMax = 0;	// 壁の総数

	// ファイルを開く
	FILE* pFile = fopen(pFileName, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return 0;
	}

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], NUMWALL) != NULL)
		{ // NUMWALLを読み込んだ
			
			nMax = pLoadScripts->LoadInt(&aStringCopy[0]);
			bLoadEnd = true;
		}
	} while (bLoadEnd == false);

	// スクリプト破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	return nMax;
}

//=============================
// 外部ファイル読み込み処理
//=============================
HRESULT CWall::LoadScripts(const char* pFileName, int nIdx)
{
	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]

	char aTextureName[MAX_STRING];	// モデル名
	memset(&aTextureName[0], 0, sizeof aTextureName);
	D3DXVECTOR3 pos = INIT_D3DVEC3;	// 位置
	D3DXVECTOR3 rot = INIT_D3DVEC3;	// 向き
	float fWidth = 0.0f;	// 幅
	float fHeight = 0.0f;	// 高さ

	// ファイルを開く
	FILE* pFile = fopen(pFileName, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return E_FAIL;
	}

	do
	{
		// 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], WALLSET) != NULL)
		{ // WALLSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り
				
				if (strstr(&aStringCopy[0], INDEX) != NULL)
				{ // INDEXを読み込んだ
					int nLoadIdx = pLoadScripts->LoadInt(&aStringCopy[0]);
					if (nLoadIdx != nIdx)
					{ // 異なるインデックスを読み込んだ場合次のWALLSETを探す
						break;
					}
				}
				if (strstr(&aStringCopy[0], TEXTURENAME) != NULL)
				{ // TEXTURENAMEを読み込んだ
					pLoadScripts->LoadFileName(&aStringCopy[0]);
					memcpy(&aTextureName[0], &aStringCopy[0], sizeof aStringCopy);
				}
				if (strstr(&aStringCopy[0], POS) != NULL)
				{ // POSを読み込んだ
					pos = pLoadScripts->LoadVector3(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], ROT) != NULL)
				{ // ROTを読み込んだ
					rot = pLoadScripts->LoadVector3(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], WIDTH) != NULL)
				{ // WIDTHを読み込んだ
					fWidth = pLoadScripts->LoadFloat(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], HEIGHT) != NULL)
				{ // HEIGHTを読み込んだ
					fHeight = pLoadScripts->LoadFloat(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], END_WALLSET) != NULL)
				{ // END_WALLSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}
	} while (bLoadEnd == false);

	// テクスチャの取得
	CTexture* pTexture = CManager::GetTexture();

	// 3Dオブジェクトの初期化
	Init(pos, rot, fWidth, fHeight);
	SetTextureIdx(CManager::GetTexture()->Register("data\\TEXTURE\\multiTexture\\bg000.jpg"));
	SetScroll(0, SCROLL_00);
	SetTextureIdx(CManager::GetTexture()->Register("data\\TEXTURE\\multiTexture\\bg001.jpg"));
	SetScroll(1, SCROLL_01);

	// スクリプト破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	return S_OK;
}
