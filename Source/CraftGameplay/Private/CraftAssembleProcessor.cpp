// CraftGameplay - plain assembly processor implementation (transactional).

#include "CraftAssembleProcessor.h"

namespace
{
	/** Put already-consumed inputs back into the container. */
	void RestoreTaken(const TArray<FCraftItemStack>& Taken, IItemContainer& Container)
	{
		for (const FCraftItemStack& Stack : Taken)
		{
			if (!Stack.IsEmpty())
			{
				Container.AddItem(Stack, true);
			}
		}
	}

	/** Take back outputs that were already produced during a failed transaction. */
	void UndoProduced(const TArray<FCraftItemStack>& Produced, IItemContainer& Container)
	{
		for (const FCraftItemStack& Stack : Produced)
		{
			if (!Stack.IsEmpty())
			{
				Container.RemoveItem(Stack.ItemId, Stack.Count);
			}
		}
	}
}

bool UCraftAssembleProcessor::CanProcess(const FCraftRecipe& Recipe, const IItemContainer& Container) const
{
	// A recipe must declare at least one input or output, and every line must be well-formed.
	if (Recipe.Inputs.Num() == 0 && Recipe.Outputs.Num() == 0)
	{
		return false;
	}

	for (const FCraftIngredient& Ingredient : Recipe.Inputs)
	{
		if (Ingredient.ItemId.IsNone() || Ingredient.Count <= 0)
		{
			return false;
		}
		if (Container.CountItem(Ingredient.ItemId) < Ingredient.Count)
		{
			return false;
		}
	}

	for (const FCraftItemStack& Output : Recipe.Outputs)
	{
		if (Output.IsEmpty())
		{
			return false;
		}
	}

	return true;
}

bool UCraftAssembleProcessor::Process(const FCraftRecipe& Recipe, IItemContainer& Container)
{
	if (!CanProcess(Recipe, Container))
	{
		return false;
	}

	// 1) Consume inputs. Remember exactly what was taken so a later failure can restore it.
	TArray<FCraftItemStack> Taken;
	Taken.Reserve(Recipe.Inputs.Num());
	for (const FCraftIngredient& Ingredient : Recipe.Inputs)
	{
		const int32 Removed = Container.RemoveItem(Ingredient.ItemId, Ingredient.Count);
		Taken.Add(FCraftItemStack(Ingredient.ItemId, Removed));
		if (Removed != Ingredient.Count)
		{
			RestoreTaken(Taken, Container);
			return false;
		}
	}

	// 2) Produce outputs. Strict (no partial) so a full output stack must fit.
	TArray<FCraftItemStack> Produced;
	Produced.Reserve(Recipe.Outputs.Num());
	for (const FCraftItemStack& Output : Recipe.Outputs)
	{
		const int32 Added = Container.AddItem(Output, false);
		Produced.Add(FCraftItemStack(Output.ItemId, Added));
		if (Added != Output.Count)
		{
			UndoProduced(Produced, Container);
			RestoreTaken(Taken, Container);
			return false;
		}
	}

	return true;
}
