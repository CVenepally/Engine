#include "Engine/Core/BufferUtils.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Core/Vertex_PCU.hpp"
#include "Engine/Core/Vertex_PCUTBN.hpp"

#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/Vec4.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/IntVec3.hpp"
#include "Engine/Math/AABB2.hpp"
#include "Engine/Math/AABB3.hpp"
#include "Engine/Math/OBB2.hpp"
#include "Engine/Math/OBB3.hpp"
#include "Engine/Math/Plane2.hpp"
#include "Engine/Math/Plane3.hpp"
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
eBufferEndian GetPlatformNativeEndianness()
{
	unsigned short i = 0x0001;
	unsigned char* shortAsChar = reinterpret_cast<unsigned char*>(&i);
	if(shortAsChar[0] == 0x01)
	{
		return ENDIAN_LITTLE;
	}
	else
	{
		return ENDIAN_BIG;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
BufferParser::BufferParser(unsigned char const* bufferToParse, size_t sizeInBytes)
	: m_dataStart(bufferToParse)
	, m_dataSize(sizeInBytes)
{}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
BufferParser::BufferParser(std::vector<unsigned char> const& bufferToParse)
	: m_dataStart(bufferToParse.data())
	, m_dataSize(bufferToParse.size())
{}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned char BufferParser::ParseByte()
{
	if(m_currentReadOffSet >= m_dataSize)
	{
		ERROR_AND_DIE("Attempted to read beyond the end of buffer!")
	}

	unsigned char byteValue = m_dataStart[m_currentReadOffSet];
	m_currentReadOffSet += 1;
	return byteValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
char BufferParser::ParseChar()
{
	if(m_currentReadOffSet >= m_dataSize)
	{
		ERROR_AND_DIE("Attempted to read beyond the end of buffer!")
	}

	char byteValue = static_cast<char>(m_dataStart[m_currentReadOffSet]);
	m_currentReadOffSet += 1;

	return byteValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool BufferParser::ParseBool()
{
	return ParseByte() == 1;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short BufferParser::ParseUshort()
{
	unsigned short finalValue;
	unsigned char* shortAsUchar = reinterpret_cast<unsigned char*>(&finalValue);

	if(m_swapByteOrder)
	{
		shortAsUchar[1] = ParseByte();
		shortAsUchar[0] = ParseByte();
	}
	else
	{
		shortAsUchar[0] = ParseByte();
		shortAsUchar[1] = ParseByte();
	}

	return finalValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
short BufferParser::ParseShort()
{
	short finalValue;
	unsigned char* shortAsUchar = reinterpret_cast<unsigned char*>(&finalValue);

	if(m_swapByteOrder)
	{
		shortAsUchar[1] = ParseByte();
		shortAsUchar[0] = ParseByte();
	}
	else
	{
		shortAsUchar[0] = ParseByte();
		shortAsUchar[1] = ParseByte();
	}

	return finalValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t BufferParser::ParseUint32()
{
	uint32_t finalValue;
	unsigned char* intAsUchar = reinterpret_cast<unsigned char*>(&finalValue);

	if(m_swapByteOrder)
	{
		intAsUchar[3] = ParseByte();
		intAsUchar[2] = ParseByte();
		intAsUchar[1] = ParseByte();
		intAsUchar[0] = ParseByte();
	}
	else
	{
		intAsUchar[0] = ParseByte();
		intAsUchar[1] = ParseByte();
		intAsUchar[2] = ParseByte();
		intAsUchar[3] = ParseByte();
	}

	return finalValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t BufferParser::ParseInt32()
{
	int32_t finalValue;
	unsigned char* intAsUchar = reinterpret_cast<unsigned char*>(&finalValue);

	if(m_swapByteOrder)
	{
		intAsUchar[3] = ParseByte();
		intAsUchar[2] = ParseByte();
		intAsUchar[1] = ParseByte();
		intAsUchar[0] = ParseByte();
	}
	else
	{
		intAsUchar[0] = ParseByte();
		intAsUchar[1] = ParseByte();
		intAsUchar[2] = ParseByte();
		intAsUchar[3] = ParseByte();
	}

	return finalValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
uint64_t BufferParser::ParseUint64()
{
	uint64_t finalValue;
	unsigned char* intAsUchar = reinterpret_cast<unsigned char*>(&finalValue);

	if(m_swapByteOrder)
	{
		intAsUchar[7] = ParseByte();
		intAsUchar[6] = ParseByte();
		intAsUchar[5] = ParseByte();
		intAsUchar[4] = ParseByte();
		intAsUchar[3] = ParseByte();
		intAsUchar[2] = ParseByte();
		intAsUchar[1] = ParseByte();
		intAsUchar[0] = ParseByte();
	}
	else
	{
		intAsUchar[0] = ParseByte();
		intAsUchar[1] = ParseByte();
		intAsUchar[2] = ParseByte();
		intAsUchar[3] = ParseByte();
		intAsUchar[4] = ParseByte();
		intAsUchar[5] = ParseByte();
		intAsUchar[6] = ParseByte();
		intAsUchar[7] = ParseByte();
	}

	return finalValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
int64_t BufferParser::ParseInt64()
{
	int64_t finalValue;
	unsigned char* intAsUchar = reinterpret_cast<unsigned char*>(&finalValue);

	if(m_swapByteOrder)
	{
		intAsUchar[7] = ParseByte();
		intAsUchar[6] = ParseByte();
		intAsUchar[5] = ParseByte();
		intAsUchar[4] = ParseByte();
		intAsUchar[3] = ParseByte();
		intAsUchar[2] = ParseByte();
		intAsUchar[1] = ParseByte();
		intAsUchar[0] = ParseByte();
	}
	else
	{
		intAsUchar[0] = ParseByte();
		intAsUchar[1] = ParseByte();
		intAsUchar[2] = ParseByte();
		intAsUchar[3] = ParseByte();
		intAsUchar[4] = ParseByte();
		intAsUchar[5] = ParseByte();
		intAsUchar[6] = ParseByte();
		intAsUchar[7] = ParseByte();
	}

	return finalValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
float BufferParser::ParseFloat()
{
	float finalValue;
	unsigned char* floatAsArrayOfBytes = reinterpret_cast<unsigned char*>(&finalValue);

	if(m_swapByteOrder)
	{
		floatAsArrayOfBytes[3] = ParseByte();
		floatAsArrayOfBytes[2] = ParseByte();
		floatAsArrayOfBytes[1] = ParseByte();
		floatAsArrayOfBytes[0] = ParseByte();
	}
	else
	{
		floatAsArrayOfBytes[0] = ParseByte();
		floatAsArrayOfBytes[1] = ParseByte();
		floatAsArrayOfBytes[2] = ParseByte();
		floatAsArrayOfBytes[3] = ParseByte();
	}
	
	return finalValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
double BufferParser::ParseDouble()
{
	double finalValue;
	unsigned char* doubleAsUchar = reinterpret_cast<unsigned char*>(&finalValue);

	if(m_swapByteOrder)
	{
		doubleAsUchar[7] = ParseByte();
		doubleAsUchar[6] = ParseByte();
		doubleAsUchar[5] = ParseByte();
		doubleAsUchar[4] = ParseByte();
		doubleAsUchar[3] = ParseByte();
		doubleAsUchar[2] = ParseByte();
		doubleAsUchar[1] = ParseByte();
		doubleAsUchar[0] = ParseByte();
	}
	else
	{
		doubleAsUchar[0] = ParseByte();
		doubleAsUchar[1] = ParseByte();
		doubleAsUchar[2] = ParseByte();
		doubleAsUchar[3] = ParseByte();
		doubleAsUchar[4] = ParseByte();
		doubleAsUchar[5] = ParseByte();
		doubleAsUchar[6] = ParseByte();
		doubleAsUchar[7] = ParseByte();
	}

	return finalValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferParser::ParseStringZeroTerminated(std::string& out_string)
{
	while(true)
	{
		unsigned char parsedByte = ParseByte();
		if(parsedByte == '\0')
		{
			break;
		}
		out_string += parsedByte;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferParser::ParseStringLengthPreceeded(std::string& out_string)
{
	uint32_t stringLength = ParseUint32();

	for(uint32_t i = 0; i < stringLength; i++)
	{
		out_string += ParseByte();
	}

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Vec2 BufferParser::ParseVec2()
{
	Vec2 finalVec;
	finalVec.x = ParseFloat();
	finalVec.y = ParseFloat();
	return finalVec;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Vec3 BufferParser::ParseVec3()
{
	Vec3 finalVec;
	finalVec.x = ParseFloat();
	finalVec.y = ParseFloat();
	finalVec.z = ParseFloat();
	return finalVec;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Vec4 BufferParser::ParseVec4()
{
	Vec4 finalVec;
	finalVec.x = ParseFloat();
	finalVec.y = ParseFloat();
	finalVec.z = ParseFloat();
	finalVec.w = ParseFloat();
	return finalVec;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
IntVec2 BufferParser::ParseIntVec2()
{
	IntVec2 finalVec;
	finalVec.x = ParseInt32();
	finalVec.y = ParseInt32();
	return finalVec;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
IntVec3 BufferParser::ParseIntVec3()
{
	IntVec3 finalVec;
	finalVec.x = ParseInt32();
	finalVec.y = ParseInt32();
	finalVec.z = ParseInt32();
	return finalVec;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Rgba8 BufferParser::ParseRgba8()
{
	Rgba8 color;
	color.r = ParseByte();
	color.g = ParseByte();
	color.b = ParseByte();
	color.a = ParseByte();
	return color;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Rgba8 BufferParser::ParseRgb()
{
	Rgba8 color;
	color.r = ParseByte();
	color.g = ParseByte();
	color.b = ParseByte();
	color.a = 255;
	return color;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
AABB2 BufferParser::ParseAABB2()
{
	AABB2 box;
	box.m_mins = ParseVec2();
	box.m_maxs = ParseVec2();
	return box;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
AABB3 BufferParser::ParseAABB3()
{
	AABB3 box;
	box.m_mins = ParseVec3();
	box.m_maxs = ParseVec3();
	return box;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
OBB2 BufferParser::ParseOBB2()
{
	OBB2 box;
	box.m_center		= ParseVec2();
	box.m_iBasisNormal	= ParseVec2();
	box.m_halfDimension = ParseVec2();
	return box;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
OBB3 BufferParser::ParseOBB3()
{
	OBB3 box;
	box.m_center			= ParseVec3();
	box.m_iBasis			= ParseVec3();
	box.m_jBasis			= ParseVec3();
	box.m_kBasis			= ParseVec3();
	box.m_halfDimensions	= ParseVec3();
	return box;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Plane2 BufferParser::ParsePlane2()
{
	Plane2 plane;
	plane.m_normal = ParseVec2();
	plane.m_distanceFromOrigin = ParseFloat();
	return plane;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Plane3 BufferParser::ParsePlane3()
{
	Plane3 plane;
	plane.m_normal = ParseVec3();
	plane.m_distanceFromOrigin = ParseFloat();
	return plane;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Vertex_PCU BufferParser::ParseVertexPCU()
{
	Vertex_PCU pcu;
	pcu.m_position = ParseVec3();
	pcu.m_color = ParseRgba8();
	pcu.m_uvTexCoords = ParseVec2();
	return pcu;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Vertex_PCUTBN BufferParser::ParseVertexPCUTBN()
{
	Vertex_PCUTBN pcutbn;
	pcutbn.m_position	= ParseVec3();
	pcutbn.m_color		= ParseRgba8();
	pcutbn.m_uvCoords	= ParseVec2();
	pcutbn.m_tangent	= ParseVec3();
	pcutbn.m_bitangent	= ParseVec3();
	pcutbn.m_normal		= ParseVec3();
	return pcutbn;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferParser::SetEndianMode(eBufferEndian endianMode)
{
	if(endianMode == ENDIAN_NATIVE)
	{
		m_endianness = GetPlatformNativeEndianness();
	}
	else
	{
		m_endianness = endianMode;
	}

	if(m_endianness != GetPlatformNativeEndianness())
	{
		m_swapByteOrder = true;
	}
	else
	{
		m_swapByteOrder = false;
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferParser::JumpToOffset(size_t offsetFromStart)
{
	if(offsetFromStart > m_dataSize)
	{
		ERROR_AND_DIE("JumpToOffset: offset is beyond the end of buffer!");
	}
	m_currentReadOffSet = offsetFromStart;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
// BUFFER WRITER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
BufferWriter::BufferWriter(std::vector<unsigned char>& bufferToWriteTo)
	:m_bufferToWriteTo(bufferToWriteTo)
{
	m_endianness = GetPlatformNativeEndianness();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendByte(unsigned char byteToAppend)
{
	m_bufferToWriteTo.push_back(byteToAppend);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendChar(char charToAppend)
{
	m_bufferToWriteTo.push_back(static_cast<unsigned char>(charToAppend));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendUshort(unsigned short ushortToAppend)
{
	unsigned char* ushortAsByteArray = reinterpret_cast<unsigned char*>(&ushortToAppend);

	if(m_swapByteOrder)
	{
		AppendByte(ushortAsByteArray[1]);
		AppendByte(ushortAsByteArray[0]);
	}
	else
	{
		AppendByte(ushortAsByteArray[0]);
		AppendByte(ushortAsByteArray[1]);
	}
	
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendShort(short shortToAppend)
{
	unsigned char* shortAsByteArray = reinterpret_cast<unsigned char*>(&shortToAppend);
	if(m_swapByteOrder)
	{
		AppendByte(shortAsByteArray[1]);
		AppendByte(shortAsByteArray[0]);
	}
	else
	{
		AppendByte(shortAsByteArray[0]);
		AppendByte(shortAsByteArray[1]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendUint32(uint32_t uintToAppend)
{
	unsigned char* uintAsByteArray = reinterpret_cast<unsigned char*>(&uintToAppend);
	if(m_swapByteOrder)
	{
		AppendByte(uintAsByteArray[3]);
		AppendByte(uintAsByteArray[2]);
		AppendByte(uintAsByteArray[1]);
		AppendByte(uintAsByteArray[0]);
	}
	else
	{
		AppendByte(uintAsByteArray[0]);
		AppendByte(uintAsByteArray[1]);
		AppendByte(uintAsByteArray[2]);
		AppendByte(uintAsByteArray[3]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendInt32(int32_t intToAppend)
{
	unsigned char* intAsByteArray = reinterpret_cast<unsigned char*>(&intToAppend);
	if(m_swapByteOrder)
	{
		AppendByte(intAsByteArray[3]);
		AppendByte(intAsByteArray[2]);
		AppendByte(intAsByteArray[1]);
		AppendByte(intAsByteArray[0]);
	}
	else
	{
		AppendByte(intAsByteArray[0]);
		AppendByte(intAsByteArray[1]);
		AppendByte(intAsByteArray[2]);
		AppendByte(intAsByteArray[3]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendUint64(uint64_t uint64ToAppend)
{
	unsigned char* uintAsByteArray = reinterpret_cast<unsigned char*>(&uint64ToAppend);

	if(m_swapByteOrder)
	{
		AppendByte(uintAsByteArray[7]);
		AppendByte(uintAsByteArray[6]);
		AppendByte(uintAsByteArray[5]);
		AppendByte(uintAsByteArray[4]);
		AppendByte(uintAsByteArray[3]);
		AppendByte(uintAsByteArray[2]);
		AppendByte(uintAsByteArray[1]);
		AppendByte(uintAsByteArray[0]);
	}
	else
	{
		AppendByte(uintAsByteArray[0]);
		AppendByte(uintAsByteArray[1]);
		AppendByte(uintAsByteArray[2]);
		AppendByte(uintAsByteArray[3]);
		AppendByte(uintAsByteArray[4]);
		AppendByte(uintAsByteArray[5]);
		AppendByte(uintAsByteArray[6]);
		AppendByte(uintAsByteArray[7]);
	}

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendInt64(int64_t int64ToAppend)
{
	unsigned char* intAsByteArray = reinterpret_cast<unsigned char*>(&int64ToAppend);
	if(m_swapByteOrder)
	{
		AppendByte(intAsByteArray[7]);
		AppendByte(intAsByteArray[6]);
		AppendByte(intAsByteArray[5]);
		AppendByte(intAsByteArray[4]);
		AppendByte(intAsByteArray[3]);
		AppendByte(intAsByteArray[2]);
		AppendByte(intAsByteArray[1]);
		AppendByte(intAsByteArray[0]);
	}
	else
	{
		AppendByte(intAsByteArray[0]);
		AppendByte(intAsByteArray[1]);
		AppendByte(intAsByteArray[2]);
		AppendByte(intAsByteArray[3]);
		AppendByte(intAsByteArray[4]);
		AppendByte(intAsByteArray[5]);
		AppendByte(intAsByteArray[6]);
		AppendByte(intAsByteArray[7]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendFloat(float floatToAppend)
{
	unsigned char* floatAsByteArray = reinterpret_cast<unsigned char*>(&floatToAppend);

	if(m_swapByteOrder)
	{
		AppendByte(floatAsByteArray[3]);
		AppendByte(floatAsByteArray[2]);
		AppendByte(floatAsByteArray[1]);
		AppendByte(floatAsByteArray[0]);
	}
	else
	{
		AppendByte(floatAsByteArray[0]);
		AppendByte(floatAsByteArray[1]);
		AppendByte(floatAsByteArray[2]);
		AppendByte(floatAsByteArray[3]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendDouble(double doubleToAppend)
{
	unsigned char* doubleAsByteArray = reinterpret_cast<unsigned char*>(&doubleToAppend);
	if(m_swapByteOrder)
	{
		AppendByte(doubleAsByteArray[7]);
		AppendByte(doubleAsByteArray[6]);
		AppendByte(doubleAsByteArray[5]);
		AppendByte(doubleAsByteArray[4]);
		AppendByte(doubleAsByteArray[3]);
		AppendByte(doubleAsByteArray[2]);
		AppendByte(doubleAsByteArray[1]);
		AppendByte(doubleAsByteArray[0]);
	}
	else
	{
		AppendByte(doubleAsByteArray[0]);
		AppendByte(doubleAsByteArray[1]);
		AppendByte(doubleAsByteArray[2]);
		AppendByte(doubleAsByteArray[3]);
		AppendByte(doubleAsByteArray[4]);
		AppendByte(doubleAsByteArray[5]);
		AppendByte(doubleAsByteArray[6]);
		AppendByte(doubleAsByteArray[7]);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendStringZeroTerminated(std::string const& zeroTerminatedString)
{
	for(unsigned char letter : zeroTerminatedString)
	{
		AppendByte(letter);
	}

	if(zeroTerminatedString.empty() || zeroTerminatedString.back() != '\0')
	{
		AppendByte('\0');
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendStringLengthPreceeded(std::string const& stringToAppend)
{
	size_t stringLength = stringToAppend.size();
	AppendUint64(stringLength);

	for(unsigned char letter : stringToAppend)
	{
		AppendByte(letter);
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendVec2(Vec2 const& vec2ToAppend)
{
	AppendFloat(vec2ToAppend.x);
	AppendFloat(vec2ToAppend.y);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendVec3(Vec3 const& vec3ToAppend)
{
	AppendFloat(vec3ToAppend.x);
	AppendFloat(vec3ToAppend.y);
	AppendFloat(vec3ToAppend.z);

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendVec4(Vec4 const& vec4ToAppend)
{
	AppendFloat(vec4ToAppend.x);
	AppendFloat(vec4ToAppend.y);
	AppendFloat(vec4ToAppend.z);
	AppendFloat(vec4ToAppend.w);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendIntVec2(IntVec2 const& intVec2ToAppend)
{
	AppendInt32(intVec2ToAppend.x);
	AppendInt32(intVec2ToAppend.y);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendIntVec3(IntVec3 const& intVec3ToAppend)
{
	AppendInt32(intVec3ToAppend.x);
	AppendInt32(intVec3ToAppend.y);
	AppendInt32(intVec3ToAppend.z);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendRgba8(Rgba8 rgba8ToAppend)
{
	AppendByte(rgba8ToAppend.r);
	AppendByte(rgba8ToAppend.g);
	AppendByte(rgba8ToAppend.b);
	AppendByte(rgba8ToAppend.a);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendAABB2(AABB2 const& aabb2ToAppend)
{
	AppendVec2(aabb2ToAppend.m_mins);
	AppendVec2(aabb2ToAppend.m_maxs);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendAABB3(AABB3 const& aabb3ToAppend)
{
	AppendVec3(aabb3ToAppend.m_mins);
	AppendVec3(aabb3ToAppend.m_maxs);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendOBB2(OBB2 const& obb2ToAppend)
{
	AppendVec2(obb2ToAppend.m_center);
	AppendVec2(obb2ToAppend.m_iBasisNormal);
	AppendVec2(obb2ToAppend.m_halfDimension);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendOBB3(OBB3 const& obb3ToAppend)
{
	AppendVec3(obb3ToAppend.m_center);
	AppendVec3(obb3ToAppend.m_iBasis);
	AppendVec3(obb3ToAppend.m_jBasis);
	AppendVec3(obb3ToAppend.m_kBasis);
	AppendVec3(obb3ToAppend.m_halfDimensions);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendPlane2(Plane2 const& plane2ToAppend)
{
	AppendVec2(plane2ToAppend.m_normal);
	AppendFloat(plane2ToAppend.m_distanceFromOrigin);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendPlane3(Plane3 const& plane3ToAppend)
{
	AppendVec3(plane3ToAppend.m_normal);
	AppendFloat(plane3ToAppend.m_distanceFromOrigin);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendVertexPCU(Vertex_PCU const& vertexPCUToAppend)
{
	AppendVec3(vertexPCUToAppend.m_position);
	AppendRgba8(vertexPCUToAppend.m_color);
	AppendVec2(vertexPCUToAppend.m_uvTexCoords);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::AppendVertexPCUTBN(Vertex_PCUTBN const& vertexPCUTBNToAppend)
{
	AppendVec3(vertexPCUTBNToAppend.m_position);
	AppendRgba8(vertexPCUTBNToAppend.m_color);
	AppendVec2(vertexPCUTBNToAppend.m_uvCoords);
	AppendVec3(vertexPCUTBNToAppend.m_tangent);
	AppendVec3(vertexPCUTBNToAppend.m_bitangent);
	AppendVec3(vertexPCUTBNToAppend.m_normal);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::RandomAccessOverwriteUint32(uint32_t newUint32, size_t position)
{
	if(position + 4 > m_bufferToWriteTo.size())
	{
		ERROR_AND_DIE("RandomAccessOverwriteUint32: position is out of bounds!");
	}

	unsigned char* uintAsByteArray = reinterpret_cast<unsigned char*>(&newUint32);
	if(m_swapByteOrder)
	{
		m_bufferToWriteTo[position + 0] = uintAsByteArray[3];
		m_bufferToWriteTo[position + 1] = uintAsByteArray[2];
		m_bufferToWriteTo[position + 2] = uintAsByteArray[1];
		m_bufferToWriteTo[position + 3] = uintAsByteArray[0];
	}
	else
	{
		m_bufferToWriteTo[position + 0] = uintAsByteArray[0];
		m_bufferToWriteTo[position + 1] = uintAsByteArray[1];
		m_bufferToWriteTo[position + 2] = uintAsByteArray[2];
		m_bufferToWriteTo[position + 3] = uintAsByteArray[3];
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void BufferWriter::SetEndianMode(eBufferEndian endianMode)
{
	if(endianMode == ENDIAN_NATIVE)
		m_endianness = GetPlatformNativeEndianness();
	else
		m_endianness = endianMode;

	m_swapByteOrder = (m_endianness != GetPlatformNativeEndianness());
}

