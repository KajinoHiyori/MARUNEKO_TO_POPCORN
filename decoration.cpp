//==========================================
// 
// 飾り処理[smoke.h]
// Author : Kajino Hiyori _Create2026/10/27~
// 
//==========================================
//=============================
// インクルードファイル
//=============================
#include "decoration.h"
#include "polygon3D.h"
#include "objectX.h"
#include "manager.h"
#include "texture.h"

//=============================
// マクロ定義
//=============================
#define WALLS_RATE		(1.0f)		// 壁/柱の拡大率
#define WALL_SIZE		(600.0f * WALLS_RATE)	// 壁のサイズ
#define PIRRAR_SIZE		(168.0f * WALLS_RATE)	// 柱のサイズ
#define LEFTWALL_POS	(D3DXVECTOR3(-500.0f, -125.0f, -500.0f - PIRRAR_SIZE))	// 左の壁の位置
#define RIGHTWALL_POS	(D3DXVECTOR3(-LEFTWALL_POS.x, LEFTWALL_POS.y, LEFTWALL_POS.z))	// 右の壁の位置
#define LEFTPILLAR_POS	(LEFTWALL_POS)	// 左の柱の位置
#define LEFTPILLAR_ROT	(D3DXVECTOR3(0.0f, -HALF_D3DXPI, 0.0f))	// 左の柱の角度
#define RIGHTPILLAR_POS	(RIGHTWALL_POS)	// 右の柱の位置
#define RIGHTPILLAR_ROT	(D3DXVECTOR3(0.0f, HALF_D3DXPI, 0.0f))	// 右の柱の角度
#define SHELF_POS		(D3DXVECTOR3(0.0f, -125.0f, -550.0f))	// 棚の位置


//=============================
// 静的メンバ変数
//=============================
const char* CDecoration::m_apPolygonName[CDecoration::POLYGON3D_MAX] =
{
	"data\\TEXTURE\\wall000.jpg",	// 左の壁
	"data\\TEXTURE\\wall001.jpg",	// 右の壁
	"data\\TEXTURE\\wall002.jpg",	// 左の柱
	"data\\TEXTURE\\wall002.jpg",	// 右の柱
};
const char* CDecoration::m_apModelName[CDecoration::MODELX_MAX] =
{
	"data\\MODEL\\decoration\\shelf.x",	// 棚
};

//=============================
// コンストラクタ
//=============================
CDecoration::CDecoration(CObject::PRIORITY priority) : CObject(priority)
{
	// 値のクリア
	for (int nCntPolygon = 0; nCntPolygon < POLYGON3D_MAX; nCntPolygon++)
	{
		m_apPolygon3D[nCntPolygon] = NULL;
	}

	for (int nCntModel = 0; nCntModel < MODELX_MAX; nCntModel++)
	{
		m_apObjX[nCntModel] = NULL;
	}
}

//=============================
// デストラクタ
//=============================
CDecoration::~CDecoration()
{

}

//=============================
// 生成処理
//=============================
CDecoration* CDecoration::Create(void)
{
	CDecoration* pDecoration = NULL;	// オブジェクトへのポインタを用意
	if (pDecoration == NULL)
	{ // NULLが設定できている場合
		pDecoration = new CDecoration;
		if (pDecoration != NULL)
		{ // インスタンス生成に成功した場合
			// 初期化処理
			pDecoration->Init();

			return pDecoration;
		}
	}
	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CDecoration::Init(void)
{
	CTexture* pTexture = CManager::GetTexture();

	// 壁の用意
	for (int nCntPolygon = 0; nCntPolygon < POLYGON3D_MAX; nCntPolygon++)
	{
		if (m_apPolygon3D[nCntPolygon] != NULL) continue;
		
		switch (nCntPolygon)
		{
		case POLYGON3D_WALLLEFT:	// 左の壁
			m_apPolygon3D[nCntPolygon] = CPolygon3D::Create(LEFTWALL_POS, INIT_D3DVEC3, COLOR_WHITE, WALL_SIZE, WALL_SIZE, CPolygon3D::RIGHT_BUTTON);
			break;

		case POLYGON3D_WALLRIGHT:	// 右の壁
			m_apPolygon3D[nCntPolygon] = CPolygon3D::Create(RIGHTWALL_POS, INIT_D3DVEC3, COLOR_WHITE, WALL_SIZE, WALL_SIZE, CPolygon3D::LEFT_BUTTON);
			break;

		case POLYGON3D_PILLARLEFT:	// 左の柱
			m_apPolygon3D[nCntPolygon] = CPolygon3D::Create(LEFTPILLAR_POS, LEFTPILLAR_ROT, COLOR_WHITE, PIRRAR_SIZE, WALL_SIZE, CPolygon3D::LEFT_BUTTON);
			break;

		case POLYGON3D_PILLARRIGHT:	// 左の柱
			m_apPolygon3D[nCntPolygon] = CPolygon3D::Create(RIGHTPILLAR_POS, RIGHTPILLAR_ROT, COLOR_WHITE, PIRRAR_SIZE, WALL_SIZE, CPolygon3D::RIGHT_BUTTON);
			break;
		}
		// テクスチャ指定
		m_apPolygon3D[nCntPolygon]->SetTextureIdx(pTexture->Register(m_apPolygonName[nCntPolygon]));
	}

	// モデルの用意
	for (int nCntModel = 0; nCntModel < MODELX_MAX; nCntModel++)
	{
		if (m_apObjX[nCntModel] != NULL) continue;
		m_apObjX[nCntModel] = CObjectX::Create(SHELF_POS, INIT_D3DVEC3, m_apModelName[nCntModel]);
	}

	return S_OK;
}

//=============================
// 終了処理
//=============================
void CDecoration::Uninit(void)
{
	for (int nCntPolygon = 0; nCntPolygon < POLYGON3D_MAX; nCntPolygon++)
	{
		if (m_apPolygon3D[nCntPolygon] == NULL) continue;
		m_apPolygon3D[nCntPolygon]->Uninit();
		m_apPolygon3D[nCntPolygon] = NULL;
	}
	for (int nCntModel = 0; nCntModel < MODELX_MAX; nCntModel++)
	{
		m_apObjX[nCntModel] = NULL;
	}
}

//=============================
// 更新処理
//=============================
void CDecoration::Update(void)
{

}

//=============================
// 描画処理
//=============================
void CDecoration::Draw(void)
{
	for (int nCntPolygon = 0; nCntPolygon < POLYGON3D_MAX; nCntPolygon++)
	{
		if (m_apPolygon3D[nCntPolygon] == NULL) continue;
		m_apPolygon3D[nCntPolygon]->Draw();
	}
}
