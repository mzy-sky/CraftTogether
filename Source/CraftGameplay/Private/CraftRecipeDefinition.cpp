// CraftGameplay - recipe definition row implementation.

#include "CraftRecipeDefinition.h"

FCraftRecipe FCraftRecipeRow::ToRecipe(FName RecipeId) const
{
	FCraftRecipe Recipe;
	Recipe.RecipeId = RecipeId;
	Recipe.Inputs = Inputs;
	Recipe.Outputs = Outputs;
	Recipe.CraftSeconds = CraftSeconds;
	return Recipe;
}
