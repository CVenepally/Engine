#include "Engine/Renderer/RendererUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
SamplerMode ConvertGLTFSamplerToMode(int magFilter, int minFilter, int wrapS, int wrapT)
{
	UNUSED(wrapT);
	bool isMagNearest = (magFilter == 9728); // NEAREST

	bool isMinNearest = (minFilter == 9728 || minFilter == 9984);
	bool usePoint = isMagNearest && isMinNearest;

	int wrapMode = wrapS;

	if(usePoint)
	{
		switch(wrapMode)
		{
		case 10497: return SamplerMode::POINT_WRAP;    // REPEAT
		case 33071: return SamplerMode::POINT_CLAMP;   // CLAMP_TO_EDGE
		case 33648: return SamplerMode::POINT_MIRROR;  // MIRRORED_REPEAT
		default:    return SamplerMode::POINT_CLAMP;   // Fallback
		}
	}
	else
	{
		switch(wrapMode)
		{
		case 10497: return SamplerMode::BILINEAR_WRAP;    // REPEAT
		case 33071: return SamplerMode::BILINEAR_CLAMP;   // CLAMP_TO_EDGE
		case 33648: return SamplerMode::BILINEAR_MIRROR;  // MIRRORED_REPEAT
		default:    return SamplerMode::BILINEAR_WRAP;    // Fallback
		}
	}
}
