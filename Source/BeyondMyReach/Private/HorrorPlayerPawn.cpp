
#include "HorrorPlayerPawn.h"
#include "Components/SceneComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "InputAction.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"
#include "Engine/Engine.h"

AHorrorPlayerPawn::AHorrorPlayerPawn()
{
	// Enable frame updates for smooth head rotation.
	PrimaryActorTick.bCanEverTick = true;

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



void AHorrorPlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Find the existing Blueprint component without recreating it.
    HeadPivotComponent = nullptr;
    TArray<USceneComponent*> SceneComponents;
    GetComponents<USceneComponent>(SceneComponents);
    for (USceneComponent* Component : SceneComponents)
    {
        if (Component && Component->ComponentHasTag(TEXT("HeadPivot")))
        {
            HeadPivotComponent = Component;
            RestingHeadRotation = Component->GetRelativeRotation();
            CurrentHeadYaw = 0.0f;
            CurrentHeadPitch = 0.0f;
            TargetHeadYaw = 0.0f;
            TargetHeadPitch = 0.0f;
            break;
        }
    }
    if (!HeadPivotComponent)
    {
        UE_LOG(LogTemp, Warning, TEXT("HeadPivot component tag not found."));
    }

    // Register the mapping context for the local player.
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
        {
            if (auto* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (PlayerMappingContext)
                {
                    Subsystem->AddMappingContext(PlayerMappingContext, 0);
                }
            }
        }
    }

    // Bind mouse input to restricted head movement.
    if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (LookAction)
        {
            EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered,
                this, &AHorrorPlayerPawn::HandleLook);
        }
    }
}

void AHorrorPlayerPawn::HandleLook(const FInputActionValue& Value)
{
    const FVector2D LookInput = Value.Get<FVector2D>();

    if (!HeadPivotComponent)
    {
        return;
    }

    // Accumulate horizontal mouse input within the allowed range.
    const float Limit = FMath::Clamp(MaxHorizontalAngle, 0.0f, 5.0f);
    TargetHeadYaw = FMath::Clamp(
        TargetHeadYaw + static_cast<float>(LookInput.X) * HorizontalSensitivity,
        -Limit, Limit);

    // Limit vertical movement relative to the resting pitch.
    const float VerticalLimit = FMath::Clamp(MaxVerticalAngle, 0.0f, 2.0f);
    TargetHeadPitch = FMath::Clamp(
        TargetHeadPitch + static_cast<float>(LookInput.Y) * VerticalSensitivity,
        -VerticalLimit, VerticalLimit);

}

void AHorrorPlayerPawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!HeadPivotComponent)
    {
        return;
    }

    // Limit combined angular speed, including diagonal movement.
    const FVector2D Current(CurrentHeadYaw, CurrentHeadPitch);
    const FVector2D Target(TargetHeadYaw, TargetHeadPitch);
    const FVector2D Difference = Target - Current;
    const double Distance = Difference.Size();
    const double MaxStep = FMath::Max(1.0f, MaxHeadRotationSpeed) * DeltaSeconds;
    if (Distance <= UE_SMALL_NUMBER)
    {
        return;
    }
    const FVector2D Next = Distance <= MaxStep ? Target : Current + Difference * (MaxStep / Distance);
    CurrentHeadYaw = static_cast<float>(Next.X);
    CurrentHeadPitch = static_cast<float>(Next.Y);

    // Rotate only the head, preserving the resting orientation.
    FRotator NewRotation = RestingHeadRotation;
    NewRotation.Yaw += CurrentHeadYaw;
    NewRotation.Pitch += CurrentHeadPitch;
    NewRotation.Roll = 0.0f;
    HeadPivotComponent->SetRelativeRotation(NewRotation);

    // Temporary debug output for Step 3.5.
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(1, 2.0f, FColor::Green,
            FString::Printf(TEXT("Yaw: %.2f | Pitch Offset: %.2f | Actual Pitch: %.2f"),
                CurrentHeadYaw, CurrentHeadPitch, NewRotation.Pitch));
    }
}
