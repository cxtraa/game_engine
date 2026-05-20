#include "BVH.h"

#include "CapsuleCollider.h"
#include "BoxCollider.h"
#include "SphereCollider.h"

#include <algorithm>

void BVH::setup(const std::vector<Collider*>& colliders) {
	// Clear any previous state and reserve
	aabbs.clear();
	aabbs.reserve(colliders.size());

	for (Collider* col : colliders) {
		aabbs.push_back(AABB::fromCollider(col));
	}

	// Handle empty input
	if (aabbs.empty()) {
		root.reset();
		return;
	}

	root = build(0, static_cast<int>(aabbs.size()) - 1);
}

std::unique_ptr<BVHNode> BVH::build(int l, int r) {
	// Defensive: handle invalid ranges
	if (l > r) return nullptr;

	if (l == r) {
		auto node{ std::make_unique<BVHNode>() };
		node->aabb = aabbs[l];
		return node;
	}

	// Find the extents of X, Y, Z across the range [l..r]
	glm::vec3 min{ std::numeric_limits<float>::infinity() };
	glm::vec3 max{ -std::numeric_limits<float>::infinity() };

	for (int i{ l }; i <= r; ++i) {
		const AABB& aabb{ aabbs[i] };
		min = glm::min(aabb.min, min);
		max = glm::max(aabb.max, max);
	}
	glm::vec3 extent{ max - min };

	// Sort by the coordinate with largest extent
	int axis{}; // x = 0, y = 1, z = 2
	if (extent.x > extent.y && extent.x > extent.z)
		axis = 0;
	else if (extent.y > extent.z)
		axis = 1;
	else
		axis = 2;

	auto cmp = [axis](const AABB& aabb1, const AABB& aabb2) {
		return aabb1.centre()[axis] < aabb2.centre()[axis];
	};

	std::sort(aabbs.begin() + l, aabbs.begin() + r + 1, cmp);
	int mid{ (l + r) / 2 };

	auto node{ std::make_unique<BVHNode>() };

	// Build children
	node->left = build(l, mid);
	node->right = build(mid + 1, r);

	// Compute this node's AABB as the union of children (robust)
	if (node->left && node->right) {
		node->aabb.min = glm::min(node->left->aabb.min, node->right->aabb.min);
		node->aabb.max = glm::max(node->left->aabb.max, node->right->aabb.max);
	}
	else if (node->left) {
		node->aabb = node->left->aabb;
	}
	else if (node->right) {
		node->aabb = node->right->aabb;
	}
	else {
		// Fallback (shouldn't happen because l==r handled above).
		node->aabb.min = min;
		node->aabb.max = max;
	}

	return node;
}

void BVH::query(std::vector<Collider*>& possible, const AABB& queryAABB, BVHNode* node) const {

	if (node == nullptr)
		return;

	if (!AABB::intersects(queryAABB, node->aabb))
		return;

	// Leaf node -> add collider if present
	if (node->left == nullptr && node->right == nullptr) {
		if (node->aabb.collider)
			possible.push_back(node->aabb.collider);
		return;
	}

	query(possible, queryAABB, node->left.get());
	query(possible, queryAABB, node->right.get());
}

std::vector<Collider*> BVH::possibleCollisions(Collider* obj) const {
	std::vector<Collider*> answer{};
	// If no root (empty BVH) just return empty vector
	if (!root) return answer;
	query(answer, AABB::fromCollider(obj), root.get());
	return answer;
}