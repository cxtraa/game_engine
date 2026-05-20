#include "CollisionManager.h"

CollisionInfo CollisionManager::isCollision(const SphereCollider& a, const SphereCollider& b) {
	glm::vec3 ab{ b.centre() - a.centre() };
	float penetration{ b.radius() + a.radius() - glm::length(ab) };
	return { glm::length(ab) < a.radius() + b.radius(), glm::normalize(ab), penetration };
}

CollisionInfo CollisionManager::isCollision(const BoxCollider& a, const BoxCollider& b) {
	BoxCollider::Vertices aV{ a.vertices() };
	BoxCollider::Vertices bV{ b.vertices() };

	glm::vec3 A0{ aV[1] - aV[0] };
	glm::vec3 A1{ aV[2] - aV[0] };
	glm::vec3 A2{ aV[4] - aV[0] };

	glm::vec3 B0{ bV[1] - bV[0] };
	glm::vec3 B1{ bV[2] - bV[0] };
	glm::vec3 B2{ bV[4] - bV[0] };

	std::array<glm::vec3, 15> axes{
		A0, A1, A2, B0, B1, B2,
		glm::cross(A0, B0), glm::cross(A0, B1), glm::cross(A0, B2),
		glm::cross(A1, B0), glm::cross(A1, B1), glm::cross(A1, B2),
		glm::cross(A2, B0), glm::cross(A2, B1), glm::cross(A2, B2),
	};

	glm::vec3 normal{};
	float bestOverlap{ std::numeric_limits<float>::max() };
	for (glm::vec3 ax : axes) {
		if (glm::length2(ax) < 1e-6f)
			continue;
		ax = glm::normalize(ax);
		float a_min{ std::numeric_limits<float>::max() };
		float a_max{ std::numeric_limits<float>::lowest() };
		float b_min{ std::numeric_limits<float>::max() };
		float b_max{ std::numeric_limits<float>::lowest() };
		for (std::size_t i{ 0 }; i < 8; ++i) {
			float a_p{ glm::dot(ax, aV[i]) };
			float b_p{ glm::dot(ax, bV[i]) };
			a_min = std::min(a_min, a_p);
			a_max = std::max(a_max, a_p);
			b_min = std::min(b_min, b_p);
			b_max = std::max(b_max, b_p);
		}

		float overlap{ std::min(a_max, b_max) - std::max(a_min, b_min) };
		if (overlap < 0.0f)
			return { false, glm::vec3{0.0f}, 0.0f };

		if (overlap < bestOverlap) {
			normal = ax;
			bestOverlap = overlap;
		}
	}

	glm::vec3 dir{ b.centre() - a.centre() };
	if (glm::dot(dir, normal) < 0)
		normal = -normal;

	return { true, glm::normalize(normal), bestOverlap };
}

CollisionInfo CollisionManager::isCollision(const SphereCollider& a, const BoxCollider& b) {

	BoxCollider::Vertices v{ b.vertices() };

	glm::vec3 b_x{ glm::normalize(v[1] - v[0]) };
	glm::vec3 b_y{ glm::normalize(v[2] - v[0]) };
	glm::vec3 b_z{ glm::normalize(v[4] - v[0]) };

	glm::mat3 transform{ glm::transpose(glm::mat3{b_x, b_y, b_z}) };

	glm::vec3 c{ transform * (a.centre() - v[0]) };

	glm::vec3 closest{};
	closest.x = glm::clamp(c.x, 0.0f, glm::length(v[1] - v[0]));
	closest.y = glm::clamp(c.y, 0.0f, glm::length(v[2] - v[0]));
	closest.z = glm::clamp(c.z, 0.0f, glm::length(v[4] - v[0]));

	float closestDist{ glm::length(closest - c) - a.radius() };
	glm::vec3 diff{ c - closest };
	glm::vec3 normal{};
	if (glm::length2(diff) > 1e-6f) {
		normal = glm::normalize(glm::transpose(transform) * diff);
	}
	else {
		glm::vec3 dir{ a.centre() - b.centre() };
		normal = glm::normalize(dir);
	}
	return { closestDist < 0, normal, std::fabs(closestDist) };
}

CollisionInfo CollisionManager::isCollision(const BoxCollider& a, const SphereCollider& b) {
	CollisionInfo info = isCollision(b, a);
	info.normal = -info.normal;
	return info;
}

CollisionInfo CollisionManager::isCollision(const CapsuleCollider& cap1, const CapsuleCollider& cap2) {
	glm::vec3 p_1{ cap1.P() };
	glm::vec3 q_1{ cap1.Q() };
	glm::vec3 p_2{ cap2.P() };
	glm::vec3 q_2{ cap2.Q() };

	constexpr float eps{ 1e-8f };

	glm::vec3 u{ q_1 - p_1 };
	glm::vec3 v{ q_2 - p_2 };
	glm::vec3 w{ p_1 - p_2 };

	float a{ glm::dot(u, u) };
	float b{ glm::dot(u, v) };
	float c{ glm::dot(v, v) };
	float d{ glm::dot(u, w) };
	float e{ glm::dot(v, w) };

	float D{ a * c - b * b };
	float sN, tN;
	float sD{ D };
	float tD{ D };

	if (D < eps) {
		sN = 0.0f;
		sD = 1.0f;
		tN = e;
		tD = c;
	}
	else {
		sN = b * e - c * d;
		tN = a * e - b * d;

		if (sN < 0.0f) {
			sN = 0.0;
			tN = e;
			tD = c;
		}
		else if (sN > sD) {
			sN = sD;
			tN = e + b;
			tD = c;
		}
	}

	if (tN < 0.0f) {
		tN = 0.0f;

		if (-d < 0.0f)
			sN = 0.0f;
		else if (-d > a)
			sN = sD;
		else {
			sN = -d;
			sD = a;
		}
	}
	else if (tN > tD) {
		tN = tD;

		if ((-d + b) < 0.0)
			sN = 0.0;
		else if ((-d + b) > a)
			sN = sD;
		else {
			sN = (-d + b);
			sD = a;
		}
	}

	float sc{ std::abs(sN) < eps ? 0.0f : sN / sD };
	float tc{ std::abs(tN) < eps ? 0.0f : tN / tD };

	glm::vec3 dP{ -w - (u * sc) + (v * tc) };
	glm::vec3 dir{ cap2.centre() - cap1.centre() };
	if (glm::dot(dir, dP) < 0) {
		dP = -dP;
	}
	float penetration{ cap1.radius() + cap2.radius() - glm::length(dP) };

	return { penetration > 0, glm::normalize(dP), penetration };
}

CollisionInfo CollisionManager::isCollision(const SphereCollider& a, const CapsuleCollider& b) {
	glm::vec3 C{ a.centre() };
	glm::vec3 P{ b.P() };
	glm::vec3 Q{ b.Q() };

	glm::vec3 PQ{ Q - P };
	float t{ glm::dot(C - P, PQ) / glm::dot(PQ, PQ) };
	t = glm::clamp(t, 0.0f, 1.0f);
	glm::vec3 closest{ P + t * PQ };
	glm::vec3 dir{ b.centre() - a.centre() };
	glm::vec3 normal{ glm::normalize(closest - C) };
	float penetration{ b.radius() + a.radius() - glm::length(closest - C) };
	if (glm::dot(normal, dir) < 0)
		normal = -normal;

	return { penetration >= 0, normal, penetration };
}

CollisionInfo CollisionManager::isCollision(const CapsuleCollider& a, const SphereCollider& b) {
	CollisionInfo info = isCollision(b, a);
	info.normal = -info.normal;
	return info;
}

CollisionInfo CollisionManager::isCollision(const BoxCollider& box, const CapsuleCollider& cap)
{
	BoxCollider::Vertices v = box.vertices();

	glm::vec3 bx = glm::normalize(v[1] - v[0]);
	glm::vec3 by = glm::normalize(v[2] - v[0]);
	glm::vec3 bz = glm::normalize(v[4] - v[0]);

	glm::mat3 boxToWorld{ bx, by, bz };
	glm::mat3 worldToBox = glm::transpose(boxToWorld);

	float Lx = glm::length(v[1] - v[0]);
	float Ly = glm::length(v[2] - v[0]);
	float Lz = glm::length(v[4] - v[0]);

	glm::vec3 halfSize{ Lx * 0.5f, Ly * 0.5f, Lz * 0.5f };

	glm::vec3 boxCenter = box.centre();

	glm::vec3 P = worldToBox * (cap.P() - boxCenter);
	glm::vec3 Q = worldToBox * (cap.Q() - boxCenter);

	constexpr int NUM_SAMPLES = 10;

	CollisionInfo best{};
	best.isCollision = false;
	best.normal = glm::vec3(0.0f);
	best.penetration = 0.0f;

	bool anyHit = false;

	for (int i = 0; i <= NUM_SAMPLES; ++i)
	{
		float t = static_cast<float>(i) / static_cast<float>(NUM_SAMPLES);

		glm::vec3 pos = glm::mix(P, Q, t);

		glm::vec3 closestLocal = glm::clamp(pos, -halfSize, halfSize);

		glm::vec3 diffLocal = pos - closestLocal;
		float dist = glm::length(diffLocal);

		float penetration = cap.radius() - dist;
		if (penetration <= 0.0f)
			continue;

		anyHit = true;

		glm::vec3 normalLocal;
		if (dist > 1e-6f) {
			normalLocal = diffLocal / dist;
		}
		else {
			glm::vec3 capCenterLocal = 0.5f * (P + Q);
			if (glm::length2(capCenterLocal) > 1e-6f)
				normalLocal = glm::normalize(capCenterLocal);
			else
				normalLocal = glm::vec3(0.0f, 1.0f, 0.0f);
		}

		glm::vec3 normalWorld = glm::normalize(boxToWorld * normalLocal);

		if (!best.isCollision || penetration > best.penetration) {
			best.isCollision = true;
			best.normal = normalWorld;
			best.penetration = penetration;
		}
	}

	if (!anyHit)
		return { false, glm::vec3(0.0f), 0.0f };

	glm::vec3 centres = cap.centre() - box.centre();
	if (glm::dot(centres, best.normal) < 0.0f)
		best.normal = -best.normal;

	return best;
}


CollisionInfo CollisionManager::isCollision(const CapsuleCollider& a, const BoxCollider& b) {
	CollisionInfo info = isCollision(b, a);
	info.normal = -info.normal;
	return info;
}

CollisionInfo CollisionManager::isCollision(Collider* col1, Collider* col2) {
	return col1->collidesWith(*col2);
}	