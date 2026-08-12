#include "Engine/Core/NamedProperties.hpp"
#include "Engine/Core/Rgba8.hpp"
#include "Engine/Math/Vec2.hpp"
#include "Engine/Math/Vec3.hpp"
#include "Engine/Math/IntVec2.hpp"
#include "Engine/Math/IntVec3.hpp"
#include "Engine/Math/EulerAngles.hpp"
#include "Engine/Math/IntRange.hpp"
#include "Engine/Math/FloatRange.hpp"
#include "Engine/Core/StringUtils.hpp"

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
NamedProperties::~NamedProperties()
{
	for(auto iter = m_keyValuePairs.begin(); iter != m_keyValuePairs.end(); ++iter)
	{
		if(iter->second)
		{
			delete iter->second;
			iter->second = nullptr;
		}
	}

	m_keyValuePairs.clear();

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
void NamedProperties::SetValue(std::string const& keyName, char const* newValue)
{
	TypedProperty<std::string>* prop = new TypedProperty<std::string>(newValue);
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	m_keyValuePairs[hcis] = prop;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
char const* NamedProperties::GetValue(std::string const& keyName, char const* defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	// attempt a cast to the return types TP
	auto returnVal = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(returnVal)
	{
		return returnVal->m_data.c_str();
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool NamedProperties::GetValue(std::string const& keyName, bool defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asBool = dynamic_cast<TypedProperty<bool>*>(result->second);
	if(asBool)
	{
		return asBool->m_data;
	}

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		if(_stricmp(asString->m_data.c_str(), "true") == 0)
		{
			return true;
		}
		else if(_stricmp(asString->m_data.c_str(), "false") == 0)
		{
			return false;
		}
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		if(_stricmp(asCstr->m_data, "true") == 0)
		{
			return true;
		}
		else if(_stricmp(asCstr->m_data, "false") == 0)
		{
			return false;
		}
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
int NamedProperties::GetValue(std::string const& keyName, int defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asInt = dynamic_cast<TypedProperty<int>*>(result->second);
	if(asInt)
	{
		return asInt->m_data;
	}

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		return atoi(asString->m_data.c_str());
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		return atoi(asCstr->m_data);
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
float NamedProperties::GetValue(std::string const& keyName, float defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asFloat = dynamic_cast<TypedProperty<float>*>(result->second);
	if(asFloat)
	{
		return asFloat->m_data;
	}

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		return static_cast<float>(atof(asString->m_data.c_str()));
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		return static_cast<float>(atof(asCstr->m_data));
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Vec2 NamedProperties::GetValue(std::string const& keyName, Vec2 const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asVec2 = dynamic_cast<TypedProperty<Vec2>*>(result->second);
	if(asVec2)
	{
		return asVec2->m_data;
	}

	Vec2 resultVec = Vec2();

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		resultVec.SetFromText(asString->m_data.c_str());
		return resultVec;
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		resultVec.SetFromText(asCstr->m_data);
		return resultVec;
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Vec3 NamedProperties::GetValue(std::string const& keyName, Vec3 const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asVec3 = dynamic_cast<TypedProperty<Vec3>*>(result->second);
	if(asVec3)
	{
		return asVec3->m_data;
	}

	Vec3 resultVec = Vec3();

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		resultVec.SetFromText(asString->m_data.c_str());
		return resultVec;
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		resultVec.SetFromText(asCstr->m_data);
		return resultVec;
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
EulerAngles NamedProperties::GetValue(std::string const& keyName, EulerAngles const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asEuler = dynamic_cast<TypedProperty<EulerAngles>*>(result->second);
	if(asEuler)
	{
		return asEuler->m_data;
	}

	EulerAngles resultAngle = EulerAngles();

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		resultAngle.SetFromText(asString->m_data.c_str());
		return resultAngle;
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		resultAngle.SetFromText(asCstr->m_data);
		return resultAngle;
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
IntVec2 NamedProperties::GetValue(std::string const& keyName, IntVec2 const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asVec = dynamic_cast<TypedProperty<IntVec2>*>(result->second);
	if(asVec)
	{
		return asVec->m_data;
	}

	IntVec2 resultVec = IntVec2();

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		resultVec.SetFromText(asString->m_data.c_str());
		return resultVec;
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		resultVec.SetFromText(asCstr->m_data);
		return resultVec;
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
IntVec3 NamedProperties::GetValue(std::string const& keyName, IntVec3 const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asVec = dynamic_cast<TypedProperty<IntVec3>*>(result->second);
	if(asVec)
	{
		return asVec->m_data;
	}

	IntVec3 resultVec = IntVec3();

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		resultVec.SetFromText(asString->m_data.c_str());
		return resultVec;
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		resultVec.SetFromText(asCstr->m_data);
		return resultVec;
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
Rgba8 NamedProperties::GetValue(std::string const& keyName, Rgba8 const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asColor = dynamic_cast<TypedProperty<Rgba8>*>(result->second);
	if(asColor)
	{
		return asColor->m_data;
	}

	Rgba8 resultColor = Rgba8();

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		resultColor.SetFromText(asString->m_data.c_str());
		return resultColor;
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		resultColor.SetFromText(asCstr->m_data);
		return resultColor;
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
IntRange NamedProperties::GetValue(std::string const& keyName, IntRange const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asRange = dynamic_cast<TypedProperty<IntRange>*>(result->second);
	if(asRange)
	{
		return asRange->m_data;
	}

	IntRange resultRange = IntRange();

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		resultRange.SetFromText(asString->m_data.c_str());
		return resultRange;
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		resultRange.SetFromText(asCstr->m_data);
		return resultRange;
	}

	return defaultValue;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
FloatRange NamedProperties::GetValue(std::string const& keyName, FloatRange const& defaultValue) const
{
	HashedCaseInsensitiveString hcis = HashedCaseInsensitiveString(keyName);
	auto result = m_keyValuePairs.find(hcis);
	if(result == m_keyValuePairs.end())
	{
		return defaultValue;
	}

	auto asRange = dynamic_cast<TypedProperty<FloatRange>*>(result->second);
	if(asRange)
	{
		return asRange->m_data;
	}

	FloatRange resultRange = FloatRange();

	auto asString = dynamic_cast<TypedProperty<std::string>*>(result->second);
	if(asString)
	{
		resultRange.SetFromText(asString->m_data.c_str());
		return resultRange;
	}

	auto asCstr = dynamic_cast<TypedProperty<char const*>*>(result->second);
	if(asCstr)
	{
		resultRange.SetFromText(asCstr->m_data);
		return resultRange;
	}

	return defaultValue;
}

//------------------------------------------------------------------------------------------------------------------
void NamedProperties::PopulateFromXMLElementAttributes(XmlElement const& element)
{

	XmlAttribute const* attribute = element.FirstAttribute();

	while(attribute)
	{
		SetValue(attribute->Name(), attribute->Value());
		attribute = attribute->Next();
	}

}
