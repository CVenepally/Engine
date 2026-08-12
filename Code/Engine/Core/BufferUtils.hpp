#pragma once
#include <vector>
#include <string>

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Vec2;
struct Vec3;
struct Vec4;
struct IntVec2;
struct IntVec3;
struct Rgba8;
struct AABB2;
struct AABB3;
struct OBB2;
struct OBB3;
struct Plane2;
struct Plane3;
struct Vertex_PCU;
struct Vertex_PCUTBN;
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
enum eBufferEndian
{
	ENDIAN_NATIVE,
	ENDIAN_LITTLE,
	ENDIAN_BIG,
};
eBufferEndian GetPlatformNativeEndianness();

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
class BufferParser
{
public:
	BufferParser(unsigned char const* bufferToParse, size_t sizeInBytes);
	BufferParser(std::vector<unsigned char> const& bufferToParse);

	unsigned char	ParseByte();
	char			ParseChar();
	bool			ParseBool();
	unsigned short	ParseUshort();
	short			ParseShort();
	uint32_t		ParseUint32();
	int32_t			ParseInt32();
	uint64_t		ParseUint64();
	int64_t			ParseInt64();
	float			ParseFloat();
	double			ParseDouble();

	void			ParseStringZeroTerminated(std::string& out_string);
	void			ParseStringLengthPreceeded(std::string& out_string);

	Vec2			ParseVec2();
	Vec3			ParseVec3();
	Vec4			ParseVec4();
	IntVec2			ParseIntVec2();
	IntVec3			ParseIntVec3();
	Rgba8			ParseRgba8();
	Rgba8			ParseRgb();
	AABB2			ParseAABB2();
	AABB3			ParseAABB3();
	OBB2			ParseOBB2();
	OBB3			ParseOBB3();
	Plane2			ParsePlane2();
	Plane3			ParsePlane3();
	Vertex_PCU		ParseVertexPCU();
	Vertex_PCUTBN	ParseVertexPCUTBN();

	void			SetEndianMode(eBufferEndian endianMode);
	void			JumpToOffset(size_t offsetFromStart);

public:
	unsigned char const*	m_dataStart			= nullptr;
	size_t					m_dataSize			= 0;
	size_t					m_currentReadOffSet = 0;
	eBufferEndian			m_endianness		= ENDIAN_NATIVE;
	bool					m_swapByteOrder		= false;
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
class BufferWriter
{
public:
	BufferWriter(std::vector<unsigned char>& bufferToWriteTo);

	void	AppendByte(unsigned char byteToAppend);
	void	AppendChar(char charToAppend);
	void	AppendUshort(unsigned short ushortToAppend);
	void	AppendShort(short shortToAppend);
	void	AppendUint32(uint32_t uintToAppend);
	void	AppendInt32(int32_t intToAppend);
	void	AppendUint64(uint64_t uint64ToAppend);
	void	AppendInt64(int64_t int64ToAppend);
	void	AppendFloat(float floatToAppend);
	void	AppendDouble(double doubleToAppend);

	void	AppendStringZeroTerminated(std::string const& zeroTerminatedString);
	void	AppendStringLengthPreceeded(std::string const& stringToAppend);

	void	AppendVec2(Vec2 const& vec2ToAppend);
	void	AppendVec3(Vec3 const& vec3ToAppend);
	void	AppendVec4(Vec4 const& vec4ToAppend);
	void	AppendIntVec2(IntVec2 const& intVec2ToAppend);
	void	AppendIntVec3(IntVec3 const& intVec3ToAppend);
	void	AppendRgba8(Rgba8 rgba8ToAppend);
	void	AppendAABB2(AABB2 const& aabb2ToAppend);
	void	AppendAABB3(AABB3 const& aabb3ToAppend);
	void	AppendOBB2(OBB2 const& obb2ToAppend);
	void	AppendOBB3(OBB3 const& obb3ToAppend);
	void	AppendPlane2(Plane2 const& plane2ToAppend);
	void	AppendPlane3(Plane3 const& plane3ToAppend);
	void	AppendVertexPCU(Vertex_PCU const& vertexPCUToAppend);
	void	AppendVertexPCUTBN(Vertex_PCUTBN const& vertexPCUTBNToAppend);

	void	RandomAccessOverwriteUint32(uint32_t newUint32, size_t position);

	void	SetEndianMode(eBufferEndian endianMode);

private:
	std::vector<unsigned char>& m_bufferToWriteTo;
	eBufferEndian m_endianness = ENDIAN_NATIVE;
	bool m_swapByteOrder = false;
};