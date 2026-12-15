#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "HorrorPlayerPawn.generated.h"

class USceneComponent;
class UInputMappingContext;
class UInputAction;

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
    // Enhanced Input assets assigned in Blueprint defaults.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> PlayerMappingContext;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
    TObjectPtr<UInputAction> LookAction;

    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    // Existing Blueprint head component, found by tag.
    UPROPERTY(Transient)
    TObjectPtr<USceneComponent> HeadPivotComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Head Movement", meta = (ClampMin = "0.0"))
    float HorizontalSensitivity = 0.1f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Head Movement", meta = (ClampMin = "0.0", ClampMax = "5.0"))
    float MaxHorizontalAngle = 5.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Head Movement", meta = (ClampMin = "0.0"))
    float VerticalSensitivity = 0.1f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Head Movement", meta = (ClampMin = "0.0", ClampMax = "2.0"))
    float MaxVerticalAngle = 2.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Head Movement", meta = (ClampMin = "1.0"))
    float MaxHeadRotationSpeed = 15.0f;

    virtual void Tick(float DeltaSeconds) override;

    float TargetHeadYaw = 0.0f;
    float TargetHeadPitch = 0.0f;
    float CurrentHeadYaw = 0.0f;
    float CurrentHeadPitch = 0.0f;
    FRotator RestingHeadRotation = FRotator::ZeroRotator;

    void HandleLook(const FInputActionValue& Value);

    // Temporary startup mode for testing gaze independently.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eye Gaze")
    bool bStartInEyeGazeMode = false;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eye Gaze")
    TObjectPtr<UInputMappingContext> EyeGazeMappingContext;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eye Gaze")
    TObjectPtr<UInputAction> EyeGazeAction;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Eye Gaze", meta = (ClampMin = "0.0"))
    float EyeGazeSensitivity = 0.005f;

    // Normalized screen coordinates: top-left (0,0), bottom-right (1,1).
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Eye Gaze")
    FVector2D EyeGazePosition = FVector2D(0.5, 0.5);

    void HandleEyeGaze(const FInputActionValue& Value);
    
    // Input action for switching movement modes.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,
        Category = "Eye Gaze")
    TObjectPtr<UInputAction> ToggleGazeModeAction;
    
    // Currently active movement mode.
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly,
        Category = "Eye Gaze")
    bool bIsEyeGazeMode = false;
    
    void ToggleGazeMode();
    
    void UpdateMovementMappingContext();
};


