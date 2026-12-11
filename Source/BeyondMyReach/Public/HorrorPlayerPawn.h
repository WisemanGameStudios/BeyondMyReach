
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "HorrorPlayerPawn.generated.h"

class USceneComponent;

UCLASS()
class BEYONDMYREACH_API AHorrorPlayerPawn : public APawn
{
	GENERATED_BODY()

public:

	// Constructor
	AHorrorPlayerPawn();

protected:

	// Root component for our stationary player
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,
		Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;
};

