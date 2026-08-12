#pragma once

#include "Engine/Core/EngineCommon.hpp"
#include "Engine/Core/HashedCaseInsensitiveString.hpp"

#include <vector>
#include <string>
#include <map>
#include <mutex>

//------------------------------------------------------------------------------------------------------------------
typedef bool (*EventCallbackFunction)(EventArgs& args);

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
struct EventSubscriptionBase
{
	virtual bool Execute(EventArgs& args) = 0;
};

//------------------------------------------------------------------------------------------------------------------
struct EventFunctionSubscription : public EventSubscriptionBase
{
	EventFunctionSubscription(EventCallbackFunction functionPtr)
		: m_functionPtr(functionPtr)
	{}

	EventCallbackFunction m_functionPtr = nullptr;

	virtual bool Execute(EventArgs& args) override
	{
		return m_functionPtr(args);
	}
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename T>
struct EventObjectMethodSubscription : public EventSubscriptionBase
{
	typedef bool (T::*EventObjectMethodPtr)(EventArgs& args);

	EventObjectMethodSubscription(T* object, EventObjectMethodPtr method)
	: m_object(object)
	, m_objectMethod(method)
	{

	}

	T* m_object = nullptr;
	EventObjectMethodPtr m_objectMethod = nullptr;

	virtual bool Execute(EventArgs& args) override
	{
		return (m_object->*m_objectMethod)(args);
	}

};

//------------------------------------------------------------------------------------------------------------------
struct EventSystemConfig
{

};

//------------------------------------------------------------------------------------------------------------------
typedef std::vector<EventSubscriptionBase*> SubscriptionList;

//------------------------------------------------------------------------------------------------------------------
class EventSystem
{
	friend class DevConsole;

public:

	EventSystem(EventSystemConfig const& config);
	~EventSystem();

	void Startup();
	void Shutdown();
	void BeginFrame();
	void EndFrame();


	void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);
	void UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);

 	template <typename T>
 	void SubscribeEventCallbackObjectMethod(std::string const& eventName, T* objectPtr, bool(T::*method)(EventArgs& args));

	template <typename T>
	void UnsubscribeEventCallbackObjectMethod(std::string const& eventName, T* objectPtr, bool(T::* method)(EventArgs& args));

	void FireEvent(std::string const& eventName, EventArgs& args);
	void FireEvent(std::string const& eventName);


protected:
	EventSystemConfig					m_config;
	std::vector<HCIS>					m_eventList;
	std::map<HCIS, SubscriptionList>	m_subscriptionListByEventName;
	std::recursive_mutex				m_eventMutex;
};

void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);
void UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr);
void FireEvent(std::string const& eventName, EventArgs& args);
void FireEvent(std::string const& eventName);

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TEMPLATE IMPLEMENTATION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename T>
inline void EventSystem::SubscribeEventCallbackObjectMethod(std::string const& eventName, T* objectPtr, bool(T::*methodPtr)(EventArgs& args))
{
	if(!objectPtr || !methodPtr)
	{
		ERROR_AND_DIE("Invalid class or method pointer")
	}

	HCIS hcisString = HashedCaseInsensitiveString(eventName);

	auto result = m_subscriptionListByEventName.find(hcisString);

	if(result == m_subscriptionListByEventName.end())
	{
		SubscriptionList newSubscriptionList;

		m_subscriptionListByEventName[hcisString] = newSubscriptionList;

		m_eventList.push_back(hcisString);
	}

	EventObjectMethodSubscription<T>* newSubscription = new EventObjectMethodSubscription<T>(objectPtr, methodPtr);
	m_subscriptionListByEventName[hcisString].push_back(newSubscription);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------
template<typename T>
inline void EventSystem::UnsubscribeEventCallbackObjectMethod(std::string const& eventName, T* objectPtr, bool(T::*methodPtr)(EventArgs& args))
{
	if(!objectPtr || !methodPtr)
	{
		ERROR_AND_DIE("Invalid class or method pointer")
	}

	HCIS hcisString = HashedCaseInsensitiveString(eventName);
	auto result = m_subscriptionListByEventName.find(hcisString);

	if(result == m_subscriptionListByEventName.end())
	{
		return;
	}

	SubscriptionList& eventSubscriptionList = m_subscriptionListByEventName[hcisString];

	for(int method = 0; method < static_cast<int>(eventSubscriptionList.size()); ++method)
	{
		if(static_cast<EventObjectMethodSubscription<T>*>(eventSubscriptionList[method])->m_objectMethod == methodPtr)
		{
			m_subscriptionListByEventName[hcisString].erase(eventSubscriptionList.begin() + method);
			return;
		}
	}
}
