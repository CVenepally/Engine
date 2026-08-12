#include "Engine/Core/EventSystem.hpp"
//#include "Engine/Core/NamedStrings.hpp"
#include "Engine/Core/NamedProperties.hpp"
#include "Engine/Core/DevConsole.hpp"
#include "Game/EngineBuildPreferences.hpp"
//------------------------------------------------------------------------------------------------------------------
EventSystem* g_eventSystem = nullptr;

//------------------------------------------------------------------------------------------------------------------
EventSystem::EventSystem(EventSystemConfig const& config)
	: m_config(config)
{}


//------------------------------------------------------------------------------------------------------------------
EventSystem::~EventSystem()
{}


//------------------------------------------------------------------------------------------------------------------
void EventSystem::Startup()
{}


//------------------------------------------------------------------------------------------------------------------
void EventSystem::Shutdown()
{}


//------------------------------------------------------------------------------------------------------------------
void EventSystem::BeginFrame()
{}


//------------------------------------------------------------------------------------------------------------------
void EventSystem::EndFrame()
{}


//------------------------------------------------------------------------------------------------------------------
void EventSystem::SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	if(!functionPtr)
	{
		ERROR_AND_DIE("Invalid Function Pointer when subscribing to an event");
	}

	HCIS hcisString = HashedCaseInsensitiveString(eventName);

	auto result = m_subscriptionListByEventName.find(hcisString);

	if(result == m_subscriptionListByEventName.end())
	{
		SubscriptionList newSubscriptionList;
		
		m_subscriptionListByEventName[hcisString] = newSubscriptionList;

		m_eventList.push_back(hcisString);
	}

	EventFunctionSubscription* newEventSubscription = new EventFunctionSubscription(functionPtr);

	m_subscriptionListByEventName[hcisString].push_back(newEventSubscription);

}


//------------------------------------------------------------------------------------------------------------------
void EventSystem::UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	if(!functionPtr)
	{
		ERROR_AND_DIE("Invalid Function Pointer when unsubscribing to an event");
	}

	HCIS hcisString = HashedCaseInsensitiveString(eventName);
	auto result = m_subscriptionListByEventName.find(hcisString);

	if(result == m_subscriptionListByEventName.end())
	{
		return;
	}

	SubscriptionList& eventSubscriptionList = m_subscriptionListByEventName[hcisString];

	for(int function = 0; function < static_cast<int>(eventSubscriptionList.size()); ++function)
	{
		if(static_cast<EventFunctionSubscription*>(eventSubscriptionList[function])->m_functionPtr == functionPtr)
		{
			m_subscriptionListByEventName[hcisString].erase(eventSubscriptionList.begin() + function);
			return;
		}
	}
}

//------------------------------------------------------------------------------------------------------------------
void EventSystem::FireEvent(std::string const& eventName, EventArgs& args)
{
	std::scoped_lock<std::recursive_mutex> lock(m_eventMutex);

	HCIS hcisString = HashedCaseInsensitiveString(eventName);

	auto result = m_subscriptionListByEventName.find(hcisString);

	if(result == m_subscriptionListByEventName.end())
	{
		g_devConsole->AddLine(DevConsole::ERROR, Stringf("Event '%s' does not exist.", eventName.c_str()));
		return;
	}
	
	SubscriptionList& eventSubscriptionList = m_subscriptionListByEventName[eventName];

	for(int function = 0; function < static_cast<int>(eventSubscriptionList.size()); ++function)
	{
		bool fireResult = eventSubscriptionList[function]->Execute(args);

		if(fireResult)
		{
			return;
		}
	}
}

//------------------------------------------------------------------------------------------------------------------
void EventSystem::FireEvent(std::string const& eventName)
{
	std::scoped_lock<std::recursive_mutex> lock(m_eventMutex);

	EventArgs args;

	UNUSED(args);

	HCIS hcisString = HashedCaseInsensitiveString(eventName);

	auto result = m_subscriptionListByEventName.find(hcisString);

	if(result == m_subscriptionListByEventName.end())
	{
		DebuggerPrintf("Event %s does not exist.", eventName.c_str());
		return;
	}

	SubscriptionList& eventSubscriptionList = m_subscriptionListByEventName[eventName];

	for(int function = 0; function < static_cast<int>(eventSubscriptionList.size()); ++function)
	{
		bool fireResult = eventSubscriptionList[function]->Execute(args);

		if(fireResult)
		{
			return;
		}
	}

}

//------------------------------------------------------------------------------------------------------------------
void SubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{
	g_eventSystem->SubscribeEventCallbackFunction(eventName, functionPtr);
}

//------------------------------------------------------------------------------------------------------------------
void UnsubscribeEventCallbackFunction(std::string const& eventName, EventCallbackFunction functionPtr)
{

	g_eventSystem->UnsubscribeEventCallbackFunction(eventName, functionPtr);

}

//------------------------------------------------------------------------------------------------------------------
void FireEvent(std::string const& eventName, EventArgs& args)
{

	g_eventSystem->FireEvent(eventName, args);

}

//------------------------------------------------------------------------------------------------------------------
void FireEvent(std::string const& eventName)
{

	g_eventSystem->FireEvent(eventName);

}
