#pragma once
#include"CollisionMatrix.h"
#include"CollisionData.h"
#include<vector>
#include <DirectXMath.h>
#include <cstdint>

class CollisionFilter;
class Collider;

using namespace DirectX;

class CollisionManager
{
public:
	/// <summary>
	/// インスタンス取得用
	/// </summary>
	/// <returns>CollisionManagerのインスタンス</returns>
	static CollisionManager& GetInstance()
	{
		static CollisionManager instance;
		return instance;
	}
	//コピー、移動を禁止
	CollisionManager(const CollisionManager&) = delete;
	CollisionManager& operator=(const CollisionManager&) = delete;
	CollisionManager(CollisionManager&&) = delete;
	CollisionManager& operator=(CollisionManager&&) = delete;

	/// <summary>
	/// マネージャーの初期化
	/// </summary>
	void Initialize();

	/// <summary>
	/// コライダーを追加する
	/// </summary>
	/// <param name="col">追加するコライダー</param>
	void AddCollider(Collider* col);
	/// <summary>
	/// コライダーを削除する
	/// </summary>
	/// <param name="col">削除するコライダー</param>
	void ClearCollider(Collider* col);

	/// <summary>
	/// 全コライダーの接触判定を行う
	/// </summary>
	void UpdateCollisions();
	/// <summary>
	/// 全コライダーの描画を行う
	/// </summary>
	void DrawColliders();
	/// <summary>
	/// 全コライダーの開放を行う
	/// </summary>
	void ReleaseColliders();

	/// <summary>
	/// レイキャストクエリ
	/// </summary>
	/// <param name="start">始点</param>
	/// <param name="end">終点</param>
	/// <param name="mask">レイヤーマスク</param>
	/// <returns>接触情報</returns>
	CollisionData RayCast(XMFLOAT3 start,XMFLOAT3 end,uint32_t mask);

private:
	//コンストラクタ
	CollisionManager();

	//ブロードフェーズ
	bool IsHitBroadPhase(Collider* a, Collider* b);

	//接触判定を行う
	CollisionData Intersect(Collider* a, Collider* b);

	//箱型同士の衝突判定
	//引数：boxA	１つ目の箱型判定
	//引数：boxB	２つ目の箱型判定
	void IntersectBoxVsBox(Collider* boxA, Collider* boxB,CollisionData& data);

	//箱型と球体の衝突判定
	//引数：box	箱型判定
	//引数：sphere	球体型判定
	void IntersectBoxVsSphere(Collider* box, Collider* sphere, CollisionData& data);

	//球体同士の衝突判定
	//引数：sphereA	１つ目の球体判定
	//引数：sphereB	２つ目の球体判定
	void IntersectSphereVsSphere(Collider* sphereA, Collider* sphereB, CollisionData& data);

	//OBBと球体の衝突判定
	//引数：obb	OBB判定
	//引数：sphere	球体型判定
	void IntersectOBBVsSphere(Collider* obb, Collider* sphere, CollisionData& data);

	//OBBと箱型の衝突判定
	//引数：obb	OBB判定
	//引数：box	箱型判定
	void IntersectOBBVsBox(Collider* obb, Collider* box, CollisionData& data);

	//OBB同士の衝突判定
	//引数：obbA	１つ目のOBB判定
	//引数：obbB	２つ目のOBB判定
	void IntersectOBBVsOBB(Collider* obbA, Collider* obbB, CollisionData& data);

	//球体に対するレイキャスト
	void RayCastSphere(XMFLOAT3 start, XMFLOAT3 end, CollisionData& data);
	//AABBに対するレイキャスト
	void RayCastAABB(XMFLOAT3 start, XMFLOAT3 end, CollisionData& data);
	//OBBに対するレイキャスト
	void RayCastOBB(XMFLOAT3 start, XMFLOAT3 end, CollisionData& data);
private:
	//コライダーマトリックス
	CollisionMatrix collisionMatrix_;
	//コライダーのリスト
	std::vector<Collider*> colliders_;
};