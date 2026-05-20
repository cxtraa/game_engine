#pragma once

#include "Collider.h"
#include "AABB.h"

#include <vector>
#include <memory>

struct BVHNode {	
	AABB aabb{};
	std::unique_ptr<BVHNode> left{};
	std::unique_ptr<BVHNode> right{};
};

class BVH {
private:
	std::unique_ptr<BVHNode> root{};
	std::vector<AABB> aabbs{};

	std::unique_ptr<BVHNode> build(int l, int r);
	void query(std::vector<Collider*>& possible, const AABB& queryAABB, BVHNode* node) const;
public:
	BVH() = default;
	void setup(const std::vector<Collider*>& colliders); // setup the bvh
	std::vector<Collider*> possibleCollisions(Collider* obj) const; // Query
};