// CraftTogether - game mode implementation.

#include "CraftGameMode.h"
#include "CraftPlayerCharacter.h"

ACraftGameMode::ACraftGameMode()
{
	DefaultPawnClass = ACraftPlayerCharacter::StaticClass();
}
