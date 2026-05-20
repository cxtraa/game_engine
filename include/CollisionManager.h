#pragma once

#include "SphereCollider.h"
#include "BoxCollider.h"
#include "CapsuleCollider.h"
#include "CollisionInfo.h"

class CollisionManager {
public:
	static CollisionInfo isCollision(const SphereCollider& a, const SphereCollider& b);
	static CollisionInfo isCollision(const BoxCollider& a, const BoxCollider& b);
	static CollisionInfo isCollision(const CapsuleCollider& cap1, const CapsuleCollider& cap2);

	static CollisionInfo isCollision(const SphereCollider& s, const BoxCollider& b);
	static CollisionInfo isCollision(const BoxCollider& b, const SphereCollider& s);

	static CollisionInfo isCollision(const SphereCollider& s, const CapsuleCollider& c);
	static CollisionInfo isCollision(const CapsuleCollider& s, const SphereCollider& c);

	static CollisionInfo isCollision(const BoxCollider& b, const CapsuleCollider& c);
	static CollisionInfo isCollision(const CapsuleCollider& c, const BoxCollider& b);

	static CollisionInfo isCollision(Collider* col1, Collider* col2);
};