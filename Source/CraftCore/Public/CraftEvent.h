// CraftCore - cross-module event contract.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "CraftEvent.generated.h"

/**
 * FCraftEvent
 * 职责: 跨模块广播用的弱类型事件载荷: 一个 GameplayTag 身份 + 若干通用字段。
 * 生命周期: 仅存在于 Publish 调用期间, 由事件总线按值传给订阅者; 不要在订阅回调里保存引用或指针。
 * 数据来源: 由发布方(玩法/世界)构造; Tag 必须已在 Config/DefaultGameplayTags.ini 登记。
 * 修改注意: 只做加法, 不要复用已有字段承载新语义; 强类型数据请走接口或只读快照, 不要塞进这里。
 */
USTRUCT()
struct CRAFTCORE_API FCraftEvent
{
	GENERATED_BODY()

	/** Event identity. Must be a registered GameplayTag. */
	UPROPERTY()
	FGameplayTag Tag;

	/** Who caused the event. Weak on purpose: subscribers must null-check. */
	UPROPERTY()
	TWeakObjectPtr<UObject> Source;

	/** Optional second object (e.g. crafted item, target). */
	UPROPERTY()
	TWeakObjectPtr<UObject> Target;

	/** Integer payload (e.g. item count, damage). Meaning depends on Tag. */
	UPROPERTY()
	int32 Amount = 0;

	/** Float payload (e.g. quality, distance). Meaning depends on Tag. */
	UPROPERTY()
	float Value = 0.0f;

	/** World location when relevant. */
	UPROPERTY()
	FVector Location = FVector::ZeroVector;

	FCraftEvent() = default;

	explicit FCraftEvent(const FGameplayTag& InTag)
		: Tag(InTag)
	{
	}
};

/** Listener signature used by UCraftEventBus channels. */
DECLARE_MULTICAST_DELEGATE_OneParam(FCraftEventDelegate, const FCraftEvent&);
