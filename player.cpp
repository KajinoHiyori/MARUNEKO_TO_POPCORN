//==========================================
// 
// プレイヤー処理[player.h]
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
#include "title.h"
#include "tutorial.h"
#include "game.h"
#include "result.h"
#include "ranking.h"
#include "field.h"
#include "player.h"
#include "camera.h"
#include "debugproc.h"
#include "wall.h"
#include "stem.h"
#include "block.h"
#include "particle.h"
#include "loadscripts.h"
#include "corn.h"
#include "effect.h"
#include "shadow.h"

//=============================
// マクロ定義
//=============================
#define ENABLE_GRANDIENT	// 傾斜有
#undef	ENABLE_GRANDIENT	// ENABLE_GRANDIENTを無効化
#define FANCE_SIZE				(32.0f)			// フェンスのサイズ
#define PLAYER_SPEED			(1.0f)			// 移動速度
#define JUMP_SHORT				(25.0f)				// 小ジャンプ
#define JUMP_MIDDLE				(35.0f)				// 中ジャンプ
#define JUMP_FULL				(45.0f)				// 大ジャンプ
#define JUMPLV_UP				(90)				// ジャンプの溜め時間を管理
#define CORRECTION_ROT			(0.025f)				// 回転の減衰係数
#define CORRECTION_MOVE			(0.1f)				// 移動の減衰係数
#define NOT_JUMP				(2.0f)				// ジャンプの反転を停止
#define CORRECTION_GRANDIENT	(0.05f)		// 傾斜での減衰係数
#define REVERSE_SIZE			(0.15f)				// 反転処理の余裕値
#define ROT_AXIS				(D3DXVECTOR3(0.0f, 0.0f, 0.0f))	// 回転軸
#define VALUE_ROT				(0.1f)	// 回転量
#define ROTATE_CHANGE			(0.05f)	// 回転量変更
#define SIZE					(10.0f)	// 玉のサイズ
#define SCALE					(3.0f)	// 拡大率
#define SCALE_CHANGE			(0.25f)	// 拡大率変更値
#define FIELD_NORMAL			(D3DXVECTOR3(0.0f, 1.0f, 0.0f))	// 平面情報
#define MARGINE					(0.25f)	// 当たり判定の猶予値
#define CORN_ADDSIZE			(0.25f)	// 拡大
#define CORN_PARTICLETIME		(10)	// コーンを踏みつぶした際のパーティクル時間
#define ALWAYS_PARTITCLE		(2)	// 常時発生パーティクル

#define RADIUS_SHORT	(m_fSize * 2.0f)	// 小ジャンプの半径
#define RADIUS_MIDDLE	(m_fSize * 2.5f)	// 中ジャンプの半径
#define RADIUS_FULL		(m_fSize * 3.0f)	// 大ジャンプの半径
#define DENT_SHORT		(20.0f)	// 小ジャンプの深度
#define DENT_MIDDLE		(30.0f)	// 中ジャンプの深度
#define DENT_FULL		(40.0f)	// 大ジャンプの深度
#define BUMP_SHORT		(50.0f)	// 小ジャンプの深度
#define BUMP_MIDDLE		(75.0f)	// 中ジャンプの深度
#define BUMP_FULL		(100.0f)	// 大ジャンプの深度
#define BUMP_RATE		(1.5f)	// 凸拡大率
#define AUTO		(0.03f)	// 自動旋回値
#define AUTOVALUE	(0.1f)	// 自動旋回値
#define PLAYERSET		("PLAYERSET")	// PLAYERSET
#define END_PLAYERSET	("END_PLAYERSET")	// END_PLAYERSET
#define MODELNAME		("MODELNAME")		// MODELNAME
#define POS				("POS")				// POS
#define VALUEROT		("VALUEROT")		// VALUEROT
#define SCALE			("SCALE")			// SCALE

//=============================
// 静的メンバ変数宣言
//=============================
int CPlayer::m_nNumAll = 0;
bool CPlayer::m_bSoundUse[NUM_CORNSOUND] = {};
int CPlayer::m_nSoundCounter[NUM_CORNSOUND] = {};

//=============================
// コンストラクタ
//=============================
CPlayer::CPlayer(CObject::PRIORITY priority): CObjectX(priority)
{
	// メンバ変数の値をクリア
	D3DXMatrixIdentity(&m_mtxRot);			// 回転マトリックス
	m_vecAxis = INIT_D3DVEC3;				// 回転軸
	m_vecAxisDest = INIT_D3DVEC3;			// 回転軸目的値
	m_vecAxisDestOld = INIT_D3DVEC3;		// 回転軸目的値
	m_vecAxisOld = INIT_D3DVEC3;			// 1フレーム前の回転軸
	m_fValueRot = 0.0f;						// 回転角(回転量)
	m_fMaxValueRot = 0.0f;					// 回転角最大値
	m_scl = D3DXVECTOR3(1.0f, 1.0f, 1.0f);	// 拡大率
	m_fSize = m_scl.x * SIZE;				// モデルサイズ
	m_pos = INIT_D3DVEC3;					// 位置
	m_posOld = INIT_D3DVEC3;				// モデルの1フレーム前の位置
	m_move = INIT_D3DVEC3;					// モデルの移動量
	m_state = STATE_NONE;					// プレイヤーの状態
	m_bJump = false;						// ジャンプフラグ
	m_bJumpOld = false;						// ジャンプフラグ
	m_jumpState = JUMPSTATE_NONE;			// ジャンプ状態
	m_fDentRadius = 0.0f;					// 凹ませる半径
	m_fDentDepth = 0.0f;					// 凹みの深度
	m_bReverse = false;						// 反転時の回転方向管理
	m_nJumpCounter = 0;						// ジャンプカウンター
	m_nMaxJump = 0;							// ジャンプ値の設定
	m_pShadow = NULL;
	for (int nSound = 0; nSound < NUM_CORNSOUND; nSound++)
	{
		m_nSoundCounter[nSound] = 0;
		m_bSoundUse[nSound] = false;
	}

	m_nNumAll++;
}

//=============================
// デストラクタ
//=============================
CPlayer::~CPlayer()
{

}

//=============================
// プレイヤー生成処理
//=============================
CPlayer* CPlayer::Create(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	CPlayer* pPlayer = NULL;

	if (pPlayer == NULL)
	{
		pPlayer = new CPlayer;	// インスタンス生成
		
		if (pPlayer != NULL)
		{ // インスタンス生成に成功
			// プレイヤーの初期化処理
			pPlayer->Init(pos, rot);

			return pPlayer;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// プレイヤー生成処理
//=============================
CPlayer* CPlayer::Create(const char* pFilePath)
{
	CPlayer* pPlayer = NULL;

	if (pPlayer == NULL)
	{
		pPlayer = new CPlayer;	// インスタンス生成

		if (pPlayer != NULL)
		{ // インスタンス生成に成功
			// プレイヤーの初期化処理
			pPlayer->Init(pFilePath);

			return pPlayer;
		}
	}

	// インスタンス生成に失敗
	return NULL;
}

//=============================
// 初期化処理
//=============================
HRESULT CPlayer::Init(D3DXVECTOR3 pos, D3DXVECTOR3 rot)
{
	D3DXMatrixIdentity(&m_mtxRot);	// 回転マトリックスの初期化
	
	// ファイル読み込み
	if (FAILED(LoadScripts(GAMESCRIPTS_PATH)))
	{
		return E_FAIL;
	}

	// 影生成
	m_pShadow = CShadow::Create(CShadow::TYPE_CIRCLE, m_pos, INIT_D3DVEC3, m_fSize*2.0f, m_fSize * 2.0f);
	// 拡大率変更
	m_fSize = m_scl.x * SIZE;

	return S_OK;
}

//=============================
// 初期化処理
//=============================
HRESULT CPlayer::Init(const char* pFilePath)
{
	D3DXMatrixIdentity(&m_mtxRot);	// 回転マトリックスの初期化

	// ファイル読み込み
	if (FAILED(LoadScripts(pFilePath)))
	{
		return E_FAIL;
	}

	// 影生成
	m_pShadow = CShadow::Create(CShadow::TYPE_CIRCLE, m_pos, INIT_D3DVEC3, m_fSize * 2.0f, m_fSize * 2.0f);
	// 拡大率変更
	m_fSize = m_scl.x * SIZE;
	return S_OK;
}

//=============================
// 終了処理
//=============================
void CPlayer::Uninit(void)
{
	// 総数の減算
	m_nNumAll--;

	// Xオブジェクトの終了処理
	CObjectX::Uninit();

	// 影破棄
	m_pShadow = NULL;
}

//=============================
// 更新処理
//=============================
void CPlayer::Update(void)
{
	// 過去の情報を保存
	m_posOld = m_pos;
	m_bJumpOld = m_bJump;
	m_vecAxisOld = m_vecAxis;
	m_vecAxisDestOld = m_vecAxisDest;
	CField* pField = NULL;

	// 拡大率変更
	m_fSize = m_scl.x * SIZE;

	switch (CManager::GetMode())
	{
	case CScene::MODE_TITLE:	// タイトル

		break;
	
	case CScene::MODE_TUTORIAL:	// チュートリアル
		// チュートリアル処理
		UpdateTutorial();
		break;

	case CScene::MODE_GAME:	// ゲーム
		// ゲーム処理
		UpdateGame();
		pField = static_cast<CGame*>(CManager::GetScene())->GetField();
		break;

	case CScene::MODE_RESULT:	// リザルト
		// リザルト処理
		UpdateResult();
		pField = static_cast<CResult*>(CManager::GetScene())->GetField();
		break;

	case CScene::MODE_RANKING:	// ランキング
		// ランキング処理
		UpdateRanking();
		pField = static_cast<CRanking*>(CManager::GetScene())->GetField();
	}

	// 収穫音管理
	CornSoundManager();

	// 影更新
	m_pShadow->SetPosition(m_pos, INIT_D3DVEC3, pField);

	CDebugProc* pDebug = CManager::GetDebugProc();
	pDebug->Print("PlayerPos      (%.3f, %.3f, %.3f)\n", m_pos.x, m_pos.y, m_pos.z);
	pDebug->Print("PlayerMove     (%.3f, %.3f, %.3f)\n", m_move.x, m_move.y, m_move.z);
	pDebug->Print("PlayerScale    (%.3f, %.3f, %.3f)\n", m_scl.x, m_scl.y, m_scl.z);
	pDebug->Print("m_vecAxis      (%.3f, %.3f, %.3f)\n", m_vecAxis.x, m_vecAxis.y, m_vecAxis.z);
	pDebug->Print("m_fValueRot     %.3f\n", m_fValueRot);
	pDebug->Print("m_fJump         %d\n", m_bJump);
	pDebug->Print("回転量の変更[右矢印で加速 / 左矢印で減速]  %.3f\n", m_fMaxValueRot);
	pDebug->Print("拡大率の変更[上矢印で拡大 / 下矢印で収縮]  %.3f\n", m_fSize);
}

//=============================
// 描画処理
//=============================
void CPlayer::Draw(void)
{
	// デバイスの取得
	LPDIRECT3DDEVICE9 pDevice = CManager::GetRenderer()->GetDevice();	// デバイスの取得
	// 計算用マトリックス
	D3DXMATRIX mtxScale, mtxRot, mtxTrans, mtxWorld;
	// 影の描画用変数
	D3DXMATRIX mtxShadow;		// シャドウマトリックス
	D3DLIGHT9 light;			// ライトの情報
	D3DXVECTOR4 posLight;		// ライトの位置
	D3DXVECTOR3 pos;			// 平面情報
	D3DXVECTOR3 normal;			// 法線ベクトル
	D3DXPLANE plane;			// 平面の情報
	D3DMATERIAL9 matDef;		// マテリアル情報
	
	// モデルの法線を正規化
	pDevice->SetRenderState(D3DRS_NORMALIZENORMALS, TRUE);
	
	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&mtxWorld);
	
	// 拡大率を変更
	D3DXMatrixScaling(&mtxScale, m_scl.x, m_scl.y, m_scl.z);
	D3DXMatrixMultiply(&mtxWorld, &mtxWorld, &mtxScale);
	
	// 回転軸における指定の回転角からクォータニオンを生成
	D3DXQuaternionRotationAxis(&m_quat, &m_vecAxis, m_fValueRot);
	
	// クォータニオンから回転マトリックスを生成
	D3DXMatrixRotationQuaternion(&mtxRot, &m_quat);
	
	// 保存した回転マトリックスを掛け合わせる
	D3DXMatrixMultiply(&m_mtxRot, &m_mtxRot, &mtxRot);
	D3DXMatrixMultiply(&mtxWorld, &mtxWorld, &m_mtxRot);
	
	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&mtxWorld, &mtxWorld, &mtxTrans);
	
	// 影の描画
	// ライトの位置を設定
	pDevice->GetLight(0, &light);
	posLight = D3DXVECTOR4(-light.Direction.x, -light.Direction.y, -light.Direction.z, 0.0f);
	
	// 平面情報を生成
	pos = D3DXVECTOR3(0.0f, 0.05f, 0.0f);		// 高さが0ならなんでもいい
	normal = FIELD_NORMAL;
	D3DXPlaneFromPointNormal(&plane, &pos, &normal);
	
	// 現在のマテリアルを取得
	pDevice->GetMaterial(&matDef);
	
	// ワールドマトリックスの初期化(デフォルトの値にする)
	D3DXMatrixIdentity(&mtxShadow);
	
	// シャドウマトリックスの生成
	D3DXMatrixShadow(&mtxShadow, &posLight, &plane);
	D3DXMatrixMultiply(&mtxShadow, &mtxWorld, &mtxShadow);
	
	// パーツのワールドマトリックスを設定
	pDevice->SetTransform(D3DTS_WORLD, &mtxShadow);

#ifdef ENABLE_FILEX

#else
	// マテリアルデータへのポインタを取得
	pMat = CObjectX::GetBufferPointer();
	
	for (int nCntMat = 0; nCntMat < CObjectX::GetNumMat(); nCntMat++)
	{
		mat = pMat[nCntMat];
	
		mat.MatD3D.Diffuse.r = 0.0f;
		mat.MatD3D.Diffuse.g = 0.0f;
		mat.MatD3D.Diffuse.b = 0.0f;
		mat.MatD3D.Diffuse.a = 0.7f;
	
		// マテリアルの設定
		pDevice->SetMaterial(&mat.MatD3D);
	
		// テクスチャの設定
		pDevice->SetTexture(0, NULL);
	
		// モデルの描画
		CObjectX::GetMesh()->DrawSubset(nCntMat);
	}

	// 保存していたマテリアルを戻す
	pDevice->SetMaterial(&matDef);
#endif
	
	// Xオブジェクトの描画処理
	CObjectX::Draw(mtxWorld);
	
	// モデルの法線を正規化
	pDevice->SetRenderState(D3DRS_NORMALIZENORMALS, FALSE);
}

//=============================
// チュートリアル処理
//=============================
void CPlayer::UpdateTutorial(void)
{
	// フィールド情報を取得
	CTutorial* pTutorial = static_cast<CTutorial*>(CManager::GetScene());

	CField* pField = pTutorial->GetField();

	// 地面との判定処理
	CollisionField(pField);

#ifdef _DEBUG
	// 拡大処理
	Scale();

	// 回転量設定処理
	Rotate();
#endif // _DEBUG

	// 位置情報取得
	m_fSize = m_scl.x * SIZE;

	// 移動処理
	Move();

	// ジャンプ処理
	Jump(pField);

	// トウモロコシとの判定
	CollisionCorn();

	// 茎との判定
	CollisionStem();

	// ブロックとの判定
	CollisionBlock();

	pField->SetReferencePoint(m_pos);
	pField->SetReferenceRadius(m_fDentRadius);
}

//=============================
// ゲーム処理
//=============================
void CPlayer::UpdateGame(void)
{
	// フィールド情報を取得
	CGame* pGame = static_cast<CGame*>(CManager::GetScene());

	CField* pField = pGame->GetField();

	// 地面との判定処理
	CollisionField(pField, pGame->GetEnablePause());

	if (pGame->GetEnablePause() == false && pGame->GetState() == CGame::STATE_GAMING)
	{
#ifdef _DEBUG
		// 拡大処理
		Scale();

		// 回転量設定処理
		Rotate();
#endif // _DEBUG
		
		// 位置情報取得
		m_fSize = m_scl.x * SIZE;

		// 移動処理
		Move();

		// ジャンプ処理
		Jump(pField);
	}

	// トウモロコシとの判定
	CollisionCorn();
	
	// 茎との判定
	CollisionStem();

	// ブロックとの判定
	CollisionBlock();

	pField->SetReferencePoint(m_pos);
	pField->SetReferenceRadius(m_fDentRadius);
}

//=============================
// リザルト処理
//=============================
void CPlayer::UpdateResult(void)
{
	// フィールド情報を取得
	CResult* pResult = static_cast<CResult*>(CManager::GetScene());
	CField* pField = pResult->GetField();

	// 地面との判定処理
	CollisionField(pField);

	// 自動旋回処理
	AutoRotate();

	pField->SetReferencePoint(m_pos);
	pField->SetReferenceRadius(m_fDentRadius);
}

//=============================
// ランキング処理
//=============================
void CPlayer::UpdateRanking(void)
{
	// フィールド情報を取得
	CRanking* pResult = static_cast<CRanking*>(CManager::GetScene());
	CField* pField = pResult->GetField();

	// 地面との判定処理
	CollisionField(pField);

	// 自動旋回処理
	AutoRotate();

	pField->SetReferencePoint(m_pos);
	pField->SetReferenceRadius(m_fDentRadius);
}

//=============================
// メッシュフィールドとの判定
//=============================
void CPlayer::CollisionField(CField* pField, bool bPause)
{
	// 重力
	m_move.y -= GRAVITY;

	// 位置の更新
	m_pos.y += m_move.y;

	// 移動量の更新
	m_move.y += (0.0f - m_move.y) * CORRECTION_MOVE;

	float fHeight = pField->GetHeight(D3DXVECTOR3(m_pos.x, m_pos.y - m_fSize, m_pos.z));
	if (m_pos.y - m_fSize <= fHeight)
	{ // 地面に埋まった場合
		m_pos.y = fHeight + m_fSize;

		if (m_move.y >= -NOT_JUMP && m_move.y <= NOT_JUMP && bPause == false)
		{
			m_bJump = false;
			m_move.y = 0.0f;
		}
		else
		{
			m_move.y *= -1.0f;	// 地面に跳ね返る
			CParticle::Create(D3DXVECTOR3(m_pos.x, m_pos.y - m_fSize, m_pos.z), CParticleX::TYPE_000, COLOR_LIGHTBROWN, ALWAYS_PARTITCLE);
			CParticle::Create(D3DXVECTOR3(m_pos.x, m_pos.y - m_fSize, m_pos.z), CParticle::TYPE_SMOKE, COLOR_DARKBROWN, ALWAYS_PARTITCLE);
			CManager::GetInputJoypad()->SetVibration(10000, 10000, 1);
		}
	}

	// フィールド上で行動範囲を制限[X]
	if (pField->GetPosition().x - pField->GetWidth() + FANCE_SIZE >= m_pos.x - m_fSize)
	{
		m_pos.x = pField->GetPosition().x - pField->GetWidth() + FANCE_SIZE + m_fSize;
	}
	else if (pField->GetPosition().x + pField->GetWidth() - FANCE_SIZE <= m_pos.x + m_fSize)
	{
		m_pos.x = pField->GetPosition().x + pField->GetWidth() - FANCE_SIZE - m_fSize;
	}
	// フィールド上で行動範囲を制限[Z]
	if (pField->GetPosition().z - pField->GetDepth() + FANCE_SIZE >= m_pos.z - m_fSize)
	{
		m_pos.z = pField->GetPosition().z - pField->GetDepth() + FANCE_SIZE + m_fSize;
	}
	else if (pField->GetPosition().z + pField->GetDepth() - FANCE_SIZE <= m_pos.z + m_fSize)
	{
		m_pos.z = pField->GetPosition().z + pField->GetDepth() - FANCE_SIZE - m_fSize;
	}

#ifdef ENABLE_GRANDIENT
	// 傾斜処理
	GradientManager(norField);
#endif // ENABLE_GRANDIENT
}

//=============================
// 傾斜処理
//=============================
void CPlayer::GradientManager(D3DXVECTOR3 nor)
{
#ifdef ENABLE_GRANDIENT
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();
	D3DXVECTOR3 moveDirection = INIT_D3DVEC3;

	if (pKeyboard->GetPress(DIK_W) == true || pKeyboard->GetPress(DIK_A) == true || pKeyboard->GetPress(DIK_S) == true || pKeyboard->GetPress(DIK_D) == true	// キーボード操作
		|| pJoypad->GetPress(CInputJoypad::JOYKEY_UP) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_LEFT) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_DOWN) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_RIGHT) == true	// 十字キー操作
		|| pJoypad->GetLeftStickValue(&moveDirection.z, &moveDirection.x) == true) return;

	// デバッグ情報
	CDebugProc* pDebug = CManager::GetDebugProc();

	float fAngle = 0.0f;	// 角度管理

	// 角度の変更
	moveDirection = INIT_D3DVEC3;
	moveDirection.x = atan2f(-nor.x, -nor.y);
	moveDirection.y = 0.0f;
	moveDirection.z = atan2f(-nor.z, -nor.y);

	// 移動状態の管理
	float fMoveDirection = sqrtf(moveDirection.x * moveDirection.x + moveDirection.z * moveDirection.z);

	// 移動中の場合
	if (fMoveDirection != 0.0f)
	{ // 移動中
		float fRot = atan2f(-moveDirection.x, -moveDirection.z);		// 目的地への向き
		fRot = AngleNormalize(fRot);

		// 目的向きに回転方向を合わせる
		D3DXVECTOR3 quat = INIT_D3DVEC3;
		quat.x = sinf(fRot + HALF_D3DXPI) * -fMoveDirection;
		quat.z = cosf(fRot + HALF_D3DXPI) * -fMoveDirection;

		// クォータニオンでの回転管理
		m_vecAxisDest.x = quat.x;
		m_vecAxisDest.z = quat.z;
		m_fValueRot -= (0.0f + m_fMaxValueRot) * CORRECTION_GRANDIENT;
	}
#endif
}

//=============================
// 壁との判定
//=============================
void CPlayer::CollisionWall(CWall* pWall)
{
	D3DXVECTOR3 posWall = pWall->GetPosition();
	D3DXVECTOR3 rotWall = pWall->GetRotation();
	float fWidthWall = pWall->GetWidth();

	// 玉のサイズ分判定位置をずらす
	posWall.x += sinf(rotWall.y + D3DX_PI) * m_fSize;
	posWall.z += cosf(rotWall.y + D3DX_PI) * m_fSize;
	
	D3DXVECTOR3 posLeft, posRight;
	posLeft = posWall;
	posRight.x = posWall.x + sinf(rotWall.y + HALF_D3DXPI) * fWidthWall;
	posRight.y = posWall.y;
	posRight.z = posWall.z + cosf(rotWall.y + HALF_D3DXPI) * fWidthWall;
	
	D3DXVECTOR3 vecLine = posLeft - posRight;
	D3DXVECTOR3 vecToPos = posLeft - m_pos;
	if (CrossCollisionLeft(m_pos, posLeft, vecLine) == true)
	{ // 衝突
		vecToPos = m_pos - posLeft;	// 対象ベクトル
		D3DXVECTOR3 vecMove = m_pos - m_posOld;	// 移動ベクトル
		float fAllArea = (vecLine.z * vecMove.x) - (vecLine.x * vecMove.z);	// 全体面積
		float fRateArea = (vecToPos.z * vecMove.x) - (vecToPos.x * vecMove.z);	// 比率面積
		float fRate = fRateArea / fAllArea;	// 比率を求める
		m_pos.x = vecLine.x * fRate + posWall.x;
		m_pos.z = vecLine.z * fRate + posWall.z;
	}
}

//=============================
// 茎との判定
//=============================
void CPlayer::CollisionStem(void)
{
	if (m_jumpState == JUMPSTATE_NONE) return;

	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() == CObject::TYPE_STEM)
			{ // 茎の場合
				CStem* pStem = static_cast<CStem*>(pObject);

				if (pStem->GetState() == CStem::STATE_APPEAR)
				{
					pObject = pObjectNext;	// NULL判定を行う
					continue;
				}

				// 茎の位置とサイズに応じて処理を行う
				D3DXVECTOR3 posItem = pStem->GetPosition();
				float fSizeItem = pStem->GetSize();
				float fDistance = sqrtf(((posItem.x - m_pos.x) * (posItem.x - m_pos.x)) + ((posItem.z - m_pos.z) * (posItem.z - m_pos.z)));
				float fHeight = (posItem.y - m_pos.y);
				if (fDistance < m_fDentRadius + fSizeItem && fHeight < m_fDentRadius + fSizeItem)
				{ // 茎を破棄
					pStem->Release();
					// トウモロコシの種を生成
					CCorn::Create(D3DXVECTOR3(posItem.x, posItem.y, posItem.z), 0);
					CParticle::Create(posItem, CParticle::TYPE_LEAF, COLOR_WHITE, CORN_PARTICLETIME);
					CornSoundPlay();
				}

			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
}

//=============================
// トウモロコシとの判定
//=============================
void CPlayer::CollisionCorn(void)
{
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() == CObject::TYPE_CORN)
			{ // トウモロコシの場合
				CCorn* pCorn = static_cast<CCorn*>(pObject);
				if (pCorn->GetState() == CCorn::STATE_APEAR)
				{
					pObject = pObjectNext;	// NULL判定を行う
					continue;	// 出現時は判定を無視
				}

				// トウモロコシの位置とサイズに応じて処理を行う
				D3DXVECTOR3 posCorn = pCorn->GetPosition();
				float fSizeItem = pCorn->GetSize();
				float fDistance = sqrtf(((posCorn.x - m_pos.x) * (posCorn.x - m_pos.x)) + ((posCorn.z - m_pos.z) * (posCorn.z - m_pos.z)));
				float fHeight = sqrtf((posCorn.y - m_pos.y) * (posCorn.y - m_pos.y));
				if (fDistance < m_fSize + fSizeItem && fHeight < m_fSize + fSizeItem)
				{ // 上から踏みつぶした場合破棄
					if (m_bJump == true && m_posOld.y < m_pos.y)
					{ // ジャンプ中&&過去の高度の方が高い
						CParticle::Create(posCorn, CParticleX::TYPE_000, COLOR_YELLOW, CORN_PARTICLETIME);
						pCorn->Release();	// 破棄
						pObject = pObjectNext;	// NULL判定を行う
						continue;
					}

					// トウモロコシのステートに応じて変化
					switch (pCorn->GetState())
					{
					case CCorn::STATE_NONE:	// 通常状態
						pCorn->SetState(CCorn::STATE_DAMAGE);	// ダメージ状態に変化
						break;

					case CCorn::STATE_DAMAGENONE:	// ダメージ状態
						pCorn->Release();	// 破棄
						CParticle::Create(posCorn, CParticleX::TYPE_000, COLOR_YELLOW, CORN_PARTICLETIME);
						break;
					}
				}
			}
			pObject = pObjectNext;	// NULL判定を行う
		}
	}
}

//=============================
// ブロックとの判定
//=============================
void CPlayer::CollisionBlock(void)
{
	for (int nCntPriority = 0; nCntPriority < MAX_PRIORITYS; nCntPriority++)
	{
		CObject* pObject = GetTop(nCntPriority);	// 先頭アドレスを取得

		while (pObject != NULL)
		{ // 次のオブジェクトがある限りループ
			CObject* pObjectNext = pObject->GetNext();	// 次のオブジェクトへのポインタを設定
			bool bOneCollision = false;

			// オブジェクトとの当たり判定
			if (pObject->GetType() != CObject::TYPE_BLOCK)
			{
				pObject = pObjectNext;	// NULL判定を行う
				continue;
			}
			// アイテムの場合
			CBlock* pBlock = static_cast<CBlock*>(pObject);
			
			// 当たり判定処理を実行
			pBlock->Collision(&m_pos, m_posOld, m_fSize + m_fSize*0.4f, m_fSize, MARGINE, &m_bJump);

			pObject = pObjectNext;	// NULL判定を行う
		}
	}
}

//=============================
// 移動処理
//=============================
void CPlayer::Move(void)
{
	// カメラ取得
	CCamera* pCamera = CManager::GetCamera();
	D3DXVECTOR3 rotCamera = pCamera->GetRotation();
	// デバッグ情報
	CDebugProc* pDebug = CManager::GetDebugProc();

	// スティックの角度を取得
	float fRotDiffKey = 0.0f;	// キー入力時の角度補正計算用
	float fRotDiffPad = 0.0f;	// ジョイパッド入力時の角度補正計算用

	// 移動管理
	D3DXVECTOR3 moveDirection = INIT_D3DVEC3;	// 移動方向の設定
	float fMoveDirection = 0.0f;	// 移動方向の管理

	float fAngle = 0.0f;	// 角度管理

	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	// クォータニオンでの向きを変更
	if (pJoypad->GetLeftStickValue(&moveDirection.x, &moveDirection.z) == true)
	{ // ジョイパッド[LSTICK]の移動管理
		moveDirection.x *= -1.0f;
		moveDirection.z *= -1.0f;
		fAngle = atan2f(-(float)(moveDirection.x), (float)(moveDirection.z));
		fAngle = AngleNormalize(rotCamera.y - fAngle);
	}
	else if (pKeyboard->GetPress(DIK_A) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_LEFT) == true)	// 右に移動
	{ // キーボード/十字キーの移動管理
		moveDirection.x = 1.0f;
	}
	else if (pKeyboard->GetPress(DIK_D) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_RIGHT) == true)	// 左に移動
	{
		moveDirection.x = -1.0f;
	}
	if (pKeyboard->GetPress(DIK_W) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_UP) == true)	// 奥に移動
	{
		moveDirection.z = -1.0f;
	}
	else if (pKeyboard->GetPress(DIK_S) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_DOWN) == true)	// 手前に移動
	{
		moveDirection.z = 1.0f;
	}

	// 移動方向の正規化
	D3DXVec3Normalize(&moveDirection, &moveDirection);

	// 移動状態の管理
	fMoveDirection = sqrtf(moveDirection.x * moveDirection.x + moveDirection.z * moveDirection.z);

	// 移動中の場合
	if (fMoveDirection != 0.0f)
	{ // 移動中
		float fRot = atan2f(-moveDirection.x, -moveDirection.z) + rotCamera.y;		// 目的地への向き
		fRot = AngleNormalize(fRot);

		// 目的向きに回転方向を合わせる
		D3DXVECTOR3 quat = INIT_D3DVEC3;
		quat.x = sinf(fRot + HALF_D3DXPI) * -fMoveDirection;
		quat.z = cosf(fRot + HALF_D3DXPI) * -fMoveDirection;

		// クォータニオンでの回転管理
		m_vecAxisDest.x = quat.x;
		m_vecAxisDest.z = quat.z;
		m_fValueRot += (0.0f - m_fMaxValueRot) * CORRECTION_MOVE;
	}

	// 逆方向に移動した際の慣性設定
	if ((m_vecAxisDestOld.x == -m_vecAxisDest.x && moveDirection.x == 0.0f) && m_vecAxisDest.x != 0.0f)
	{
		m_bReverse = true;
	}
	if ((m_vecAxisDestOld.z == -m_vecAxisDest.z && moveDirection.z == 0.0f) && m_vecAxisDest.z != 0.0f)
	{
		m_bReverse = true;
	}
	
	if (m_bReverse == true)
	{ // 反転処理
		m_fValueRot *= -1.0f;
		m_vecAxis = m_vecAxisDest;
	}
	else
	{ // 慣性処理
		float fDiffX = AngleNormalize(m_vecAxisDest.x - m_vecAxis.x);	// 差分を計算
		m_vecAxis.x += (fDiffX)*CORRECTION_ROT;
		m_vecAxis.x = AngleNormalize(m_vecAxis.x);
		float fDiffZ = AngleNormalize(m_vecAxisDest.z - m_vecAxis.z);	// 差分を計算
		m_vecAxis.z += (fDiffZ)*CORRECTION_ROT;
		m_vecAxis.z = AngleNormalize(m_vecAxis.z);
	}

	// 移動量の変更
	float fMove = (m_fValueRot / DOUBLE_D3DXPI) * m_fSize * 2.0f * D3DX_PI;
	fAngle = atan2f(-m_vecAxis.z, m_vecAxis.x);
	fAngle = AngleNormalize(fAngle);
	pDebug->Print("fMove %.3f || fAngle %.3f\n", fMove, fAngle);
	m_move.x = sinf(fAngle) * fMove;
	m_move.z = cosf(fAngle) * fMove;

	// 位置の更新
	m_pos.x += m_move.x;
	m_pos.z += m_move.z;

	// 移動量の更新
	m_fValueRot += (0.0f - m_fValueRot) * CORRECTION_MOVE;

	if (m_bReverse == true && m_fValueRot >= 0.0f)
	{
		m_bReverse = false;
	}

	if (pKeyboard->GetTrigger(DIK_BACKSPACE) == true)
	{
		D3DXMatrixIdentity(&m_mtxRot);	// 回転マトリックス
		m_vecAxis = INIT_D3DVEC3;		// 回転軸
		m_vecAxisOld = INIT_D3DVEC3;		// 回転軸
		m_vecAxisDest = INIT_D3DVEC3;		// 回転軸
		m_pos = INIT_D3DVEC3;
	}
}

//=============================
// ジャンプ処理
//=============================
void CPlayer::Jump(CField* pField)
{
	// 凹む半径を指定
	switch (m_jumpState)
	{
	case JUMPSTATE_NONE:	// ジャンプ中でない
		m_fDentRadius = 0.0f;
		break;

	case JUMPSTATE_SHORT:	// 小ジャンプ
		m_fDentRadius = RADIUS_SHORT;
		break;

	case JUMPSTATE_MIDDLE:	// 中ジャンプ
		m_fDentRadius = RADIUS_MIDDLE;
		break;

	case JUMPSTATE_FULL:	// 大ジャンプ
		m_fDentRadius = RADIUS_FULL;
		break;
	}

	if (m_bJump == true) return;	// ジャンプ中は早期リターン

	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();
	CInputJoypad* pJoypad = CManager::GetInputJoypad();

	if (pKeyboard->GetPress(DIK_SPACE) == false && pKeyboard->GetRelease(DIK_SPACE) == false
		&& pJoypad->GetPress(CInputJoypad::JOYKEY_A) == false && pJoypad->GetRelease(CInputJoypad::JOYKEY_A) == false)
	{
		m_jumpState = JUMPSTATE_NONE;
		return;
	}

	// ジャンプ処理[実行]
	if ((pKeyboard->GetRelease(DIK_SPACE) == true || pJoypad->GetRelease(CInputJoypad::JOYKEY_A) == true)	// ジャンプキーが離される
		&& m_bJump == false)	// ジャンプ中でない
	{
		switch (m_jumpState)	// 溜め段階に応じて処理変更
		{
		case JUMPSTATE_SHORT:	// 小ジャンプ
 			m_move.y = JUMP_SHORT;
			pField->Bump(m_pos, m_fDentRadius * BUMP_RATE, BUMP_SHORT);
			break;

		case JUMPSTATE_MIDDLE:	// 中ジャンプ
			m_move.y = JUMP_MIDDLE;
			pField->Bump(m_pos, m_fDentRadius * BUMP_RATE, BUMP_MIDDLE);
			break;

		case JUMPSTATE_FULL:	// 大ジャンプ
			m_move.y = JUMP_FULL;
			pField->Bump(m_pos, m_fDentRadius * BUMP_RATE, BUMP_FULL);
			break;
		}
		m_bJump = true;
		m_nJumpCounter = 0;
		m_jumpState = JUMPSTATE_NONE;
		CParticle::Create(D3DXVECTOR3(m_pos.x, m_pos.y - m_fSize, m_pos.z), CParticleX::TYPE_000, COLOR_RED, CORN_PARTICLETIME);
		CManager::GetSound()->Play(CSound::SE_JUMP);
		CManager::GetSound()->Stop(CSound::SE_DIGG);
	}

	// ジャンプ処理[溜め]
	if ((pKeyboard->GetTrigger(DIK_SPACE) == true || pJoypad->GetTrigger(CInputJoypad::JOYKEY_A) == true)	// ジャンプキー押込
		|| (m_bJumpOld == true && m_bJump == false && (pKeyboard->GetPress(DIK_SPACE) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_A) == true)))	// ジャンプ状態からの遷移&&ジャンルキー押込
	{
		CManager::GetSound()->Play(CSound::SE_DIGG);
		m_fDentDepth = DENT_SHORT;
		m_jumpState = JUMPSTATE_SHORT;
	}
	if ((pKeyboard->GetPress(DIK_SPACE) == true || pJoypad->GetPress(CInputJoypad::JOYKEY_A) == true))
	{
		m_nJumpCounter++;
		if (m_nJumpCounter >= JUMPLV_UP)
		{ // 一定時間入力を続けた場合
			switch (m_jumpState)
			{
			case JUMPSTATE_SHORT:	// 小ジャンプ
				m_jumpState = JUMPSTATE_MIDDLE;
				m_fDentRadius = RADIUS_MIDDLE;
				m_fDentDepth = DENT_MIDDLE;
				break;

			case JUMPSTATE_MIDDLE:	// 中ジャンプ
				m_jumpState = JUMPSTATE_FULL;
				m_fDentRadius = RADIUS_FULL;
				m_fDentDepth = DENT_FULL;
				break;
			}
			m_nJumpCounter = 0;
		}
		// プレイヤーの下を凹ませる
		pField->Dent(m_pos, m_fDentRadius, m_fDentDepth);
		CParticle::Create(D3DXVECTOR3(m_pos.x, m_pos.y - m_fSize, m_pos.z), CParticle::TYPE_DIGGER, COLOR_WHITE, ALWAYS_PARTITCLE);
		pJoypad->SetVibration(10000, 10000, 1);
	}
	else
	{ // ジャンプ処理のクリア
		m_jumpState = JUMPSTATE_SHORT;
		m_nJumpCounter = 0;
		m_fDentRadius = 0.0f;
		m_fDentRadius = 0.0f;
	}
}

//=============================
// 拡縮処理
//=============================
void CPlayer::Scale(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();

	if (pKeyboard->GetPress(DIK_UPARROW) == true)
	{ // 拡大
		m_scl.x += SCALE_CHANGE;
		m_scl.y += SCALE_CHANGE;
		m_scl.z += SCALE_CHANGE;
	}
	else if (pKeyboard->GetPress(DIK_DOWNARROW) == true)
	{ // 縮小
		m_scl.x -= SCALE_CHANGE;
		m_scl.y -= SCALE_CHANGE;
		m_scl.z -= SCALE_CHANGE;
	}

	if (m_scl.x >= 5.0f)
	{ // 最大値判定
		m_scl.x = 5.0f;
		m_scl.y = 5.0f;
		m_scl.z = 5.0f;
	}
	else if (m_scl.x <= 1.0f)
	{ // 最小値判定
		m_scl.x = 1.0f;
		m_scl.y = 1.0f;
		m_scl.z = 1.0f;
	}
}

//=============================
// 回転量設定処理
//=============================
void CPlayer::Rotate(void)
{
	// 入力情報取得
	CInputKeyboard* pKeyboard = CManager::GetInputKeyboard();

	if (pKeyboard->GetPress(DIK_RIGHTARROW) == true)
	{ // 加速
		m_fMaxValueRot += ROTATE_CHANGE;
	}
	else if (pKeyboard->GetPress(DIK_LEFTARROW) == true)
	{ // 減速
		m_fMaxValueRot -= ROTATE_CHANGE;
	}

	if (m_fMaxValueRot >= 1.0f)
	{ // 最大値判定
		m_fMaxValueRot = 1.0f;
	}
	else if (m_fMaxValueRot <= 0.1f)
	{ // 最小値判定
		m_fMaxValueRot = 0.1f;
	}
}

//=============================
// 自動旋回処理
//=============================
void CPlayer::AutoRotate(void)
{
	m_fAuto += AUTO;
	m_fAuto = AngleNormalize(m_fAuto);
	m_vecAxisDest.x = sinf(m_fAuto);
	m_vecAxisDest.z = cosf(m_fAuto);
	m_fValueRot = AUTOVALUE;

	float fDiffX = AngleNormalize(m_vecAxisDest.x - m_vecAxis.x);	// 差分を計算
	m_vecAxis.x += (fDiffX)*CORRECTION_ROT;
	m_vecAxis.x = AngleNormalize(m_vecAxis.x);
	float fDiffZ = AngleNormalize(m_vecAxisDest.z - m_vecAxis.z);	// 差分を計算
	m_vecAxis.z += (fDiffZ)*CORRECTION_ROT;
	m_vecAxis.z = AngleNormalize(m_vecAxis.z);

	// 移動量の変更
	float fMove = (m_fValueRot / DOUBLE_D3DXPI) * m_fSize * 2.0f * D3DX_PI;
	float fAngle = atan2f(-m_vecAxis.z, m_vecAxis.x);
	fAngle = AngleNormalize(fAngle);
	m_move.x = sinf(fAngle) * fMove;
	m_move.z = cosf(fAngle) * fMove;

	// 位置の更新
	m_pos.x += m_move.x;
	m_pos.z += m_move.z;
}

//=============================
// 外部ファイル読み込み処理
//=============================
HRESULT CPlayer::LoadScripts(const char* pFileName)
{
	// スクリプト読み込み処理インスタンス生成
	CLoadScripts* pLoadScripts = NULL;
	pLoadScripts = new CLoadScripts;

	bool bLoadEnd = false;		// 読み込み終了フラグ
	char aString[MAX_STRING];		// ローカルで文字列を格納
	char aStringCopy[MAX_STRING];	// ローカルで文字列を格納[コピー]

	char aModelName[MAX_STRING];	// モデル名
	memset(&aModelName[0], 0, sizeof aModelName);

	// ファイルを開く
	FILE* pFile = fopen(pFileName, "r");

	if (pFile == NULL)
	{ // 読み込みに失敗
		return E_FAIL;
	}

	do
	{ // 文字列のクリア
		memset(&aString[0], 0, sizeof aString);
		memset(&aStringCopy[0], 0, sizeof aStringCopy);

		// 読み込んだ行の文字列判定
		fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
		pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

		if (strstr(&aStringCopy[0], PLAYERSET) != NULL)
		{ // CHARACTERSETを読み込んだ
			while (1)
			{
				// 文字列のクリア
				memset(&aString[0], 0, sizeof aString);
				memset(&aStringCopy[0], 0, sizeof aStringCopy);

				// 読み込んだ行の文字列判定
				fgets(&aString[0], MAX_STRING, pFile);	// 1行読み込む
				pLoadScripts->Judgment(&aString[0], &aStringCopy[0]);	// 有効文字抜き取り

				if (strstr(&aStringCopy[0], MODELNAME) != NULL)
				{ // MODELNAMEを読み込んだ
					pLoadScripts->LoadFileName(&aStringCopy[0]);
					memcpy(&aModelName[0], &aStringCopy[0], sizeof aStringCopy);
				}
				if (strstr(&aStringCopy[0], POS) != NULL)
				{ // POSを読み込んだ
					m_pos = pLoadScripts->LoadVector3(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], VALUEROT) != NULL)
				{ // VALUEROTを読み込んだ
					m_fMaxValueRot = pLoadScripts->LoadFloat(&aStringCopy[0]);
				}
				if (strstr(&aStringCopy[0], SCALE) != NULL)
				{ // SCALEを読み込んだ
					m_scl.x = pLoadScripts->LoadFloat(&aStringCopy[0]);
					m_scl.y = m_scl.x;
					m_scl.z = m_scl.x;
				}
				if (strstr(&aStringCopy[0], END_PLAYERSET) != NULL)
				{ // END_PLAYERSETを読み込んだ
					bLoadEnd = true;
					break;
				}
			}
		}
	} while (bLoadEnd == false);

	// ファイルを閉じる
	fclose(pFile);

	// スクリプト破棄
	SAFE_DELETE_SINGULAR(pLoadScripts);

	// Xオブジェクトの用意
	CObjectX::Init(m_pos, INIT_D3DVEC3, aModelName);

	// オブジェクトにタイプを指定
	CObjectX::SetType(CObject::TYPE_PLAYER);
	m_fValueRot = 0.0f;	// 回転角(回転量)
	m_vecAxis = INIT_D3DVEC3;		// 回転軸
	m_posOld = m_pos;	// モデルの1フレーム前の位置
	return S_OK;
}

#define CORNSOUND_TIME	(10)	// 音再生時間
//=============================
// 収穫音管理
//=============================
void CPlayer::CornSoundManager(void)
{
	for (int nSound = 0; nSound < NUM_CORNSOUND; nSound++)
	{
		if (m_bSoundUse[nSound] == false) continue;
		m_nSoundCounter[nSound]++;
		if (m_nSoundCounter[nSound] < CORNSOUND_TIME)continue;
		m_nSoundCounter[nSound] = 0;
		m_bSoundUse[nSound] = false;
	}
}

//=============================
// 収穫音再生
//=============================
void CPlayer::CornSoundPlay(void)
{
	for (int nSound = 0; nSound < NUM_CORNSOUND; nSound++)
	{
		if (m_bSoundUse[nSound] == true) continue;
		m_bSoundUse[nSound] = true;
		CManager::GetSound()->Play((CSound::SOUND_LABEL)((int)CSound::SE_EAT00 + nSound));
		return;
	}
}