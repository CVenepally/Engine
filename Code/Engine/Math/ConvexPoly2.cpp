#include "Engine/Math/ConvexPoly2.hpp"
#include "Engine/Math/Plane2.hpp"
#include "Engine/Math/MathUtils.hpp"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
ConvexPoly2::ConvexPoly2(std::vector<Vec2> const& vertexPositions)
	: m_vertexPositions(vertexPositions)
{}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void ConvexPoly2::GetVertexPositions(std::vector<Vec2>& out_positions) const
{
	for(Vec2 const& pos : m_vertexPositions)
	{
		out_positions.push_back(pos);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::vector<Vec2> const& ConvexPoly2::GetVertexPositions() const
{
	return m_vertexPositions;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void ConvexPoly2::OffsetVertexPositions(Vec2 const& offset)
{
	for(Vec2& pos : m_vertexPositions)
	{
		pos += offset;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void ConvexPoly2::SplitPolyByPlane(Plane2 const& splitPLane, ConvexPoly2& out_frontPoly, ConvexPoly2& out_backPoly)
{
	std::vector<Vec2> frontPolyPos;
	std::vector<Vec2> backPolyPos;
	
	for(size_t posIndex = 0; posIndex < m_vertexPositions.size(); ++posIndex)
	{
		Vec2 startPos = m_vertexPositions[posIndex];
		Vec2 endPos = m_vertexPositions[(posIndex + 1) % m_vertexPositions.size()];

		if(IsPointBehindPlane2(startPos, splitPLane))
		{
			backPolyPos.push_back(startPos);
		}
		else
		{
			frontPolyPos.push_back(startPos);
		}

		float altitudeFromStart = splitPLane.GetAltitudeFromPoint(startPos);
		float altitudeFromEnd = splitPLane.GetAltitudeFromPoint(endPos);

		if(altitudeFromStart * altitudeFromEnd <= 0.f)
		{
			Vec2 fwdNormal = (endPos - startPos).GetNormalized();
			float forwardProjectedOnPlaneNormal = DotProduct2D(fwdNormal, splitPLane.m_normal);
			float intersectDistance = altitudeFromStart / (-forwardProjectedOnPlaneNormal);
			Vec2 intersectPos = startPos + fwdNormal * intersectDistance;
			frontPolyPos.push_back(intersectPos);
			backPolyPos.push_back(intersectPos);
		}
	}

	out_frontPoly = ConvexPoly2(frontPolyPos);
	out_backPoly= ConvexPoly2(backPolyPos);
}