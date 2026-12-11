
#include "HorrorPlayerPawn.h"
#include "Components/SceneComponent.h"

AHorrorPlayerPawn::AHorrorPlayerPawn()
{
	// Disable unnecessary frame updates
	PrimaryActorTick.bCanEverTick = false;

	// Create the stationary root component
	SceneRoot = CreateDefaultSubobject<USceneComponent>(
		TEXT("SceneRoot"));

	// Set the root component
	SetRootComponent(SceneRoot);

	// Disable automatic controller rotation
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
}


