#pragma once
#include "Engine/Core/HashedCaseInsensitiveString.hpp"
#include "Engine/Core/EngineCommon.hpp"
#include <string>
#include <map>

struct Vec2;
struct Vec3;
struct EulerAngles;
struct IntVec2;
struct IntVec3;
struct Rgba8;
struct IntRange;
struct FloatRange;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
class TypedPropertyBase
{
public:
	virtual ~TypedPropertyBase() {}
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename T>
class TypedProperty : public TypedPropertyBase
{
public:
	explicit TypedProperty(T const& data) : m_data(data) {}
	T m_data;
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
class NamedProperties
{
public:
	~NamedProperties();

	template<typename T>
	void SetValue(std::string const& keyName, T const& newValue);
	void SetValue(std::string const& keyName, char const* newValue);

	template<typename T>
	T GetValue(std::string const& keyName, T const& defaultValue) const;
 	char const* GetValue(std::string const& keyName, char const* defaultValue) const;	
	bool		GetValue(std::string const& keyName, bool defaultValue) const;
	int			GetValue(std::string const& keyName, int defaultValue) const;
	float		GetValue(std::string const& keyName, float defaultValue) const;
	Vec2		GetValue(std::string const& keyName, Vec2 const& defaultValue) const;
	Vec3		GetValue(std::string const& keyName, Vec3 const& defaultValue) const;
	EulerAngles	GetValue(std::string const& keyName, EulerAngles const& defaultValue) const;
	IntVec2		GetValue(std::string const& keyName, IntVec2 const& defaultValue) const;
	IntVec3		GetValue(std::string const& keyName, IntVec3 const& defaultValue) const;
	Rgba8		GetValue(std::string const& keyName, Rgba8 const& defaultValue) const;
	IntRange	GetValue(std::string const& keyName, IntRange const& defaultValue) const;
	FloatRange	GetValue(std::string const& keyName, FloatRange const& defaultValue) const;

	void		PopulateFromXMLElementAttributes(XmlElement const& element);

public:
	std::map<HashedCaseInsensitiveString, TypedPropertyBase*> m_keyValuePairs; 
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TEMPLATE IMPLEMENTATION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename T>
void NamedProperties::SetValue(std::string const& keyName, T const& newValue)
{
	TypedProperty<T>* prop = new TypedProperty<T>(newValue);
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	m_keyValuePairs[hcis] = prop;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename T>
inline T NamedProperties::GetValue(std::string const& keyName, T const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	// attempt a cast to the return types TP
	auto returnVal = dynamic_cast<TypedProperty<T>*>(result->second);
	if(returnVal)
	{
		return returnVal->m_data;
	}

	return defaultValue;
}
