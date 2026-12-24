// CraftTests - contract tests for UCraftEventBus (Craft.Core.EventBus).

#include "CraftEventBus.h"
#include "Misc/AutomationTest.h"
#include "UObject/StrongObjectPtr.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCraftEventBusTest, "Craft.Core.EventBus",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FCraftEventBusTest::RunTest(const FString& Parameters)
{
	const FGameplayTag ParentTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Craft.Test")), false);
	const FGameplayTag ChildTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Craft.Test.Child")), false);
	if (!ParentTag.IsValid() || !ChildTag.IsValid())
	{
		AddError(TEXT("Test tags Craft.Test / Craft.Test.Child are not registered in Config/DefaultGameplayTags.ini"));
		return false;
	}

	TStrongObjectPtr<UCraftEventBus> Bus(NewObject<UCraftEventBus>(GetTransientPackage()));

	int32 ParentHits = 0;
	int32 LastAmount = 0;
	const FDelegateHandle ParentHandle = Bus->Subscribe(ParentTag,
		FCraftEventDelegate::FDelegate::CreateLambda([&ParentHits, &LastAmount](const FCraftEvent& Event)
		{
			++ParentHits;
			LastAmount = Event.Amount;
		}));

	// 1) exact tag match
	FCraftEvent ParentEvent(ParentTag);
	ParentEvent.Amount = 7;
	Bus->Publish(ParentEvent);
	TestEqual(TEXT("Parent channel receives parent event"), ParentHits, 1);
	TestEqual(TEXT("Payload fields are forwarded unchanged"), LastAmount, 7);

	// 2) parent subscriber also receives child event (hierarchical match)
	Bus->Publish(FCraftEvent(ChildTag));
	TestEqual(TEXT("Parent channel receives child event"), ParentHits, 2);

	// 3) child subscriber does not receive parent event
	int32 ChildHits = 0;
	const FDelegateHandle ChildHandle = Bus->Subscribe(ChildTag,
		FCraftEventDelegate::FDelegate::CreateLambda([&ChildHits](const FCraftEvent&)
		{
			++ChildHits;
		}));

	Bus->Publish(ParentEvent);
	TestEqual(TEXT("Child channel ignores parent event"), ChildHits, 0);
	Bus->Publish(FCraftEvent(ChildTag));
	TestEqual(TEXT("Child channel receives child event"), ChildHits, 1);
	TestEqual(TEXT("Parent channel still sees child event"), ParentHits, 4);

	// 4) unsubscribe stops delivery (and is safe to call twice)
	Bus->Unsubscribe(ParentTag, ParentHandle);
	Bus->Unsubscribe(ParentTag, ParentHandle);
	Bus->Publish(ParentEvent);
	TestEqual(TEXT("Unsubscribed parent channel stops receiving"), ParentHits, 4);
	TestEqual(TEXT("Child channel still receives"), ChildHits, 1);

	// 5) invalid tags are rejected without crashing
	const FDelegateHandle InvalidHandle = Bus->Subscribe(FGameplayTag(), FCraftEventDelegate::FDelegate::CreateLambda([](const FCraftEvent&) {}));
	TestFalse(TEXT("Subscribing with an invalid tag returns an invalid handle"), InvalidHandle.IsValid());
	Bus->Publish(FCraftEvent());
	TestEqual(TEXT("Publishing an invalid event is a no-op"), ChildHits, 1);

	Bus->Unsubscribe(ChildTag, ChildHandle);
	return true;
}
