// CraftCore - world-scoped event bus implementation.

#include "CraftEventBus.h"
#include "CraftCore.h"
#include "Engine/World.h"

UCraftEventBus* UCraftEventBus::Get(const UObject* WorldContextObject)
{
	if (WorldContextObject == nullptr)
	{
		return nullptr;
	}

	UWorld* World = WorldContextObject->GetWorld();
	return (World != nullptr) ? World->GetSubsystem<UCraftEventBus>() : nullptr;
}

FDelegateHandle UCraftEventBus::Subscribe(const FGameplayTag& ChannelTag, FCraftEventDelegate::FDelegate Listener)
{
	if (!ChannelTag.IsValid())
	{
		UE_LOG(LogCraftCore, Warning, TEXT("Subscribe ignored: invalid channel tag."));
		return FDelegateHandle();
	}

	if (!Listener.IsBound())
	{
		return FDelegateHandle();
	}

	return Channels.FindOrAdd(ChannelTag).Add(MoveTemp(Listener));
}

void UCraftEventBus::Unsubscribe(const FGameplayTag& ChannelTag, FDelegateHandle Handle)
{
	if (!Handle.IsValid())
	{
		return;
	}

	if (FCraftEventDelegate* Channel = Channels.Find(ChannelTag))
	{
		Channel->Remove(Handle);
		if (!Channel->IsBound())
		{
			Channels.Remove(ChannelTag);
		}
	}
}

void UCraftEventBus::Publish(const FCraftEvent& Event)
{
	if (!Event.Tag.IsValid())
	{
		UE_LOG(LogCraftCore, Verbose, TEXT("Publish ignored: invalid event tag."));
		return;
	}

	// Collect matching channels first so that subscribers may subscribe/unsubscribe inside callbacks
	// without invalidating the map iteration.
	TArray<FGameplayTag, TInlineAllocator<8>> MatchingChannels;
	for (const TPair<FGameplayTag, FCraftEventDelegate>& Pair : Channels)
	{
		if (Event.Tag.MatchesTag(Pair.Key))
		{
			MatchingChannels.Add(Pair.Key);
		}
	}

	for (const FGameplayTag& ChannelTag : MatchingChannels)
	{
		if (FCraftEventDelegate* Channel = Channels.Find(ChannelTag))
		{
			Channel->Broadcast(Event);
		}
	}
}
