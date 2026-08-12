#pragma once
#include <vector>
#include "Engine/Math/Vec2.hpp"

struct Plane2;

struct ConvexPoly2
{
	ConvexPoly2() = default;
	explicit ConvexPoly2(std::vector<Vec2> const& vertexPositions);
	~ConvexPoly2() = default;

	void GetVertexPositions(std::vector<Vec2>& out_positions) const;
	std::vector<Vec2> const& GetVertexPositions() const;
	void OffsetVertexPositions(Vec2 const& offset);
	void SplitPolyByPlane(Plane2 const& splitPLane, ConvexPoly2& out_frontPoly, ConvexPoly2& out_backPoly);

public:
	std::vector<Vec2> m_vertexPositions;		
};