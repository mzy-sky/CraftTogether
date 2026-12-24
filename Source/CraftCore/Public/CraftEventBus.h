// CraftCore - world-scoped event bus (the only asynchronous channel between gameplay layers).

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CraftEvent.h"
#include "CraftEventBus.generated.h"

/**
 * UCraftEventBus
 * 职责: 世界级的跨模块事件通道, 是 CraftWorld / CraftGameplay / CraftUI 之间唯一的异步广播路径。
 * 生命周期: 随 UWorld 创建与销毁 (UWorldSubsystem); 通过 UCraftEventBus::Get(WorldContext) 取用。
 * 数据来源: 发布方构造 FCraftEvent 并调用 Publish; 订阅方按频道 Tag 注册/注销。
 * 修改注意: 仅做分发, 不保存事件历史、不做重放; 订阅者持有 FDelegateHandle 并在 EndPlay / 析构时 Unsubscribe。
 *           频道匹配规则: 发布标签是订阅标签本身或其子标签即命中 (FGameplayTag::MatchesTag)。
 */
UCLASS()
class CRAFTCORE_API UCraftEventBus : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/** Convenience accessor. Returns nullptr when the world context has no valid world. */
	static UCraftEventBus* Get(const UObject* WorldContextObject);

	/**
	 * Register a listener on a channel tag (receives the channel tag and all of its child tags).
	 * @param ChannelTag registered GameplayTag identifying the channel
	 * @param Listener   delegate invoked on every matching publish
	 * @return handle used for Unsubscribe; invalid handle when ChannelTag is not valid
	 */
	FDelegateHandle Subscribe(const FGameplayTag& ChannelTag, FCraftEventDelegate::FDelegate Listener);

	/** Remove a previously registered listener. Safe to call with an invalid handle. */
	void Unsubscribe(const FGameplayTag& ChannelTag, FDelegateHandle Handle);

	/** Broadcast an event to every channel whose tag matches Event.Tag. Invalid tags are ignored and logged. */
	void Publish(const FCraftEvent& Event);

private:
	TMap<FGameplayTag, FCraftEventDelegate> Channels;
};
